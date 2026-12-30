#pragma once
#include "BlueprintNode.h"
#include "BlueprintPins.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <type_traits>

namespace NodeEditor
{

// ============================================================================
// MATH NODES
// ============================================================================

class MathBinaryOpNode : public BlueprintNode
{
public:
	enum class Operation
	{
		Add,
		Subtract,
		Multiply,
		Divide,
		Modulo,
		Power,
		Min,
		Max
	};

	MathBinaryOpNode(Operation op, const std::string& title);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	Operation m_Operation;
	std::string m_Title;
};

class MathUnaryOpNode : public BlueprintNode
{
public:
	enum class Operation
	{
		Negate,
		Abs,
		Sqrt,
		Sin,
		Cos,
		Tan,
		Asin,
		Acos,
		Atan,
		Log,
		Log10,
		Exp,
		Floor,
		Ceil,
		Round,
		Sign
	};

	MathUnaryOpNode(Operation op, const std::string& title);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	Operation m_Operation;
	std::string m_Title;
};

class MathConstantNode : public BlueprintNode
{
public:
	enum class Constant
	{
		Pi,
		TwoPi,
		HalfPi,
		E,
		Sqrt2,
		Infinity,
		NaN
	};

	MathConstantNode(Constant c, const std::string& title);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	Constant m_Constant;
	std::string m_Title;
};

// ============================================================================
// LOGIC NODES
// ============================================================================

class BranchNode : public BlueprintNode
{
public:
	BranchNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;

protected:
	void DrawContents() override;
};

class CompareNode : public BlueprintNode
{
public:
	enum class Comparison
	{
		Equal,
		NotEqual,
		Less,
		LessEqual,
		Greater,
		GreaterEqual,
		NearlyEqual
	};

	CompareNode(Comparison comp, const std::string& title);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	Comparison m_Comparison;
	std::string m_Title;
	float m_Tolerance = 0.0001f;
};

class LogicGateNode : public BlueprintNode
{
public:
	enum class Operation
	{
		And,
		Or,
		Xor,
		Nand,
		Nor,
		Xnor
	};

	LogicGateNode(Operation op, const std::string& title, int numInputs = 2);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	Operation m_Operation;
	std::string m_Title;
	int m_NumInputs;
};

class NotNode : public BlueprintNode
{
public:
	NotNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

// ============================================================================
// CONTROL FLOW NODES
// ============================================================================

class SequenceNode : public BlueprintNode
{
public:
	SequenceNode(int numOutputs = 2);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	ExecutionResult ExecuteFlow() override;

	protected:
		void DrawContents() override;

		int m_NumOutputs;
		int m_CurrentOutput = 0;
	};

class DoOnceNode : public BlueprintNode
{
public:
	DoOnceNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	ExecutionResult ExecuteFlow() override;
	void Reset();

protected:
	void DrawContents() override;

	bool m_HasExecuted = false;
	bool m_StartClosed = false;
};

class FlipFlopNode : public BlueprintNode
{
public:
	FlipFlopNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	ExecutionResult ExecuteFlow() override;

	protected:
		void DrawContents() override;

		bool m_State = false;
	};

class GateNode : public BlueprintNode
{
public:
	GateNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	ExecutionResult ExecuteFlow() override;

	protected:
		void DrawContents() override;

		bool m_IsOpen = true;
	};

class DelayNode : public BlueprintNode
{
public:
	DelayNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	ExecutionResult ExecuteFlow() override;
	void Tick(double dt) override;

protected:
	void DrawContents() override;

	float m_Duration = 1.0f;
	float m_Elapsed = 0.0f;
	bool m_IsDelaying = false;
	std::function<void()> m_ResumeCallback;
};

class ForLoopNode : public BlueprintNode
{
public:
	ForLoopNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	ExecutionResult ExecuteFlow() override;

	protected:
		void DrawContents() override;

		int m_FirstIndex = 0;
		int m_LastIndex = 10;
		int m_Step = 1;
		int m_CurrentIndex = 0;
	};

class WhileLoopNode : public BlueprintNode
{
public:
	WhileLoopNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	ExecutionResult ExecuteFlow() override;

	protected:
		void DrawContents() override;
	};

	// ============================================================================
	// VARIABLE NODES
// ============================================================================

class GetVariableNode : public BlueprintNode
{
public:
	GetVariableNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	std::string m_VariableName;
	std::string m_VariableType = "float";
};

class SetVariableNode : public BlueprintNode
{
public:
	SetVariableNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;

	protected:
		void DrawContents() override;

		std::string m_VariableName;
		std::string m_VariableType = "float";
	};

class VariableRegistry
{
public:
	static VariableRegistry& Get();

	template<typename T>
	void SetVariable(const std::string& name, const T& value);

	template<typename T>
	bool GetVariable(const std::string& name, T& outValue) const;

	bool HasVariable(const std::string& name) const;
	std::string GetVariableType(const std::string& name) const;
	std::vector<std::string> GetAllVariableNames() const;
	void RemoveVariable(const std::string& name);
	void Clear();

private:
	VariableRegistry() = default;
	struct VariableData
	{
		std::string type;
		std::string stringValue;
		int intValue = 0;
		float floatValue = 0.0f;
		bool boolValue = false;
	};
	std::unordered_map<std::string, VariableData> m_Variables;
};

template<typename T>
void VariableRegistry::SetVariable(const std::string& name, const T& value)
{
	auto& data = m_Variables[name];
	data.type = typeid(T).name();
	if constexpr (std::is_same_v<T, float>)
	{
		data.floatValue = value;
		data.stringValue = std::to_string(value);
	}
	else if constexpr (std::is_same_v<T, int>)
	{
		data.intValue = value;
		data.stringValue = std::to_string(value);
	}
	else if constexpr (std::is_same_v<T, bool>)
	{
		data.boolValue = value;
		data.stringValue = value ? "true" : "false";
	}
	else if constexpr (std::is_same_v<T, std::string>)
	{
		data.stringValue = value;
	}
}

template<typename T>
bool VariableRegistry::GetVariable(const std::string& name, T& outValue) const
{
	auto it = m_Variables.find(name);
	if (it == m_Variables.end())
		return false;
	if constexpr (std::is_same_v<T, float>)
	{
		if (it->second.type != "float") return false;
		outValue = it->second.floatValue;
	}
	else if constexpr (std::is_same_v<T, int>)
	{
		if (it->second.type != "int") return false;
		outValue = it->second.intValue;
	}
	else if constexpr (std::is_same_v<T, bool>)
	{
		if (it->second.type != "bool") return false;
		outValue = it->second.boolValue;
	}
	else if constexpr (std::is_same_v<T, std::string>)
	{
		if (it->second.type != "string") return false;
		outValue = it->second.stringValue;
	}
	return true;
}

// ============================================================================
// CONVERSION NODES
// ============================================================================

class ToStringNode : public BlueprintNode
{
public:
	ToStringNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

class ToIntNode : public BlueprintNode
{
public:
	ToIntNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

class ToFloatNode : public BlueprintNode
{
public:
	ToFloatNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

class ToBoolNode : public BlueprintNode
{
public:
	ToBoolNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

// ============================================================================
// STRING NODES
// ============================================================================

class StringConcatNode : public BlueprintNode
{
public:
	StringConcatNode(int numInputs = 2);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	int m_NumInputs;
};

class StringFormatNode : public BlueprintNode
{
public:
	StringFormatNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	std::string m_Format = "{0}";
};

class StringLengthNode : public BlueprintNode
{
public:
	StringLengthNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

class StringSubstringNode : public BlueprintNode
{
public:
	StringSubstringNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

class StringContainsNode : public BlueprintNode
{
public:
	StringContainsNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;
};

// ============================================================================
// VECTOR NODES
// ============================================================================

class Vector2Node : public BlueprintNode
{
public:
	Vector2Node();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	float m_X = 0.0f;
	float m_Y = 0.0f;
};

class Vector3Node : public BlueprintNode
{
public:
	Vector3Node();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	float m_X = 0.0f;
	float m_Y = 0.0f;
	float m_Z = 0.0f;
};

class Vector2OpNode : public BlueprintNode
{
public:
	enum class Operation
	{
		Add,
		Subtract,
		Multiply,
		Divide,
		Dot,
		Length,
		LengthSquared,
		Normalize,
		Distance,
		Lerp
	};

	Vector2OpNode(Operation op, const std::string& title);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	Operation m_Operation;
	std::string m_Title;
	float m_T = 0.5f; // For Lerp
};

class Vector3OpNode : public BlueprintNode
{
public:
	enum class Operation
	{
		Add,
		Subtract,
		Multiply,
		Divide,
		Dot,
		Cross,
		Length,
		LengthSquared,
		Normalize,
		Distance,
		Lerp
	};

	Vector3OpNode(Operation op, const std::string& title);

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;

protected:
	void DrawContents() override;

	Operation m_Operation;
	std::string m_Title;
	float m_T = 0.5f; // For Lerp
};

// ============================================================================
// DEBUG/UTILITY NODES
// ============================================================================

class PrintNode : public BlueprintNode
{
public:
	PrintNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;

	protected:
		void DrawContents() override;

		std::string m_Prefix = "";
		bool m_PrintToConsole = true;
		bool m_PrintToLog = true;
	};

class CommentNode : public BlueprintNode
{
public:
	CommentNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override { return true; }

protected:
	void DrawContents() override;

	std::string m_Comment = "Comment";
	ImVec4 m_Color = ImVec4(0.5f, 0.5f, 0.5f, 1.0f);
	float m_FontSize = 14.0f;
};

class RerouteNode : public BlueprintNode
{
public:
	RerouteNode();

	nlohmann::json SaveProperties() const override;
	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override;
	bool Execute() override { return true; }

protected:
	void DrawContents() override;
};

// ============================================================================
// FACTORY CLASSES
// ============================================================================

// Math factories
struct MathAddNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Add"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathSubtractNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Subtract"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathMultiplyNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Multiply"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathDivideNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Divide"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathModuloNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Modulo"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathPowerNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Power"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathMinNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Min"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathMaxNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Max"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

struct MathNegateNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Negate"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathAbsNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Abs"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathSqrtNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Sqrt"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathSinNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Sin"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathCosNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Cos"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathTanNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Tan"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathLogNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Log"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathExpNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Exp"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathFloorNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Floor"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathCeilNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Ceil"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathRoundNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Round"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathSignNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Sign"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

struct MathPiNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.Pi"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct MathE_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Math.E"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

// Logic factories
struct BranchNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.Branch"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CompareEqualNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.Equal"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CompareNotEqualNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.NotEqual"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CompareLessNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.Less"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CompareLessEqualNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.LessEqual"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CompareGreaterNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.Greater"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CompareGreaterEqualNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.GreaterEqual"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CompareNearlyEqualNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.NearlyEqual"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

struct LogicAndNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.And"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct LogicOrNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.Or"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct LogicXorNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.Xor"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct LogicNotNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Logic.Not"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

// Control Flow factories
struct SequenceNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.Sequence"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct DoOnceNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.DoOnce"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct FlipFlopNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.FlipFlop"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct GateNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.Gate"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct DelayNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.Delay"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct ForLoopNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.ForLoop"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct WhileLoopNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Flow.WhileLoop"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

// Variable factories
struct GetVariableNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Variables.Get"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct SetVariableNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Variables.Set"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

// Conversion factories
struct ToStringNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Conversion.ToString"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct ToIntNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Conversion.ToInt"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct ToFloatNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Conversion.ToFloat"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct ToBoolNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Conversion.ToBool"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

// String factories
struct StringConcatNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "String.Concat"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct StringFormatNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "String.Format"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct StringLengthNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "String.Length"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct StringSubstringNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "String.Substring"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct StringContainsNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "String.Contains"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

// Vector factories
struct Vector2Node_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector.Vector2"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector3Node_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector.Vector3"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector2AddNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector2.Add"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector2SubtractNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector2.Subtract"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector2MultiplyNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector2.Multiply"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector2DotNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector2.Dot"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector2LengthNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector2.Length"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector2NormalizeNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector2.Normalize"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector2LerpNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector2.Lerp"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

struct Vector3AddNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector3.Add"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector3SubtractNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector3.Subtract"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector3DotNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector3.Dot"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector3CrossNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector3.Cross"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector3LengthNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector3.Length"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector3NormalizeNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector3.Normalize"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct Vector3LerpNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Vector3.Lerp"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

// Debug/Utility factories
struct PrintNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Debug.Print"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct CommentNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Debug.Comment"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };
struct RerouteNode_Factory : public GraphNodeFactory { std::string GetTypeKey() const override { return "Debug.Reroute"; } std::shared_ptr<GraphNode> Create(NodeEditorRegistery*) const override; };

} // namespace NodeEditor