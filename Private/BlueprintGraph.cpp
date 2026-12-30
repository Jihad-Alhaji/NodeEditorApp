#include "BlueprintGraph.h"
#include "BlueprintNode.h"
#include "BlueprintNodes.h"
#include "NodeEditorRegistery.h"
#include <imgui/imgui.h>
#include <ArcLog/LogSystem.h>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include "BlueprintPins.h"
#include "ExtendedNodes.h"
#include <sstream>

using namespace NodeEditor;

BlueprintGraph::BlueprintGraph()
{
	Name = "Blueprint";
	ctx_Nodes = NodeEditorRegistery::GetChecked().GetRegisteredNodes("Blueprint");
}

void BlueprintGraph::DrawContextMenu()
{
	GraphView::DrawContextMenu();
	ImGui::Separator();
	if (ImGui::Selectable("Execute Graph"))
	{
		auto result = Execute();
		Logging::LogSystem::ArcLogger.Send(result.Success ? Logging::LogVerbosity::NOTE : Logging::LogVerbosity::ARCERROR,
			result.Success ? "Blueprint execution succeeded." : result.Diagnostic);
	}
	ImGui::SeparatorText("Add Nodes");
	for (auto& c : ctx_Nodes)
	{
		if (ImGui::Selectable(c.c_str()))
		{
			auto n = NodeEditorRegistery::Get()->SpawnNode("Blueprint", c);
			if (n)
			{
				n->GraphPos = ScreenToGraph(ImGui::GetMousePos());
				AddNode(std::move(n));
			}
			break;
		}
	}
}

BlueprintGraph::ExecutionResult BlueprintGraph::Execute(std::size_t stepLimit)
{
	using namespace NodeEditor;
	ExecutionResult result;
	auto fail = [&result](const std::string& message) { result.Diagnostic = message; return result; };

	std::vector<std::shared_ptr<BlueprintNode>> starts;
	std::unordered_set<const GraphNode*> graphNodes;
	std::unordered_map<const GraphNode*, std::shared_ptr<BlueprintNode>> blueprintNodes;
	
	for (const auto& [id, node] : Nodes)
	{
		if (!node) return fail("Graph contains a null node entry (ID " + std::to_string(id) + ").");
		graphNodes.insert(node.get());
		auto blueprint = std::dynamic_pointer_cast<BlueprintNode>(node);
		if (blueprint) 
		{ 
			blueprintNodes[node.get()] = blueprint; 
			// Identify start nodes for execution
			if (blueprint->IsStartNode()) starts.push_back(blueprint); 
		}
	}
	
	if (starts.empty()) return fail("Graph must contain at least one Start node; found 0.");

	// Sort start nodes by NodeId to ensure deterministic execution order
	std::sort(starts.begin(), starts.end(), [](const auto& a, const auto& b) { return a->NodeId < b->NodeId; });
	result.StartResults.reserve(starts.size());

	struct FlowEdge { std::shared_ptr<GraphPin> From; std::shared_ptr<GraphPin> To; };
	std::unordered_map<const GraphPin*, FlowEdge> flowByOutput;
	std::unordered_map<const GraphNode*, std::size_t> incoming;
	std::unordered_set<const GraphConnection*> graphConnections;
	std::unordered_map<const GraphNode*, std::unordered_set<std::string>> pinKeys;

	//register flow pins and validate pin ownership and uniqueness
	for (const auto& [nodeId, node] : Nodes)
	{
		for (const auto* pins : { &node->Inputs, &node->Outputs }) for (const auto& pin : *pins)
		{
			if (!pin) return fail("Node " + node->Title + " contains a null pin.");
			if (pin->PinKey.empty() || !pinKeys[node.get()].insert(pin->PinKey).second)
				return fail("Node " + node->Title + " (ID " + std::to_string(nodeId) + ") has an empty or duplicate pin key.");
			if (pin->ParentNode.lock() != node) return fail("Pin " + pin->PinKey + " on node " + node->Title + " has invalid ownership.");
			if ((pin->Role == EPinRole::Flow) != pin->IsFlowPin()) return fail("Pin " + pin->PinKey + " on node " + node->Title + " has invalid role metadata.");
		}
	}
	
	// Validate connections and build flow graph
	auto validateConnection = [&](const std::shared_ptr<GraphConnection>& connection, std::size_t id) -> std::string {
		if (!connection) return "Graph contains a null connection entry (ID " + std::to_string(id) + ").";

		auto from = connection->From.lock(); auto to = connection->To.lock();
		if (!from || !to) return "Connection " + std::to_string(id) + " has an expired endpoint.";

		auto source = from->ParentNode.lock(); auto destination = to->ParentNode.lock();
		if (!source || !destination || !graphNodes.count(source.get()) || !graphNodes.count(destination.get())) return "Connection " + std::to_string(id) + " has an endpoint outside this graph.";

		if (source == destination) return "Connection " + std::to_string(id) + " links a node to itself.";
		
		if (from->Type != EPinType::Output || to->Type != EPinType::Input) return "Connection " + std::to_string(id) + " has invalid direction; links must run output to input.";
		
		if (std::find(source->Outputs.begin(), source->Outputs.end(), from) == source->Outputs.end() || std::find(destination->Inputs.begin(), destination->Inputs.end(), to) == destination->Inputs.end()) return "Connection " + std::to_string(id) + " references a pin not owned by its endpoint node.";
		
		if (!from->AllowConnectionWith(to) || !to->AllowConnectionWith(from)) return "Connection " + std::to_string(id) + " is rejected by endpoint compatibility policy.";
		
		if (from->Role != to->Role) return "Connection " + std::to_string(id) + " has mismatched pin roles.";
		
		auto fr = from->Connections.find(id); auto tr = to->Connections.find(id);
		
		if (fr == from->Connections.end() || tr == to->Connections.end() || fr->second.lock() != connection || tr->second.lock() != connection) return "Connection " + std::to_string(id) + " is missing or mismatched in an endpoint pin.";
		
		if (from->Role == EPinRole::Flow)
		{
			if (!from->IsFlowPin() || !to->IsFlowPin()) return "Connection " + std::to_string(id) + " has invalid flow pin metadata.";
			if (!blueprintNodes.count(source.get()) || !blueprintNodes.count(destination.get())) return "Connection " + std::to_string(id) + " links a flow pin on a node that does not implement Blueprint execution.";
			if (from->AllowMultipleConnections()) return "Flow output " + from->PinKey + " on node " + source->Title + " must allow at most one connection.";
			if (flowByOutput.count(from.get())) return "Flow output " + from->PinKey + " on node " + source->Title + " has multiple outgoing links.";
			flowByOutput.emplace(from.get(), FlowEdge{ from, to }); ++incoming[destination.get()];
		}
		return {};
	};

	for (const auto& [id, connection] : Connections)
	{
		auto error = validateConnection(connection, id); if (!error.empty()) return fail(error);
		graphConnections.insert(connection.get());
	}

	// Validate pin connections and cardinality
	for (const auto& [nodeId, node] : Nodes) for (const auto* pins : { &node->Inputs, &node->Outputs }) for (const auto& pin : *pins)
	{
		for (const auto& [id, weak] : pin->Connections)
		{
			auto connection = weak.lock();
			if (!connection || !graphConnections.count(connection.get()) || !Connections.count(id) || Connections.at(id) != connection) return fail("Pin " + pin->PinKey + " on node " + node->Title + " has an invalid connection reference (ID " + std::to_string(id) + ").");
			auto endpoint = pin->Type == EPinType::Input ? connection->To.lock() : connection->From.lock();
			if (endpoint != pin) return fail("Pin " + pin->PinKey + " on node " + node->Title + " has a mismatched connection reference (ID " + std::to_string(id) + ").");
		}
		if (!pin->AllowMultipleConnections() && pin->Connections.size() > 1) return fail("Pin " + pin->PinKey + " on node " + node->Title + " exceeds its connection cardinality.");
	}

	for (const auto& start : starts)
	{
		std::size_t outCount = 0;
		for (const auto& pin : start->Outputs) if (pin->Role == EPinRole::Flow) { auto f = flowByOutput.find(pin.get()); if (f != flowByOutput.end()) ++outCount; }
		if (incoming[start.get()] != 0) return fail("Start node " + start->Title + " (ID " + std::to_string(start->NodeId) + ") must not have incoming flow links.");
		if (outCount > 1) return fail("Start node " + start->Title + " (ID " + std::to_string(start->NodeId) + ") must have at most one outgoing flow link.");
	}

	for (const auto& start : starts) 
	{ 
		ExecutionResult::StartResult sr; 
		sr.StartNodeId = start->NodeId; 
		result.StartResults.push_back(std::move(sr)); 
	}

	for (std::size_t i = 0; i < starts.size(); ++i)
	{
		auto& sr = result.StartResults[i]; 
		auto current = starts[i]; 
		std::unordered_set<const GraphNode*> visited;

		while (true)
		{
			if (sr.StepsExecuted >= stepLimit) { sr.Diagnostic = "Execution step limit of " + std::to_string(stepLimit) + " exceeded."; break; }
			if (!visited.insert(current.get()).second) { sr.Diagnostic = "Cycle detected at node " + current->Title + " (ID " + std::to_string(current->NodeId) + ")."; break; }
			++sr.StepsExecuted; ++result.StepsExecuted; sr.Executed = true;

			auto nodeResult = current->ExecuteFlow();
			if (nodeResult.Result == BlueprintNode::ExecutionResult::Outcome::Failure)
			{
				sr.Diagnostic = nodeResult.Diagnostic.empty() ? "Node execution failed: " + current->Title + " (ID " + std::to_string(current->NodeId) + ")." : nodeResult.Diagnostic;
				break;
			}
			if (nodeResult.Result == BlueprintNode::ExecutionResult::Outcome::Complete)
			{
				sr.Success = true; sr.Diagnostic = "Execution completed successfully."; break;
			}

			std::shared_ptr<GraphPin> selected;
			for (const auto& pin : current->Outputs) if (pin->Role == EPinRole::Flow && pin->PinKey == nodeResult.OutputPinKey) { selected = pin; break; }

			if (!selected) { sr.Diagnostic = "Node " + current->Title + " selected invalid flow output key '" + nodeResult.OutputPinKey + "'."; break; }

			auto edge = flowByOutput.find(selected.get());
			if (edge == flowByOutput.end()) { sr.Success = true; sr.Diagnostic = "Execution completed successfully."; break; }

			auto dest = edge->second.To->ParentNode.lock(); 
			auto next = dest ? blueprintNodes.find(dest.get()) : blueprintNodes.end();
			if (next == blueprintNodes.end()) { sr.Diagnostic = "Flow output '" + nodeResult.OutputPinKey + "' reaches a destination that does not implement Blueprint execution."; break; }
			current = next->second;
		}
		if (!sr.Success) { result.Diagnostic = "Start node " + std::to_string(sr.StartNodeId) + " failed: " + sr.Diagnostic; return result; }
	}
	result.Success = true; result.Diagnostic = "Execution completed successfully."; return result;
}

void RegisterBlueprintGraph()
{
	auto reg = NodeEditorRegistery::Get();
	// Register the Blueprint graph type and its associated factories for nodes and pins
	reg->RegisterGraph("Blueprint", std::make_shared<BlueprintGraph_Factory>());

	// Register the factories for the Blueprint pins
	reg->RegisterPin("default", std::make_shared<BlueprintPin_Default_Factory>());

	reg->RegisterPin("flow", std::make_shared<BlueprintPin_Flow_Factory>());

	reg->RegisterPin("int", std::make_shared<BlueprintPin_Integer_Factory>());
	reg->RegisterPin("float", std::make_shared<BlueprintPin_Float_Factory>());
	reg->RegisterPin("bool", std::make_shared<BlueprintPin_Boolean_Factory>());
	reg->RegisterPin("string", std::make_shared<BlueprintPin_String_Factory>());

	// Register the factories for the Blueprint nodes
	{//default node for testing
		auto d1 = std::make_shared<BlueprintNode_Factory>();
		d1->TypeKey = "default";
		d1->Title = "default node";
		d1->Inputs.push_back({ "flow","in", "exec.in" });
		d1->Outputs.push_back({ "flow","out", "exec.out" });
		d1->Function = [](const BlueprintNode::Args_t& in , const BlueprintNode::Args_t& out) -> bool
		{
			Logging::LogSystem::ArcLogger.Send(Logging::LogVerbosity::NOTE, "default node executed");
			return true;
		};

		reg->RegisterNode("Blueprint", "default", std::move(d1));
	}

	{//integer node
		auto d1 = std::make_shared<BlueprintNode_Factory>();
		d1->TypeKey = "int";
		d1->Title = "integer";
		d1->Inputs.push_back({ "int","in", "value.in" });
		d1->Outputs.push_back({ "int","out", "value.out" });
		d1->Function = [](const BlueprintNode::Args_t& in, const BlueprintNode::Args_t& out) -> bool
		{
			return true;
		};

		reg->RegisterNode("Blueprint", "int", std::move(d1));
	}

	{//float node
		auto d1 = std::make_shared<BlueprintNode_Factory>();
		d1->TypeKey = "float";
		d1->Title = "float";
		d1->Inputs.push_back({ "float","in", "value.in" });
		d1->Outputs.push_back({ "float","out", "value.out" });
		d1->Function = [](const BlueprintNode::Args_t& in, const BlueprintNode::Args_t& out) -> bool
		{
			return true;
		};

		reg->RegisterNode("Blueprint", "float", std::move(d1));
	}
	{//bool node
		auto d1 = std::make_shared<BlueprintNode_Factory>();
		d1->TypeKey = "bool";
		d1->Title = "boolean";
		d1->Inputs.push_back({ "bool","in", "value.in" });
		d1->Outputs.push_back({ "bool","out", "value.out" });
		d1->Function = [](const BlueprintNode::Args_t& in, const BlueprintNode::Args_t& out) -> bool
		{
			return true;
		};

		reg->RegisterNode("Blueprint", "bool", std::move(d1));
	}
	{//string node
		auto d1 = std::make_shared<BlueprintNode_Factory>();
		d1->TypeKey = "string";
		d1->Title = "string";
		d1->Inputs.push_back({ "string","in", "value.in" });
		d1->Outputs.push_back({ "string","out", "value.out" });
		d1->Function = [](const BlueprintNode::Args_t& in, const BlueprintNode::Args_t& out) -> bool
		{
			return true;
		};

		reg->RegisterNode("Blueprint", "string", std::move(d1));
	}
	{//string node
		auto d1 = std::make_shared<BlueprintNode_Factory>();
		d1->TypeKey = "debug_print";
		d1->Title = "print";
		d1->Inputs.push_back({ "flow","in", "exec.in" });
		d1->Outputs.push_back({ "flow","out", "exec.out" });
		d1->Inputs.push_back({ "default","in", "value.in" });
		d1->Function = [](const BlueprintNode::Args_t& in, const BlueprintNode::Args_t& out) -> bool
		{
			std::stringstream ss;
			ss << "debug message: \n";
			for (auto [i,con] : in[1]->Connections)
			{
				auto from = con.lock()->From.lock();
				ss << "[" << from->ParentNode.lock()->Title << "].[" << from->PinKey << "] : " <<nlohmann::to_string(from->SaveProperties()) << "\n";
			}
			ArcNote(ss.str())
			return true;
		};

		reg->RegisterNode("Blueprint", "debug_print", std::move(d1));
	}

	reg->RegisterNode("Blueprint", "Start", std::make_shared<BlueprintStartNode_Factory>());
	reg->RegisterNode("Blueprint", "Print Message", std::make_shared<BlueprintPrintMessageNode_Factory>());

	// === Extended Nodes ===
	// Math
	reg->RegisterNode("Blueprint", "Math.Add", std::make_shared<MathAddNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Subtract", std::make_shared<MathSubtractNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Multiply", std::make_shared<MathMultiplyNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Divide", std::make_shared<MathDivideNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Modulo", std::make_shared<MathModuloNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Power", std::make_shared<MathPowerNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Min", std::make_shared<MathMinNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Max", std::make_shared<MathMaxNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Negate", std::make_shared<MathNegateNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Abs", std::make_shared<MathAbsNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Sqrt", std::make_shared<MathSqrtNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Sin", std::make_shared<MathSinNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Cos", std::make_shared<MathCosNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Tan", std::make_shared<MathTanNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Log", std::make_shared<MathLogNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Exp", std::make_shared<MathExpNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Floor", std::make_shared<MathFloorNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Ceil", std::make_shared<MathCeilNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Round", std::make_shared<MathRoundNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Sign", std::make_shared<MathSignNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.Pi", std::make_shared<MathPiNode_Factory>());
	reg->RegisterNode("Blueprint", "Math.E", std::make_shared<MathE_Factory>());

	// Logic / Flow
	reg->RegisterNode("Blueprint", "Flow.Branch", std::make_shared<BranchNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.Equal", std::make_shared<CompareEqualNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.NotEqual", std::make_shared<CompareNotEqualNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.Less", std::make_shared<CompareLessNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.LessEqual", std::make_shared<CompareLessEqualNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.Greater", std::make_shared<CompareGreaterNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.GreaterEqual", std::make_shared<CompareGreaterEqualNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.NearlyEqual", std::make_shared<CompareNearlyEqualNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.And", std::make_shared<LogicAndNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.Or", std::make_shared<LogicOrNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.Xor", std::make_shared<LogicXorNode_Factory>());
	reg->RegisterNode("Blueprint", "Logic.Not", std::make_shared<LogicNotNode_Factory>());
	reg->RegisterNode("Blueprint", "Flow.Sequence", std::make_shared<SequenceNode_Factory>());
	reg->RegisterNode("Blueprint", "Flow.DoOnce", std::make_shared<DoOnceNode_Factory>());
	reg->RegisterNode("Blueprint", "Flow.FlipFlop", std::make_shared<FlipFlopNode_Factory>());
	reg->RegisterNode("Blueprint", "Flow.Gate", std::make_shared<GateNode_Factory>());
	reg->RegisterNode("Blueprint", "Flow.Delay", std::make_shared<DelayNode_Factory>());
	reg->RegisterNode("Blueprint", "Flow.ForLoop", std::make_shared<ForLoopNode_Factory>());
	reg->RegisterNode("Blueprint", "Flow.WhileLoop", std::make_shared<WhileLoopNode_Factory>());

	// Variables
	reg->RegisterNode("Blueprint", "Variables.Get", std::make_shared<GetVariableNode_Factory>());
	reg->RegisterNode("Blueprint", "Variables.Set", std::make_shared<SetVariableNode_Factory>());

	// Conversion
	reg->RegisterNode("Blueprint", "Conversion.ToString", std::make_shared<ToStringNode_Factory>());
	reg->RegisterNode("Blueprint", "Conversion.ToInt", std::make_shared<ToIntNode_Factory>());
	reg->RegisterNode("Blueprint", "Conversion.ToFloat", std::make_shared<ToFloatNode_Factory>());
	reg->RegisterNode("Blueprint", "Conversion.ToBool", std::make_shared<ToBoolNode_Factory>());

	// String
	reg->RegisterNode("Blueprint", "String.Concat", std::make_shared<StringConcatNode_Factory>());
	reg->RegisterNode("Blueprint", "String.Format", std::make_shared<StringFormatNode_Factory>());
	reg->RegisterNode("Blueprint", "String.Length", std::make_shared<StringLengthNode_Factory>());
	reg->RegisterNode("Blueprint", "String.Substring", std::make_shared<StringSubstringNode_Factory>());
	reg->RegisterNode("Blueprint", "String.Contains", std::make_shared<StringContainsNode_Factory>());

	// Vector
	reg->RegisterNode("Blueprint", "Vector.Vector2", std::make_shared<Vector2Node_Factory>());
	reg->RegisterNode("Blueprint", "Vector.Vector3", std::make_shared<Vector3Node_Factory>());
	reg->RegisterNode("Blueprint", "Vector2.Add", std::make_shared<Vector2AddNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector2.Subtract", std::make_shared<Vector2SubtractNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector2.Multiply", std::make_shared<Vector2MultiplyNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector2.Dot", std::make_shared<Vector2DotNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector2.Length", std::make_shared<Vector2LengthNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector2.Normalize", std::make_shared<Vector2NormalizeNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector2.Lerp", std::make_shared<Vector2LerpNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector3.Add", std::make_shared<Vector3AddNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector3.Subtract", std::make_shared<Vector3SubtractNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector3.Dot", std::make_shared<Vector3DotNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector3.Cross", std::make_shared<Vector3CrossNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector3.Length", std::make_shared<Vector3LengthNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector3.Normalize", std::make_shared<Vector3NormalizeNode_Factory>());
	reg->RegisterNode("Blueprint", "Vector3.Lerp", std::make_shared<Vector3LerpNode_Factory>());

	// Debug/Utility
	reg->RegisterNode("Blueprint", "Debug.Print", std::make_shared<PrintNode_Factory>());
	reg->RegisterNode("Blueprint", "Debug.Comment", std::make_shared<CommentNode_Factory>());
	reg->RegisterNode("Blueprint", "Debug.Reroute", std::make_shared<RerouteNode_Factory>());

}

