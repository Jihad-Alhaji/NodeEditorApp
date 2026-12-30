#include "ExtendedNodes.h"
#include "BlueprintGraph.h"
#include "NodeEditorRegistery.h"
#include <imgui/imgui.h>
#include <imgui/imgui_stdlib.h>
#include <ArcLog/LogSystem.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <sstream>
#include <algorithm>
#include <limits>

namespace NodeEditor
{

// ============================================================================
// HELPERS
// ============================================================================

template<typename T>
static T* FindPinByKey(std::vector<std::shared_ptr<GraphPin>>& pins, const std::string& key)
{
    for (auto& pin : pins)
    {
        if (pin && pin->PinKey == key)
            return dynamic_cast<T*>(pin.get());
    }
    return nullptr;
}

template<typename T>
static const T* FindPinByKey(const std::vector<std::shared_ptr<GraphPin>>& pins, const std::string& key)
{
    for (const auto& pin : pins)
    {
        if (pin && pin->PinKey == key)
            return dynamic_cast<const T*>(pin.get());
    }
    return nullptr;
}

// ============================================================================
// MATH BINARY OP NODE
// ============================================================================

MathBinaryOpNode::MathBinaryOpNode(Operation op, const std::string& title)
    : m_Operation(op), m_Title(title)
{
    Title = m_Title;
    NodeSize = { (float)200, (float)120 };
    SetSize(NodeSize);

    auto inA = std::make_shared<BlueprintPin_Float>();
    inA->SetName("A");
    inA->PinKey = "in.a";
    inA->Type = EPinType::Input;
    AddPin(std::move(inA));

    auto inB = std::make_shared<BlueprintPin_Float>();
    inB->SetName("B");
    inB->PinKey = "in.b";
    inB->Type = EPinType::Input;
    AddPin(std::move(inB));

    auto out = std::make_shared<BlueprintPin_Float>();
    out->SetName("Result");
    out->PinKey = "out.result";
    out->Type = EPinType::Output;
    AddPin(std::move(out));
}

nlohmann::json MathBinaryOpNode::SaveProperties() const
{
    nlohmann::json j;
    j["operation"] = static_cast<int>(m_Operation);
    return j;
}

bool MathBinaryOpNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
    if (value.contains("operation") && value["operation"].is_number_integer())
    {
        m_Operation = static_cast<Operation>(value["operation"].get<int>());
    }
    return true;
}

bool MathBinaryOpNode::Execute()
{
    auto pinA = FindPinByKey<BlueprintPin_Float>(Inputs, "in.a");
    auto pinB = FindPinByKey<BlueprintPin_Float>(Inputs, "in.b");
    auto pinOut = FindPinByKey<BlueprintPin_Float>(Outputs, "out.result");

    if (!pinA || !pinB || !pinOut)
        return false;

    float a = pinA->Value;
    float b = pinB->Value;
    float result = 0.0f;

    switch (m_Operation)
    {
    case Operation::Add:      result = a + b; break;
    case Operation::Subtract: result = a - b; break;
    case Operation::Multiply: result = a * b; break;
    case Operation::Divide:   result = (b != 0.0f) ? a / b : 0.0f; break;
    case Operation::Modulo:   result = (b != 0.0f) ? std::fmod(a, b) : 0.0f; break;
    case Operation::Power:    result = std::pow(a, b); break;
    case Operation::Min:      result = std::min(a, b); break;
    case Operation::Max:      result = std::max(a, b); break;
    }

    pinOut->Value = result;
    return true;
}

void MathBinaryOpNode::DrawContents()
{
    ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
    ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
    ImGui::Text("%s", m_Title.c_str());
}

// ============================================================================
// MATH UNARY OP NODE
// ============================================================================

MathUnaryOpNode::MathUnaryOpNode(Operation op, const std::string& title)
    : m_Operation(op), m_Title(title)
{
    Title = m_Title;
    NodeSize = { (float)180, (float)110 };
    SetSize(NodeSize);

    auto in = std::make_shared<BlueprintPin_Float>();
    in->SetName("Value");
    in->PinKey = "in.value";
    in->Type = EPinType::Input;
    AddPin(std::move(in));

    auto out = std::make_shared<BlueprintPin_Float>();
    out->SetName("Result");
    out->PinKey = "out.result";
    out->Type = EPinType::Output;
    AddPin(std::move(out));
}

nlohmann::json MathUnaryOpNode::SaveProperties() const
{
    nlohmann::json j;
    j["operation"] = static_cast<int>(m_Operation);
    return j;
}

bool MathUnaryOpNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
    if (value.contains("operation") && value["operation"].is_number_integer())
    {
        m_Operation = static_cast<Operation>(value["operation"].get<int>());
    }
    return true;
}

bool MathUnaryOpNode::Execute()
{
    auto pinIn = FindPinByKey<BlueprintPin_Float>(Inputs, "in.value");
    auto pinOut = FindPinByKey<BlueprintPin_Float>(Outputs, "out.result");

    if (!pinIn || !pinOut)
        return false;

    float v = pinIn->Value;
    float result = 0.0f;

    switch (m_Operation)
    {
    case Operation::Negate: result = -v; break;
    case Operation::Abs:    result = std::abs(v); break;
    case Operation::Sqrt:   result = (v >= 0.0f) ? std::sqrt(v) : 0.0f; break;
    case Operation::Sin:    result = std::sin(v); break;
    case Operation::Cos:    result = std::cos(v); break;
    case Operation::Tan:    result = std::tan(v); break;
    case Operation::Asin:   result = (v >= -1.0f && v <= 1.0f) ? std::asin(v) : 0.0f; break;
    case Operation::Acos:   result = (v >= -1.0f && v <= 1.0f) ? std::acos(v) : 0.0f; break;
    case Operation::Atan:   result = std::atan(v); break;
    case Operation::Log:    result = (v > 0.0f) ? std::log(v) : 0.0f; break;
    case Operation::Log10:  result = (v > 0.0f) ? std::log10(v) : 0.0f; break;
    case Operation::Exp:    result = std::exp(v); break;
    case Operation::Floor:  result = std::floor(v); break;
    case Operation::Ceil:   result = std::ceil(v); break;
    case Operation::Round:  result = std::round(v); break;
    case Operation::Sign:   result = (v > 0.0f) ? 1.0f : (v < 0.0f ? -1.0f : 0.0f); break;
    }

    pinOut->Value = result;
    return true;
}

void MathUnaryOpNode::DrawContents()
{
    ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
    ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
    ImGui::Text("%s", m_Title.c_str());
}

// ============================================================================
// MATH CONSTANT NODE
// ============================================================================

MathConstantNode::MathConstantNode(Constant c, const std::string& title)
    : m_Constant(c), m_Title(title)
{
    Title = m_Title;
    NodeSize = { (float)160, (float)100 };
    SetSize(NodeSize);

    auto out = std::make_shared<BlueprintPin_Float>();
    out->SetName("Value");
    out->PinKey = "out.value";
    out->Type = EPinType::Output;
    AddPin(std::move(out));
}

nlohmann::json MathConstantNode::SaveProperties() const
{
    nlohmann::json j;
    j["constant"] = static_cast<int>(m_Constant);
    return j;
}

bool MathConstantNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
    if (value.contains("constant") && value["constant"].is_number_integer())
    {
        m_Constant = static_cast<Constant>(value["constant"].get<int>());
    }
    return true;
}

bool MathConstantNode::Execute()
{
    auto pinOut = FindPinByKey<BlueprintPin_Float>(Outputs, "out.value");
    if (!pinOut)
        return false;

    switch (m_Constant)
    {
    case Constant::Pi:      pinOut->Value = 3.14159265358979323846f; break;
    case Constant::TwoPi:   pinOut->Value = 6.28318530717958647692f; break;
    case Constant::HalfPi:  pinOut->Value = 1.57079632679489661923f; break;
    case Constant::E:       pinOut->Value = 2.71828182845904523536f; break;
    case Constant::Sqrt2:   pinOut->Value = 1.41421356237309504880f; break;
    case Constant::Infinity: pinOut->Value = std::numeric_limits<float>::infinity(); break;
    case Constant::NaN:     pinOut->Value = std::numeric_limits<float>::quiet_NaN(); break;
    }
    return true;
}

void MathConstantNode::DrawContents()
{
    ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
    ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
    ImGui::Text("%s", m_Title.c_str());
}

// ============================================================================
// LOGIC NODES
// ============================================================================

// ----- BranchNode -----
BranchNode::BranchNode()
{
	Title = "Branch";
	NodeSize = { (float)180, (float)120 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto cond = std::make_shared<BlueprintPin_Boolean>();
	cond->SetName("Condition");
	cond->PinKey = "in.condition";
	cond->Type = EPinType::Input;
	AddPin(std::move(cond));

	auto trueOut = std::make_shared<BlueprintFlowPin>();
	trueOut->SetName("True");
	trueOut->PinKey = "exec.out.true";
	trueOut->Type = EPinType::Output;
	AddPin(std::move(trueOut));

	auto falseOut = std::make_shared<BlueprintFlowPin>();
	falseOut->SetName("False");
	falseOut->PinKey = "exec.out.false";
	falseOut->Type = EPinType::Output;
	AddPin(std::move(falseOut));
}

nlohmann::json BranchNode::SaveProperties() const { return nlohmann::json::object(); }
bool BranchNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }
bool BranchNode::Execute() { return true; }

BlueprintNode::ExecutionResult BranchNode::ExecuteFlow()
{
	auto cond = FindPinByKey<BlueprintPin_Boolean>(Inputs, "in.condition");
	if (!cond)
		return BlueprintNode::ExecutionResult::Failure("Branch: missing Condition pin");
	return cond->Value ? BlueprintNode::ExecutionResult::Continue("exec.out.true") : BlueprintNode::ExecutionResult::Continue("exec.out.false");
}

void BranchNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("Branch");
}

// ----- CompareNode -----
CompareNode::CompareNode(Comparison comp, const std::string& title)
	: m_Comparison(comp), m_Title(title)
{
	Title = m_Title;
	NodeSize = { (float)200, (float)120 };
	SetSize(NodeSize);

	auto inA = std::make_shared<BlueprintPin_Float>();
	inA->SetName("A");
	inA->PinKey = "in.a";
	inA->Type = EPinType::Input;
	AddPin(std::move(inA));

	auto inB = std::make_shared<BlueprintPin_Float>();
	inB->SetName("B");
	inB->PinKey = "in.b";
	inB->Type = EPinType::Input;
	AddPin(std::move(inB));

	auto out = std::make_shared<BlueprintPin_Boolean>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json CompareNode::SaveProperties() const
{
	nlohmann::json j;
	j["comparison"] = static_cast<int>(m_Comparison);
	j["tolerance"] = m_Tolerance;
	return j;
}

bool CompareNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("comparison") && value["comparison"].is_number_integer())
		m_Comparison = static_cast<Comparison>(value["comparison"].get<int>());
	if (value.contains("tolerance") && value["tolerance"].is_number_float())
		m_Tolerance = value["tolerance"].get<float>();
	return true;
}

bool CompareNode::Execute()
{
	auto pinA = FindPinByKey<BlueprintPin_Float>(Inputs, "in.a");
	auto pinB = FindPinByKey<BlueprintPin_Float>(Inputs, "in.b");
	auto pinOut = FindPinByKey<BlueprintPin_Boolean>(Outputs, "out.result");

	if (!pinA || !pinB || !pinOut)
		return false;

	float a = pinA->Value;
	float b = pinB->Value;
	bool result = false;

	switch (m_Comparison)
	{
	case Comparison::Equal:        result = (a == b); break;
	case Comparison::NotEqual:     result = (a != b); break;
	case Comparison::Less:         result = (a < b); break;
	case Comparison::LessEqual:    result = (a <= b); break;
	case Comparison::Greater:      result = (a > b); break;
	case Comparison::GreaterEqual: result = (a >= b); break;
	case Comparison::NearlyEqual:  result = (std::abs(a - b) < m_Tolerance); break;
	}

	pinOut->Value = result;
	return true;
}

void CompareNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("%s", m_Title.c_str());
}

// ----- LogicGateNode -----
LogicGateNode::LogicGateNode(Operation op, const std::string& title, int numInputs)
	: m_Operation(op), m_Title(title), m_NumInputs(numInputs)
{
	Title = m_Title;
	NodeSize = { (float)180, (float)100 + (numInputs * (float)24) };
	SetSize(NodeSize);

	for (int i = 0; i < m_NumInputs; ++i)
	{
		auto in = std::make_shared<BlueprintPin_Boolean>();
		in->SetName("In " + std::to_string(i));
		in->PinKey = "in." + std::to_string(i);
		in->Type = EPinType::Input;
		AddPin(std::move(in));
	}

	auto out = std::make_shared<BlueprintPin_Boolean>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json LogicGateNode::SaveProperties() const
{
	nlohmann::json j;
	j["operation"] = static_cast<int>(m_Operation);
	j["numInputs"] = m_NumInputs;
	return j;
}

bool LogicGateNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("operation") && value["operation"].is_number_integer())
		m_Operation = static_cast<Operation>(value["operation"].get<int>());
	if (value.contains("numInputs") && value["numInputs"].is_number_integer())
		m_NumInputs = value["numInputs"].get<int>();
	return true;
}

bool LogicGateNode::Execute()
{
	bool result = false;
	bool first = true;

	for (int i = 0; i < m_NumInputs; ++i)
	{
		auto pin = FindPinByKey<BlueprintPin_Boolean>(Inputs, "in." + std::to_string(i));
		if (!pin) continue;
		bool v = pin->Value;
		if (first) { result = v; first = false; }
		else
		{
			switch (m_Operation)
			{
			case Operation::And:  result = result && v; break;
			case Operation::Or:   result = result || v; break;
			case Operation::Xor:  result = result != v; break;
			case Operation::Nand: result = !(result && v); break;
			case Operation::Nor:  result = !(result || v); break;
			case Operation::Xnor: result = !(result != v); break;
			}
		}
	}

	auto pinOut = FindPinByKey<BlueprintPin_Boolean>(Outputs, "out.result");
	if (pinOut)
		pinOut->Value = result;
	return true;
}

void LogicGateNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("%s", m_Title.c_str());
}

// ----- NotNode -----
NotNode::NotNode()
{
	Title = "Not";
	NodeSize = { (float)160, (float)100 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_Boolean>();
	in->SetName("Input");
	in->PinKey = "in.input";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto out = std::make_shared<BlueprintPin_Boolean>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json NotNode::SaveProperties() const { return nlohmann::json::object(); }
bool NotNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool NotNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_Boolean>(Inputs, "in.input");
	auto pinOut = FindPinByKey<BlueprintPin_Boolean>(Outputs, "out.result");
	if (!pinIn || !pinOut) return false;
	pinOut->Value = !pinIn->Value;
	return true;
}

void NotNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("Not");
}
// ============================================================================
// CONTROL FLOW NODES
// ============================================================================

// ----- SequenceNode -----
SequenceNode::SequenceNode(int numOutputs)
	: m_NumOutputs(numOutputs), m_CurrentOutput(0)
{
	Title = "Sequence";
	NodeSize = { (float)180, (float)100 + (numOutputs * (float)24) };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	for (int i = 0; i < m_NumOutputs; ++i)
	{
		auto out = std::make_shared<BlueprintFlowPin>();
		out->SetName("Out " + std::to_string(i));
		out->PinKey = "exec.out." + std::to_string(i);
		out->Type = EPinType::Output;
		AddPin(std::move(out));
	}
}

nlohmann::json SequenceNode::SaveProperties() const
{
	nlohmann::json j;
	j["numOutputs"] = m_NumOutputs;
	return j;
}

bool SequenceNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("numOutputs") && value["numOutputs"].is_number_integer())
		m_NumOutputs = value["numOutputs"].get<int>();
	return true;
}

BlueprintNode::ExecutionResult SequenceNode::ExecuteFlow()
{
	if (m_CurrentOutput >= m_NumOutputs)
		m_CurrentOutput = 0;
	std::string key = "exec.out." + std::to_string(m_CurrentOutput);
	m_CurrentOutput = (m_CurrentOutput + 1) % m_NumOutputs;
	return BlueprintNode::ExecutionResult::Continue(key);
}

void SequenceNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("Sequence");
}

// ----- DoOnceNode -----
DoOnceNode::DoOnceNode()
{
	Title = "Do Once";
	NodeSize = { (float)180, (float)100 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto out = std::make_shared<BlueprintFlowPin>();
	out->SetName("exec");
	out->PinKey = "exec.out";
	out->Type = EPinType::Output;
	AddPin(std::move(out));

	auto resetIn = std::make_shared<BlueprintFlowPin>();
	resetIn->SetName("reset");
	resetIn->PinKey = "exec.in.reset";
	resetIn->Type = EPinType::Input;
	AddPin(std::move(resetIn));
}

nlohmann::json DoOnceNode::SaveProperties() const
{
	nlohmann::json j;
	j["hasExecuted"] = m_HasExecuted;
	j["startClosed"] = m_StartClosed;
	return j;
}

bool DoOnceNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("hasExecuted") && value["hasExecuted"].is_boolean())
		m_HasExecuted = value["hasExecuted"].get<bool>();
	if (value.contains("startClosed") && value["startClosed"].is_boolean())
		m_StartClosed = value["startClosed"].get<bool>();
	return true;
}

BlueprintNode::ExecutionResult DoOnceNode::ExecuteFlow()
{
	// Check if reset pin has a connection (triggered externally)
	auto resetPin = FindPinByKey<BlueprintFlowPin>(Inputs, "exec.in.reset");
	if (resetPin && !resetPin->Connections.empty())
	{
		m_HasExecuted = false;
	}

	if (m_HasExecuted)
		return BlueprintNode::ExecutionResult::Complete();

	m_HasExecuted = true;
	return BlueprintNode::ExecutionResult::Continue("exec.out");
}

void DoOnceNode::Reset()
{
	m_HasExecuted = false;
}

void DoOnceNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("Do Once");
}

// ----- FlipFlopNode -----
FlipFlopNode::FlipFlopNode()
{
	Title = "Flip Flop";
	NodeSize = { (float)180, (float)100 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto aOut = std::make_shared<BlueprintFlowPin>();
	aOut->SetName("A");
	aOut->PinKey = "exec.out.a";
	aOut->Type = EPinType::Output;
	AddPin(std::move(aOut));

	auto bOut = std::make_shared<BlueprintFlowPin>();
	bOut->SetName("B");
	bOut->PinKey = "exec.out.b";
	bOut->Type = EPinType::Output;
	AddPin(std::move(bOut));
}

nlohmann::json FlipFlopNode::SaveProperties() const
{
	nlohmann::json j;
	j["state"] = m_State;
	return j;
}

bool FlipFlopNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("state") && value["state"].is_boolean())
		m_State = value["state"].get<bool>();
	return true;
}

BlueprintNode::ExecutionResult FlipFlopNode::ExecuteFlow()
{
	m_State = !m_State;
	return m_State ? BlueprintNode::ExecutionResult::Continue("exec.out.a") : BlueprintNode::ExecutionResult::Continue("exec.out.b");
}

void FlipFlopNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("Flip Flop");
}

// ----- GateNode -----
GateNode::GateNode()
{
	Title = "Gate";
	NodeSize = { (float)180, (float)100 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto out = std::make_shared<BlueprintFlowPin>();
	out->SetName("exec");
	out->PinKey = "exec.out";
	out->Type = EPinType::Output;
	AddPin(std::move(out));

	auto openIn = std::make_shared<BlueprintPin_Boolean>();
	openIn->SetName("Is Open");
	openIn->PinKey = "in.isopen";
	openIn->Type = EPinType::Input;
	AddPin(std::move(openIn));
}

nlohmann::json GateNode::SaveProperties() const
{
	nlohmann::json j;
	j["isOpen"] = m_IsOpen;
	return j;
}

bool GateNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("isOpen") && value["isOpen"].is_boolean())
		m_IsOpen = value["isOpen"].get<bool>();
	return true;
}

BlueprintNode::ExecutionResult GateNode::ExecuteFlow()
{
	if (m_IsOpen)
		return BlueprintNode::ExecutionResult::Continue("exec.out");
	return BlueprintNode::ExecutionResult::Complete();
}

void GateNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("Gate");
}

// ----- DelayNode -----
DelayNode::DelayNode()
{
	Title = "Delay";
	NodeSize = { (float)180, (float)110 };
	SetSize(NodeSize);
	bTickAllowed = true;
}

nlohmann::json DelayNode::SaveProperties() const
{
	nlohmann::json j;
	j["duration"] = m_Duration;
	return j;
}

bool DelayNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("duration") && value["duration"].is_number_float())
		m_Duration = value["duration"].get<float>();
	return true;
}

BlueprintNode::ExecutionResult DelayNode::ExecuteFlow()
{
	m_Elapsed = 0.0f;
	m_IsDelaying = true;
	return BlueprintNode::ExecutionResult::Complete(); // Will resume via Tick
}

void DelayNode::Tick(double dt)
{
	if (!m_IsDelaying)
		return;

	m_Elapsed += static_cast<float>(dt);
	if (m_Elapsed >= m_Duration)
	{
		m_IsDelaying = false;
		if (m_ResumeCallback)
			m_ResumeCallback();
	}
}

void DelayNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("Delay");
}

// ----- ForLoopNode -----
ForLoopNode::ForLoopNode()
{
	Title = "For Loop";
	NodeSize = { (float)200, (float)140 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto loopOut = std::make_shared<BlueprintFlowPin>();
	loopOut->SetName("loop");
	loopOut->PinKey = "exec.out.loop";
	loopOut->Type = EPinType::Output;
	AddPin(std::move(loopOut));

	auto completedOut = std::make_shared<BlueprintFlowPin>();
	completedOut->SetName("completed");
	completedOut->PinKey = "exec.out.completed";
	completedOut->Type = EPinType::Output;
	AddPin(std::move(completedOut));

	auto firstIdx = std::make_shared<BlueprintPin_Integer>();
	firstIdx->SetName("First Index");
	firstIdx->PinKey = "in.first";
	firstIdx->Type = EPinType::Input;
	AddPin(std::move(firstIdx));

	auto lastIdx = std::make_shared<BlueprintPin_Integer>();
	lastIdx->SetName("Last Index");
	lastIdx->PinKey = "in.last";
	lastIdx->Type = EPinType::Input;
	AddPin(std::move(lastIdx));

	auto step = std::make_shared<BlueprintPin_Integer>();
	step->SetName("Step");
	step->PinKey = "in.step";
	step->Type = EPinType::Input;
	AddPin(std::move(step));

	auto idxOut = std::make_shared<BlueprintPin_Integer>();
	idxOut->SetName("Index");
	idxOut->PinKey = "out.index";
	idxOut->Type = EPinType::Output;
	AddPin(std::move(idxOut));
}

nlohmann::json ForLoopNode::SaveProperties() const
{
	nlohmann::json j;
	j["firstIndex"] = m_FirstIndex;
	j["lastIndex"] = m_LastIndex;
	j["step"] = m_Step;
	return j;
}

bool ForLoopNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("firstIndex") && value["firstIndex"].is_number_integer())
		m_FirstIndex = value["firstIndex"].get<int>();
	if (value.contains("lastIndex") && value["lastIndex"].is_number_integer())
		m_LastIndex = value["lastIndex"].get<int>();
	if (value.contains("step") && value["step"].is_number_integer())
		m_Step = value["step"].get<int>();
	return true;
}

BlueprintNode::ExecutionResult ForLoopNode::ExecuteFlow()
{
	m_CurrentIndex = m_FirstIndex;
	auto pinOut = FindPinByKey<BlueprintPin_Integer>(Outputs, "out.index");
	if (pinOut)
		pinOut->Value = m_CurrentIndex;

	if (m_Step > 0 && m_CurrentIndex > m_LastIndex)
		return BlueprintNode::ExecutionResult::Continue("exec.out.completed");
	if (m_Step < 0 && m_CurrentIndex < m_LastIndex)
		return BlueprintNode::ExecutionResult::Continue("exec.out.completed");
	if (m_Step == 0)
		return BlueprintNode::ExecutionResult::Continue("exec.out.completed");

	return BlueprintNode::ExecutionResult::Continue("exec.out.loop");
}

void ForLoopNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("For Loop");
}

// ----- WhileLoopNode -----
WhileLoopNode::WhileLoopNode()
{
	Title = "While Loop";
	NodeSize = { (float)180, (float)120 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto loopOut = std::make_shared<BlueprintFlowPin>();
	loopOut->SetName("loop");
	loopOut->PinKey = "exec.out.loop";
	loopOut->Type = EPinType::Output;
	AddPin(std::move(loopOut));

	auto completedOut = std::make_shared<BlueprintFlowPin>();
	completedOut->SetName("completed");
	completedOut->PinKey = "exec.out.completed";
	completedOut->Type = EPinType::Output;
	AddPin(std::move(completedOut));
}

nlohmann::json WhileLoopNode::SaveProperties() const { return nlohmann::json::object(); }
bool WhileLoopNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

BlueprintNode::ExecutionResult WhileLoopNode::ExecuteFlow()
{
	return BlueprintNode::ExecutionResult::Continue("exec.out.loop");
}

void WhileLoopNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::Text("While Loop");
}
// ============================================================================
// VARIABLE NODES
// ============================================================================

// ----- GetVariableNode -----
GetVariableNode::GetVariableNode()
{
	Title = "Get Variable";
	NodeSize = { (float)200, (float)100 };
	SetSize(NodeSize);

	auto out = std::make_shared<BlueprintPin_Float>();
	out->SetName("Value");
	out->PinKey = "out.value";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json GetVariableNode::SaveProperties() const
{
	nlohmann::json j;
	j["variableName"] = m_VariableName;
	j["variableType"] = m_VariableType;
	return j;
}

bool GetVariableNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("variableName") && value["variableName"].is_string())
		m_VariableName = value["variableName"].get<std::string>();
	if (value.contains("variableType") && value["variableType"].is_string())
		m_VariableType = value["variableType"].get<std::string>();
	return true;
}

bool GetVariableNode::Execute()
{
	auto& registry = VariableRegistry::Get();
	auto pinOut = FindPinByKey<BlueprintPin_Float>(Outputs, "out.value");
	if (!pinOut)
		return false;

	if (m_VariableType == "float")
	{
		float val = 0.0f;
		if (registry.GetVariable(m_VariableName, val))
			pinOut->Value = val;
	}
	else if (m_VariableType == "int")
	{
		int val = 0;
		if (registry.GetVariable(m_VariableName, val))
			pinOut->Value = static_cast<float>(val);
	}
	else if (m_VariableType == "bool")
	{
		bool val = false;
		if (registry.GetVariable(m_VariableName, val))
			pinOut->Value = val ? 1.0f : 0.0f;
	}
	return true;
}

void GetVariableNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::InputText("##VarName", &m_VariableName);
	ImGui::SameLine();
	ImGui::SetNextItemWidth(100.f);
	ImGui::InputText("##VarType", &m_VariableType);
}

// ----- SetVariableNode -----
SetVariableNode::SetVariableNode()
{
	Title = "Set Variable";
	NodeSize = { (float)200, (float)120 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto execOut = std::make_shared<BlueprintFlowPin>();
	execOut->SetName("exec");
	execOut->PinKey = "exec.out";
	execOut->Type = EPinType::Output;
	AddPin(std::move(execOut));

	auto in = std::make_shared<BlueprintPin_Float>();
	in->SetName("Value");
	in->PinKey = "in.value";
	in->Type = EPinType::Input;
	AddPin(std::move(in));
}

nlohmann::json SetVariableNode::SaveProperties() const
{
	nlohmann::json j;
	j["variableName"] = m_VariableName;
	j["variableType"] = m_VariableType;
	return j;
}

bool SetVariableNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("variableName") && value["variableName"].is_string())
		m_VariableName = value["variableName"].get<std::string>();
	if (value.contains("variableType") && value["variableType"].is_string())
		m_VariableType = value["variableType"].get<std::string>();
	return true;
}

bool SetVariableNode::Execute()
{
	return true;
}

BlueprintNode::ExecutionResult SetVariableNode::ExecuteFlow()
{
	auto& registry = VariableRegistry::Get();
	auto pinIn = FindPinByKey<BlueprintPin_Float>(Inputs, "in.value");
	if (!pinIn)
		return BlueprintNode::ExecutionResult::Failure("SetVariable: missing Value pin");

	if (m_VariableType == "float")
		registry.SetVariable(m_VariableName, pinIn->Value);
	else if (m_VariableType == "int")
		registry.SetVariable(m_VariableName, static_cast<int>(pinIn->Value));
	else if (m_VariableType == "bool")
		registry.SetVariable(m_VariableName, pinIn->Value != 0.0f);

	return BlueprintNode::ExecutionResult::Continue("exec.out");
}

void SetVariableNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::InputText("##VarName", &m_VariableName);
	ImGui::SameLine();
	ImGui::SetNextItemWidth(100.f);
	ImGui::InputText("##VarType", &m_VariableType);
}

// ----- VariableRegistry implementation -----
VariableRegistry& VariableRegistry::Get()
{
	static VariableRegistry instance;
	return instance;
}

// ============================================================================
// CONVERSION NODES
// ============================================================================

// ----- ToStringNode -----
ToStringNode::ToStringNode()
{
	Title = "To String";
	NodeSize = { (float)180, (float)100 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_Float>();
	in->SetName("Value");
	in->PinKey = "in.value";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto out = std::make_shared<BlueprintPin_String>();
	out->SetName("String");
	out->PinKey = "out.string";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json ToStringNode::SaveProperties() const { return nlohmann::json::object(); }
bool ToStringNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool ToStringNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_Float>(Inputs, "in.value");
	auto pinOut = FindPinByKey<BlueprintPin_String>(Outputs, "out.string");
	if (!pinIn || !pinOut)
		return false;
	pinOut->Value = std::to_string(pinIn->Value);
	return true;
}

void ToStringNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Converts a number to a string.");
}

// ----- ToIntNode -----
ToIntNode::ToIntNode()
{
	Title = "To Int";
	NodeSize = { (float)180, (float)100 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_Float>();
	in->SetName("Value");
	in->PinKey = "in.value";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto out = std::make_shared<BlueprintPin_Integer>();
	out->SetName("Int");
	out->PinKey = "out.int";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json ToIntNode::SaveProperties() const { return nlohmann::json::object(); }
bool ToIntNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool ToIntNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_Float>(Inputs, "in.value");
	auto pinOut = FindPinByKey<BlueprintPin_Integer>(Outputs, "out.int");
	if (!pinIn || !pinOut)
		return false;
	pinOut->Value = static_cast<int>(pinIn->Value);
	return true;
}

void ToIntNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Converts a number to an integer.");
}

// ----- ToFloatNode -----
ToFloatNode::ToFloatNode()
{
	Title = "To Float";
	NodeSize = { (float)180, (float)100 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_Integer>();
	in->SetName("Value");
	in->PinKey = "in.value";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto out = std::make_shared<BlueprintPin_Float>();
	out->SetName("Float");
	out->PinKey = "out.float";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json ToFloatNode::SaveProperties() const { return nlohmann::json::object(); }
bool ToFloatNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool ToFloatNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_Integer>(Inputs, "in.value");
	auto pinOut = FindPinByKey<BlueprintPin_Float>(Outputs, "out.float");
	if (!pinIn || !pinOut)
		return false;
	pinOut->Value = static_cast<float>(pinIn->Value);
	return true;
}

void ToFloatNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Converts an integer to a float.");
}

// ----- ToBoolNode -----
ToBoolNode::ToBoolNode()
{
	Title = "To Bool";
	NodeSize = { (float)180, (float)100 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_Float>();
	in->SetName("Value");
	in->PinKey = "in.value";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto out = std::make_shared<BlueprintPin_Boolean>();
	out->SetName("Bool");
	out->PinKey = "out.bool";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json ToBoolNode::SaveProperties() const { return nlohmann::json::object(); }
bool ToBoolNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool ToBoolNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_Float>(Inputs, "in.value");
	auto pinOut = FindPinByKey<BlueprintPin_Boolean>(Outputs, "out.bool");
	if (!pinIn || !pinOut)
		return false;
	pinOut->Value = pinIn->Value != 0.0f;
	return true;
}

void ToBoolNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Converts a number to a boolean.");
}
// ============================================================================
// STRING NODES
// ============================================================================

// ----- StringConcatNode -----
StringConcatNode::StringConcatNode(int numInputs)
{
	Title = "String Concat";
	NodeSize = { (float)220, (float)120 };
	SetSize(NodeSize);

	auto inA = std::make_shared<BlueprintPin_String>();
	inA->SetName("A");
	inA->PinKey = "in.a";
	inA->Type = EPinType::Input;
	AddPin(std::move(inA));

	auto inB = std::make_shared<BlueprintPin_String>();
	inB->SetName("B");
	inB->PinKey = "in.b";
	inB->Type = EPinType::Input;
	AddPin(std::move(inB));

	auto out = std::make_shared<BlueprintPin_String>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json StringConcatNode::SaveProperties() const { return nlohmann::json::object(); }
bool StringConcatNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool StringConcatNode::Execute()
{
	auto pinA = FindPinByKey<BlueprintPin_String>(Inputs, "in.a");
	auto pinB = FindPinByKey<BlueprintPin_String>(Inputs, "in.b");
	auto pinOut = FindPinByKey<BlueprintPin_String>(Outputs, "out.result");
	if (!pinA || !pinB || !pinOut)
		return false;
	pinOut->Value = pinA->Value + pinB->Value;
	return true;
}

void StringConcatNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Concatenates two strings.");
}

// ----- StringFormatNode -----
StringFormatNode::StringFormatNode()
{
	Title = "String Format";
	NodeSize = { (float)220, (float)120 };
	SetSize(NodeSize);

	auto inFormat = std::make_shared<BlueprintPin_String>();
	inFormat->SetName("Format");
	inFormat->PinKey = "in.format";
	inFormat->Type = EPinType::Input;
	AddPin(std::move(inFormat));

	auto inValue = std::make_shared<BlueprintPin_String>();
	inValue->SetName("Value");
	inValue->PinKey = "in.value";
	inValue->Type = EPinType::Input;
	AddPin(std::move(inValue));

	auto out = std::make_shared<BlueprintPin_String>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json StringFormatNode::SaveProperties() const { return nlohmann::json::object(); }
bool StringFormatNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool StringFormatNode::Execute()
{
	auto pinFormat = FindPinByKey<BlueprintPin_String>(Inputs, "in.format");
	auto pinValue = FindPinByKey<BlueprintPin_String>(Inputs, "in.value");
	auto pinOut = FindPinByKey<BlueprintPin_String>(Outputs, "out.result");
	if (!pinFormat || !pinValue || !pinOut)
		return false;
	// Simple {0} replacement
	std::string result = pinFormat->Value;
	size_t pos = result.find("{0}");
	if (pos != std::string::npos)
		result.replace(pos, 3, pinValue->Value);
	pinOut->Value = result;
	return true;
}

void StringFormatNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Formats a string with {0} placeholder.");
}

// ----- StringLengthNode -----
StringLengthNode::StringLengthNode()
{
	Title = "String Length";
	NodeSize = { (float)200, (float)100 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_String>();
	in->SetName("String");
	in->PinKey = "in.string";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto out = std::make_shared<BlueprintPin_Integer>();
	out->SetName("Length");
	out->PinKey = "out.length";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json StringLengthNode::SaveProperties() const { return nlohmann::json::object(); }
bool StringLengthNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool StringLengthNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_String>(Inputs, "in.string");
	auto pinOut = FindPinByKey<BlueprintPin_Integer>(Outputs, "out.length");
	if (!pinIn || !pinOut)
		return false;
	pinOut->Value = static_cast<int>(pinIn->Value.size());
	return true;
}

void StringLengthNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Returns the length of a string.");
}

// ----- StringSubstringNode -----
StringSubstringNode::StringSubstringNode()
{
	Title = "String Substring";
	NodeSize = { (float)220, (float)140 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_String>();
	in->SetName("String");
	in->PinKey = "in.string";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto inStart = std::make_shared<BlueprintPin_Integer>();
	inStart->SetName("Start");
	inStart->PinKey = "in.start";
	inStart->Type = EPinType::Input;
	AddPin(std::move(inStart));

	auto inLength = std::make_shared<BlueprintPin_Integer>();
	inLength->SetName("Length");
	inLength->PinKey = "in.length";
	inLength->Type = EPinType::Input;
	AddPin(std::move(inLength));

	auto out = std::make_shared<BlueprintPin_String>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json StringSubstringNode::SaveProperties() const { return nlohmann::json::object(); }
bool StringSubstringNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool StringSubstringNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_String>(Inputs, "in.string");
	auto pinStart = FindPinByKey<BlueprintPin_Integer>(Inputs, "in.start");
	auto pinLength = FindPinByKey<BlueprintPin_Integer>(Inputs, "in.length");
	auto pinOut = FindPinByKey<BlueprintPin_String>(Outputs, "out.result");
	if (!pinIn || !pinStart || !pinLength || !pinOut)
		return false;

	const std::string& s = pinIn->Value;
	int start = pinStart->Value;
	int len = pinLength->Value;
	if (start < 0) start = 0;
	if (start > static_cast<int>(s.size())) start = static_cast<int>(s.size());
	if (len < 0) len = 0;
	if (start + len > static_cast<int>(s.size())) len = static_cast<int>(s.size()) - start;
	pinOut->Value = s.substr(start, len);
	return true;
}

void StringSubstringNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Extracts a substring.");
}

// ----- StringContainsNode -----
StringContainsNode::StringContainsNode()
{
	Title = "String Contains";
	NodeSize = { (float)220, (float)120 };
	SetSize(NodeSize);

	auto in = std::make_shared<BlueprintPin_String>();
	in->SetName("String");
	in->PinKey = "in.string";
	in->Type = EPinType::Input;
	AddPin(std::move(in));

	auto inSubstr = std::make_shared<BlueprintPin_String>();
	inSubstr->SetName("Substring");
	inSubstr->PinKey = "in.substring";
	inSubstr->Type = EPinType::Input;
	AddPin(std::move(inSubstr));

	auto out = std::make_shared<BlueprintPin_Boolean>();
	out->SetName("Contains");
	out->PinKey = "out.contains";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json StringContainsNode::SaveProperties() const { return nlohmann::json::object(); }
bool StringContainsNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

bool StringContainsNode::Execute()
{
	auto pinIn = FindPinByKey<BlueprintPin_String>(Inputs, "in.string");
	auto pinSubstr = FindPinByKey<BlueprintPin_String>(Inputs, "in.substring");
	auto pinOut = FindPinByKey<BlueprintPin_Boolean>(Outputs, "out.contains");
	if (!pinIn || !pinSubstr || !pinOut)
		return false;
	pinOut->Value = pinIn->Value.find(pinSubstr->Value) != std::string::npos;
	return true;
}

void StringContainsNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::Text("Checks if a string contains a substring.");
}
// ============================================================================
// VECTOR NODES
// ============================================================================

// ----- Vector2Node -----
Vector2Node::Vector2Node()
{
	Title = "Vector2";
	NodeSize = { (float)200, (float)120 };
	SetSize(NodeSize);

	auto out = std::make_shared<BlueprintPin_Vector2>();
	out->SetName("Vector2");
	out->PinKey = "out.vector2";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json Vector2Node::SaveProperties() const
{
	nlohmann::json j;
	j["x"] = m_X;
	j["y"] = m_Y;
	return j;
}

bool Vector2Node::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("x") && value["x"].is_number())
		m_X = value["x"].get<float>();
	if (value.contains("y") && value["y"].is_number())
		m_Y = value["y"].get<float>();
	return true;
}

bool Vector2Node::Execute()
{
	auto pinOut = FindPinByKey<BlueprintPin_Vector2>(Outputs, "out.vector2");
	if (!pinOut)
		return false;
	pinOut->Value = glm::vec2(m_X, m_Y);
	return true;
}

void Vector2Node::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth((AbsoluteRect.Size().x - 32.f) * 0.5f - 4.f);
	ImGui::InputFloat("X", &m_X);
	ImGui::SameLine();
	ImGui::SetNextItemWidth((AbsoluteRect.Size().x - 32.f) * 0.5f - 4.f);
	ImGui::InputFloat("Y", &m_Y);
}

// ----- Vector3Node -----
Vector3Node::Vector3Node()
{
	Title = "Vector3";
	NodeSize = { (float)200, (float)140 };
	SetSize(NodeSize);

	auto out = std::make_shared<BlueprintPin_Vector3>();
	out->SetName("Vector3");
	out->PinKey = "out.vector3";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json Vector3Node::SaveProperties() const
{
	nlohmann::json j;
	j["x"] = m_X;
	j["y"] = m_Y;
	j["z"] = m_Z;
	return j;
}

bool Vector3Node::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("x") && value["x"].is_number())
		m_X = value["x"].get<float>();
	if (value.contains("y") && value["y"].is_number())
		m_Y = value["y"].get<float>();
	if (value.contains("z") && value["z"].is_number())
		m_Z = value["z"].get<float>();
	return true;
}

bool Vector3Node::Execute()
{
	auto pinOut = FindPinByKey<BlueprintPin_Vector3>(Outputs, "out.vector3");
	if (!pinOut)
		return false;
	pinOut->Value = glm::vec3(m_X, m_Y, m_Z);
	return true;
}

void Vector3Node::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth((AbsoluteRect.Size().x - 32.f) * 0.33f - 6.f);
	ImGui::InputFloat("X", &m_X);
	ImGui::SameLine();
	ImGui::SetNextItemWidth((AbsoluteRect.Size().x - 32.f) * 0.33f - 6.f);
	ImGui::InputFloat("Y", &m_Y);
	ImGui::SameLine();
	ImGui::SetNextItemWidth((AbsoluteRect.Size().x - 32.f) * 0.33f - 6.f);
	ImGui::InputFloat("Z", &m_Z);
}

// ----- Vector2OpNode -----
Vector2OpNode::Vector2OpNode(Operation op, const std::string& title)
	: m_Operation(op), m_Title(title)
{
	Title = title;
	NodeSize = { (float)220, (float)140 };
	SetSize(NodeSize);

	auto inA = std::make_shared<BlueprintPin_Vector2>();
	inA->SetName("A");
	inA->PinKey = "in.a";
	inA->Type = EPinType::Input;
	AddPin(std::move(inA));

	auto inB = std::make_shared<BlueprintPin_Vector2>();
	inB->SetName("B");
	inB->PinKey = "in.b";
	inB->Type = EPinType::Input;
	AddPin(std::move(inB));

	auto out = std::make_shared<BlueprintPin_Vector2>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json Vector2OpNode::SaveProperties() const
{
	nlohmann::json j;
	j["operation"] = static_cast<int>(m_Operation);
	j["t"] = m_T;
	return j;
}

bool Vector2OpNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("operation") && value["operation"].is_number_integer())
		m_Operation = static_cast<Operation>(value["operation"].get<int>());
	if (value.contains("t") && value["t"].is_number())
		m_T = value["t"].get<float>();
	return true;
}

bool Vector2OpNode::Execute()
{
	auto pinA = FindPinByKey<BlueprintPin_Vector2>(Inputs, "in.a");
	auto pinB = FindPinByKey<BlueprintPin_Vector2>(Inputs, "in.b");
	auto pinOut = FindPinByKey<BlueprintPin_Vector2>(Outputs, "out.result");
	if (!pinA || !pinB || !pinOut)
		return false;

	const glm::vec2& a = pinA->Value;
	const glm::vec2& b = pinB->Value;

	switch (m_Operation)
	{
	case Operation::Add:
		pinOut->Value = a + b;
		break;
	case Operation::Subtract:
		pinOut->Value = a - b;
		break;
	case Operation::Multiply:
		pinOut->Value = a * b;
		break;
	case Operation::Divide:
		pinOut->Value = a / b;
		break;
	case Operation::Dot:
		pinOut->Value = glm::vec2(glm::dot(a, b), 0.0f);
		break;
	case Operation::Length:
		pinOut->Value = glm::vec2(glm::length(a), 0.0f);
		break;
	case Operation::LengthSquared:
		pinOut->Value = glm::vec2(glm::dot(a, a), 0.0f);
		break;
	case Operation::Normalize:
		pinOut->Value = glm::normalize(a);
		break;
	case Operation::Distance:
		pinOut->Value = glm::vec2(glm::distance(a, b), 0.0f);
		break;
	case Operation::Lerp:
		pinOut->Value = glm::mix(a, b, m_T);
		break;
	}
	return true;
}

void Vector2OpNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	const char* opNames[] = { "Add", "Subtract", "Multiply", "Divide", "Dot", "Length", "LengthSquared", "Normalize", "Distance", "Lerp" };
	int opIndex = static_cast<int>(m_Operation);
	if (ImGui::Combo("##Op", &opIndex, opNames, IM_ARRAYSIZE(opNames)))
		m_Operation = static_cast<Operation>(opIndex);

	if (m_Operation == Operation::Lerp)
	{
		ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
		ImGui::SliderFloat("T", &m_T, 0.0f, 1.0f);
	}
}

// ----- Vector3OpNode -----
Vector3OpNode::Vector3OpNode(Operation op, const std::string& title)
	: m_Operation(op), m_Title(title)
{
	Title = title;
	NodeSize = { (float)220, (float)140 };
	SetSize(NodeSize);

	auto inA = std::make_shared<BlueprintPin_Vector3>();
	inA->SetName("A");
	inA->PinKey = "in.a";
	inA->Type = EPinType::Input;
	AddPin(std::move(inA));

	auto inB = std::make_shared<BlueprintPin_Vector3>();
	inB->SetName("B");
	inB->PinKey = "in.b";
	inB->Type = EPinType::Input;
	AddPin(std::move(inB));

	auto out = std::make_shared<BlueprintPin_Vector3>();
	out->SetName("Result");
	out->PinKey = "out.result";
	out->Type = EPinType::Output;
	AddPin(std::move(out));
}

nlohmann::json Vector3OpNode::SaveProperties() const
{
	nlohmann::json j;
	j["operation"] = static_cast<int>(m_Operation);
	j["t"] = m_T;
	return j;
}

bool Vector3OpNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("operation") && value["operation"].is_number_integer())
		m_Operation = static_cast<Operation>(value["operation"].get<int>());
	if (value.contains("t") && value["t"].is_number())
		m_T = value["t"].get<float>();
	return true;
}

bool Vector3OpNode::Execute()
{
	auto pinA = FindPinByKey<BlueprintPin_Vector3>(Inputs, "in.a");
	auto pinB = FindPinByKey<BlueprintPin_Vector3>(Inputs, "in.b");
	auto pinOut = FindPinByKey<BlueprintPin_Vector3>(Outputs, "out.result");
	if (!pinA || !pinB || !pinOut)
		return false;

	const glm::vec3& a = pinA->Value;
	const glm::vec3& b = pinB->Value;

	switch (m_Operation)
	{
	case Operation::Add:
		pinOut->Value = a + b;
		break;
	case Operation::Subtract:
		pinOut->Value = a - b;
		break;
	case Operation::Multiply:
		pinOut->Value = a * b;
		break;
	case Operation::Divide:
		pinOut->Value = a / b;
		break;
	case Operation::Dot:
		pinOut->Value = glm::vec3(glm::dot(a, b), 0.0f, 0.0f);
		break;
	case Operation::Cross:
		pinOut->Value = glm::cross(a, b);
		break;
	case Operation::Length:
		pinOut->Value = glm::vec3(glm::length(a), 0.0f, 0.0f);
		break;
	case Operation::LengthSquared:
		pinOut->Value = glm::vec3(glm::dot(a, a), 0.0f, 0.0f);
		break;
	case Operation::Normalize:
		pinOut->Value = glm::normalize(a);
		break;
	case Operation::Distance:
		pinOut->Value = glm::vec3(glm::distance(a, b), 0.0f, 0.0f);
		break;
	case Operation::Lerp:
		pinOut->Value = glm::mix(a, b, m_T);
		break;
	}
	return true;
}

void Vector3OpNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	const char* opNames[] = { "Add", "Subtract", "Multiply", "Divide", "Dot", "Cross", "Length", "LengthSquared", "Normalize", "Distance", "Lerp" };
	int opIndex = static_cast<int>(m_Operation);
	if (ImGui::Combo("##Op", &opIndex, opNames, IM_ARRAYSIZE(opNames)))
		m_Operation = static_cast<Operation>(opIndex);

	if (m_Operation == Operation::Lerp)
	{
		ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
		ImGui::SliderFloat("T", &m_T, 0.0f, 1.0f);
	}
}
// ============================================================================
// DEBUG/UTILITY NODES
// ============================================================================

// ----- PrintNode -----
PrintNode::PrintNode()
{
	Title = "Print";
	NodeSize = { (float)220, (float)120 };
	SetSize(NodeSize);

	auto execIn = std::make_shared<BlueprintFlowPin>();
	execIn->SetName("exec");
	execIn->PinKey = "exec.in";
	execIn->Type = EPinType::Input;
	AddPin(std::move(execIn));

	auto execOut = std::make_shared<BlueprintFlowPin>();
	execOut->SetName("exec");
	execOut->PinKey = "exec.out";
	execOut->Type = EPinType::Output;
	AddPin(std::move(execOut));

	auto in = std::make_shared<BlueprintPin_String>();
	in->SetName("String");
	in->PinKey = "in.string";
	in->Type = EPinType::Input;
	AddPin(std::move(in));
}

nlohmann::json PrintNode::SaveProperties() const
{
	nlohmann::json j;
	j["prefix"] = m_Prefix;
	j["printToConsole"] = m_PrintToConsole;
	j["printToLog"] = m_PrintToLog;
	return j;
}

bool PrintNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("prefix") && value["prefix"].is_string())
		m_Prefix = value["prefix"].get<std::string>();
	if (value.contains("printToConsole") && value["printToConsole"].is_boolean())
		m_PrintToConsole = value["printToConsole"].get<bool>();
	if (value.contains("printToLog") && value["printToLog"].is_boolean())
		m_PrintToLog = value["printToLog"].get<bool>();
	return true;
}

bool PrintNode::Execute()
{
	return true;
}

BlueprintNode::ExecutionResult PrintNode::ExecuteFlow()
{
	auto pinIn = FindPinByKey<BlueprintPin_String>(Inputs, "in.string");
	if (pinIn)
	{
		std::string message = m_Prefix.empty() ? pinIn->Value : (m_Prefix + ": " + pinIn->Value);
		if (m_PrintToConsole)
			ArcLog(NOTE, message);
		if (m_PrintToLog)
			ArcLog(NOTE, message);
	}
	return BlueprintNode::ExecutionResult::Continue("exec.out");
}

void PrintNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::InputText("##Prefix", &m_Prefix);
	ImGui::Checkbox("Print to Console", &m_PrintToConsole);
	ImGui::SameLine();
	ImGui::Checkbox("Print to Log", &m_PrintToLog);
}

// ----- CommentNode -----
CommentNode::CommentNode()
{
	Title = "Comment";
	NodeSize = { (float)200, (float)100 };
	SetSize(NodeSize);
}

nlohmann::json CommentNode::SaveProperties() const
{
	nlohmann::json j;
	j["comment"] = m_Comment;
	j["colorR"] = m_Color.x;
	j["colorG"] = m_Color.y;
	j["colorB"] = m_Color.z;
	j["colorA"] = m_Color.w;
	j["fontSize"] = m_FontSize;
	return j;
}

bool CommentNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
{
	if (value.contains("comment") && value["comment"].is_string())
		m_Comment = value["comment"].get<std::string>();
	if (value.contains("colorR") && value["colorR"].is_number())
		m_Color.x = value["colorR"].get<float>();
	if (value.contains("colorG") && value["colorG"].is_number())
		m_Color.y = value["colorG"].get<float>();
	if (value.contains("colorB") && value["colorB"].is_number())
		m_Color.z = value["colorB"].get<float>();
	if (value.contains("colorA") && value["colorA"].is_number())
		m_Color.w = value["colorA"].get<float>();
	if (value.contains("fontSize") && value["fontSize"].is_number())
		m_FontSize = value["fontSize"].get<float>();
	return true;
}

void CommentNode::DrawContents()
{
	ImGui::SetCursorScreenPos(AbsoluteRect.Min + ImVec2(16.f, 52.f));
	ImGui::SetNextItemWidth(AbsoluteRect.Size().x - 32.f);
	ImGui::InputTextMultiline("##Comment", &m_Comment, ImVec2(AbsoluteRect.Size().x - 32.f, 60.f));
	ImGui::ColorEdit4("Color", &m_Color.x);
	ImGui::SetNextItemWidth(100.f);
	ImGui::InputFloat("FontSize", &m_FontSize);
}

// ----- RerouteNode -----
RerouteNode::RerouteNode()
{
	Title = "Reroute";
	NodeSize = { (float)60, (float)60 };
	SetSize(NodeSize);
}

nlohmann::json RerouteNode::SaveProperties() const { return nlohmann::json::object(); }
bool RerouteNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic) { return true; }

void RerouteNode::DrawContents()
{
	// Reroute nodes have no visible contents
}
// ============================================================================
// FACTORY CREATE() METHODS
// ============================================================================

// ----- Math Binary Op factories -----
std::shared_ptr<NodeEditor::GraphNode> MathAddNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Add, "Add");
	node->TypeKey = "Math.Add";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathSubtractNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Subtract, "Subtract");
	node->TypeKey = "Math.Subtract";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathMultiplyNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Multiply, "Multiply");
	node->TypeKey = "Math.Multiply";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathDivideNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Divide, "Divide");
	node->TypeKey = "Math.Divide";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathModuloNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Modulo, "Modulo");
	node->TypeKey = "Math.Modulo";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathPowerNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Power, "Power");
	node->TypeKey = "Math.Power";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathMinNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Min, "Min");
	node->TypeKey = "Math.Min";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathMaxNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathBinaryOpNode>(MathBinaryOpNode::Operation::Max, "Max");
	node->TypeKey = "Math.Max";
	return node;
}

// ----- Math Unary Op factories -----
std::shared_ptr<NodeEditor::GraphNode> MathNegateNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Negate, "Negate");
	node->TypeKey = "Math.Negate";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathAbsNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Abs, "Abs");
	node->TypeKey = "Math.Abs";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathSqrtNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Sqrt, "Sqrt");
	node->TypeKey = "Math.Sqrt";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathSinNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Sin, "Sin");
	node->TypeKey = "Math.Sin";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathCosNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Cos, "Cos");
	node->TypeKey = "Math.Cos";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathTanNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Tan, "Tan");
	node->TypeKey = "Math.Tan";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathLogNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Log, "Log");
	node->TypeKey = "Math.Log";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathExpNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Exp, "Exp");
	node->TypeKey = "Math.Exp";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathFloorNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Floor, "Floor");
	node->TypeKey = "Math.Floor";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathCeilNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Ceil, "Ceil");
	node->TypeKey = "Math.Ceil";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathRoundNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Round, "Round");
	node->TypeKey = "Math.Round";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathSignNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathUnaryOpNode>(MathUnaryOpNode::Operation::Sign, "Sign");
	node->TypeKey = "Math.Sign";
	return node;
}

// ----- Math Constant factories -----
std::shared_ptr<NodeEditor::GraphNode> MathPiNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathConstantNode>(MathConstantNode::Constant::Pi, "Pi");
	node->TypeKey = "Math.Pi";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> MathE_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<MathConstantNode>(MathConstantNode::Constant::E, "E");
	node->TypeKey = "Math.E";
	return node;
}

// ----- Logic factories -----
std::shared_ptr<NodeEditor::GraphNode> BranchNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<BranchNode>();
	node->TypeKey = "Flow.Branch";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CompareEqualNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CompareNode>(CompareNode::Comparison::Equal, "Equal");
	node->TypeKey = "Logic.Equal";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CompareNotEqualNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CompareNode>(CompareNode::Comparison::NotEqual, "Not Equal");
	node->TypeKey = "Logic.NotEqual";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CompareLessNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CompareNode>(CompareNode::Comparison::Less, "Less");
	node->TypeKey = "Logic.Less";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CompareLessEqualNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CompareNode>(CompareNode::Comparison::LessEqual, "Less Equal");
	node->TypeKey = "Logic.LessEqual";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CompareGreaterNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CompareNode>(CompareNode::Comparison::Greater, "Greater");
	node->TypeKey = "Logic.Greater";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CompareGreaterEqualNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CompareNode>(CompareNode::Comparison::GreaterEqual, "Greater Equal");
	node->TypeKey = "Logic.GreaterEqual";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CompareNearlyEqualNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CompareNode>(CompareNode::Comparison::NearlyEqual, "Nearly Equal");
	node->TypeKey = "Logic.NearlyEqual";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> LogicAndNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<LogicGateNode>(LogicGateNode::Operation::And, "And");
	node->TypeKey = "Logic.And";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> LogicOrNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<LogicGateNode>(LogicGateNode::Operation::Or, "Or");
	node->TypeKey = "Logic.Or";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> LogicXorNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<LogicGateNode>(LogicGateNode::Operation::Xor, "Xor");
	node->TypeKey = "Logic.Xor";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> LogicNotNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<NotNode>();
	node->TypeKey = "Logic.Not";
	return node;
}

// ----- Control Flow factories -----
std::shared_ptr<NodeEditor::GraphNode> SequenceNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<SequenceNode>();
	node->TypeKey = "Flow.Sequence";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> DoOnceNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<DoOnceNode>();
	node->TypeKey = "Flow.DoOnce";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> FlipFlopNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<FlipFlopNode>();
	node->TypeKey = "Flow.FlipFlop";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> GateNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<GateNode>();
	node->TypeKey = "Flow.Gate";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> DelayNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<DelayNode>();
	node->TypeKey = "Flow.Delay";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> ForLoopNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<ForLoopNode>();
	node->TypeKey = "Flow.ForLoop";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> WhileLoopNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<WhileLoopNode>();
	node->TypeKey = "Flow.WhileLoop";
	return node;
}

// ----- Variable factories -----
std::shared_ptr<NodeEditor::GraphNode> GetVariableNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<GetVariableNode>();
	node->TypeKey = "Variables.Get";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> SetVariableNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<SetVariableNode>();
	node->TypeKey = "Variables.Set";
	return node;
}

// ----- Conversion factories -----
std::shared_ptr<NodeEditor::GraphNode> ToStringNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<ToStringNode>();
	node->TypeKey = "Conversion.ToString";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> ToIntNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<ToIntNode>();
	node->TypeKey = "Conversion.ToInt";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> ToFloatNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<ToFloatNode>();
	node->TypeKey = "Conversion.ToFloat";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> ToBoolNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<ToBoolNode>();
	node->TypeKey = "Conversion.ToBool";
	return node;
}

// ----- String factories -----
std::shared_ptr<NodeEditor::GraphNode> StringConcatNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<StringConcatNode>();
	node->TypeKey = "String.Concat";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> StringFormatNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<StringFormatNode>();
	node->TypeKey = "String.Format";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> StringLengthNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<StringLengthNode>();
	node->TypeKey = "String.Length";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> StringSubstringNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<StringSubstringNode>();
	node->TypeKey = "String.Substring";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> StringContainsNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<StringContainsNode>();
	node->TypeKey = "String.Contains";
	return node;
}

// ----- Vector factories -----
std::shared_ptr<NodeEditor::GraphNode> Vector2Node_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2Node>();
	node->TypeKey = "Vector.Vector2";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3Node_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3Node>();
	node->TypeKey = "Vector.Vector3";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector2AddNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2OpNode>(Vector2OpNode::Operation::Add, "Add");
	node->TypeKey = "Vector2.Add";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector2SubtractNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2OpNode>(Vector2OpNode::Operation::Subtract, "Subtract");
	node->TypeKey = "Vector2.Subtract";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector2MultiplyNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2OpNode>(Vector2OpNode::Operation::Multiply, "Multiply");
	node->TypeKey = "Vector2.Multiply";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector2DotNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2OpNode>(Vector2OpNode::Operation::Dot, "Dot");
	node->TypeKey = "Vector2.Dot";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector2LengthNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2OpNode>(Vector2OpNode::Operation::Length, "Length");
	node->TypeKey = "Vector2.Length";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector2NormalizeNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2OpNode>(Vector2OpNode::Operation::Normalize, "Normalize");
	node->TypeKey = "Vector2.Normalize";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector2LerpNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector2OpNode>(Vector2OpNode::Operation::Lerp, "Lerp");
	node->TypeKey = "Vector2.Lerp";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3AddNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3OpNode>(Vector3OpNode::Operation::Add, "Add");
	node->TypeKey = "Vector3.Add";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3SubtractNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3OpNode>(Vector3OpNode::Operation::Subtract, "Subtract");
	node->TypeKey = "Vector3.Subtract";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3DotNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3OpNode>(Vector3OpNode::Operation::Dot, "Dot");
	node->TypeKey = "Vector3.Dot";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3CrossNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3OpNode>(Vector3OpNode::Operation::Cross, "Cross");
	node->TypeKey = "Vector3.Cross";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3LengthNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3OpNode>(Vector3OpNode::Operation::Length, "Length");
	node->TypeKey = "Vector3.Length";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3NormalizeNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3OpNode>(Vector3OpNode::Operation::Normalize, "Normalize");
	node->TypeKey = "Vector3.Normalize";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> Vector3LerpNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<Vector3OpNode>(Vector3OpNode::Operation::Lerp, "Lerp");
	node->TypeKey = "Vector3.Lerp";
	return node;
}

// ----- Debug/Utility factories -----
std::shared_ptr<NodeEditor::GraphNode> PrintNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<PrintNode>();
	node->TypeKey = "Debug.Print";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> CommentNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<CommentNode>();
	node->TypeKey = "Debug.Comment";
	return node;
}

std::shared_ptr<NodeEditor::GraphNode> RerouteNode_Factory::Create(NodeEditorRegistery* Registery) const
{
	auto node = std::make_shared<RerouteNode>();
	node->TypeKey = "Debug.Reroute";
	return node;
}

} // namespace NodeEditor






