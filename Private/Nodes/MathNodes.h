#pragma once
#include "BlueprintNode.h"
#include "BlueprintPins.h"
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <cmath>

// ============================================================================
// MATH NODES - Binary Operations
// ============================================================================

// Add Node (supports float, int, Vector2, Vector3, Vector4)
class MathAddNode : public BlueprintNode
{
public:
	MathAddNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathAddNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Add"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Subtract Node
class MathSubtractNode : public BlueprintNode
{
public:
	MathSubtractNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathSubtractNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Subtract"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Multiply Node
class MathMultiplyNode : public BlueprintNode
{
public:
	MathMultiplyNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathMultiplyNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Multiply"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Divide Node
class MathDivideNode : public BlueprintNode
{
public:
	MathDivideNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathDivideNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Divide"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Modulo Node
class MathModuloNode : public BlueprintNode
{
public:
	MathModuloNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathModuloNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Modulo"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Power Node
class MathPowerNode : public BlueprintNode
{
public:
	MathPowerNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathPowerNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Power"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// ============================================================================
// MATH NODES - Unary Operations
// ============================================================================

// Negate Node
class MathNegateNode : public BlueprintNode
{
public:
	MathNegateNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathNegateNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Negate"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Absolute Value Node
class MathAbsNode : public BlueprintNode
{
public:
	MathAbsNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathAbsNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Abs"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Sign Node
class MathSignNode : public BlueprintNode
{
public:
	MathSignNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathSignNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Sign"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Square Node
class MathSquareNode : public BlueprintNode
{
public:
	MathSquareNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathSquareNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Square"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Square Root Node
class MathSqrtNode : public BlueprintNode
{
public:
	MathSqrtNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathSqrtNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Sqrt"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Inverse Node (1/x)
class MathInverseNode : public BlueprintNode
{
public:
	MathInverseNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathInverseNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Inverse"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// ============================================================================
// MATH NODES - Trigonometry
// ============================================================================

// Sin Node
class MathSinNode : public BlueprintNode
{
public:
	MathSinNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathSinNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Sin"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Cos Node
class MathCosNode : public BlueprintNode
{
public:
	MathCosNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathCosNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Cos"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Tan Node
class MathTanNode : public BlueprintNode
{
public:
	MathTanNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathTanNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Tan"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Asin Node
class MathAsinNode : public BlueprintNode
{
public:
	MathAsinNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathAsinNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Asin"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Acos Node
class MathAcosNode : public BlueprintNode
{
public:
	MathAcosNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathAcosNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Acos"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Atan Node
class MathAtanNode : public BlueprintNode
{
public:
	MathAtanNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathAtanNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Atan"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Atan2 Node
class MathAtan2Node : public BlueprintNode
{
public:
	MathAtan2Node();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathAtan2Node_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Atan2"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Degrees to Radians
class MathDeg2RadNode : public BlueprintNode
{
public:
	MathDeg2RadNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathDeg2RadNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Deg2Rad"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Radians to Degrees
class MathRad2DegNode : public BlueprintNode
{
public:
	MathRad2DegNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathRad2DegNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Rad2Deg"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// ============================================================================
// MATH NODES - Rounding
// ============================================================================

// Floor Node
class MathFloorNode : public BlueprintNode
{
public:
	MathFloorNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathFloorNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Floor"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Ceil Node
class MathCeilNode : public BlueprintNode
{
public:
	MathCeilNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathCeilNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Ceil"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Round Node
class MathRoundNode : public BlueprintNode
{
public:
	MathRoundNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathRoundNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Round"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Trunc Node
class MathTruncNode : public BlueprintNode
{
public:
	MathTruncNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathTruncNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Trunc"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Frac Node (fractional part)
class MathFracNode : public BlueprintNode
{
public:
	MathFracNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathFracNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Frac"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// ============================================================================
// MATH NODES - Clamping
// ============================================================================

// Min Node
class MathMinNode : public BlueprintNode
{
public:
	MathMinNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathMinNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Min"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Max Node
class MathMaxNode : public BlueprintNode
{
public:
	MathMaxNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathMaxNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Max"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Clamp Node
class MathClampNode : public BlueprintNode
{
public:
	MathClampNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathClampNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Clamp"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Clamp01 Node
class MathClamp01Node : public BlueprintNode
{
public:
	MathClamp01Node();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathClamp01Node_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Clamp01"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// ============================================================================
// MATH NODES - Interpolation
// ============================================================================

// Lerp Node
class MathLerpNode : public BlueprintNode
{
public:
	MathLerpNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathLerpNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Lerp"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Lerp Unclamped Node
class MathLerpUnclampedNode : public BlueprintNode
{
public:
	MathLerpUnclampedNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathLerpUnclampedNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.LerpUnclamped"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// SmoothStep Node
class MathSmoothStepNode : public BlueprintNode
{
public:
	MathSmoothStepNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathSmoothStepNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.SmoothStep"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// SmootherStep Node
class MathSmootherStepNode : public BlueprintNode
{
public:
	MathSmootherStepNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathSmootherStepNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.SmootherStep"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// ============================================================================
// MATH NODES - Vector Operations
// ============================================================================

// Dot Product Node
class MathDotNode : public BlueprintNode
{
public:
	MathDotNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathDotNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Dot"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Cross Product Node (Vector3 only)
class MathCrossNode : public BlueprintNode
{
public:
	MathCrossNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathCrossNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Cross"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Length Node
class MathLengthNode : public BlueprintNode
{
public:
	MathLengthNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathLengthNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Length"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Length Squared Node
class MathLengthSquaredNode : public BlueprintNode
{
public:
	MathLengthSquaredNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathLengthSquaredNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.LengthSquared"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Normalize Node
class MathNormalizeNode : public BlueprintNode
{
public:
	MathNormalizeNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathNormalizeNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Normalize"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Distance Node
class MathDistanceNode : public BlueprintNode
{
public:
	MathDistanceNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathDistanceNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Distance"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Project Node
class MathProjectNode : public BlueprintNode
{
public:
	MathProjectNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathProjectNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Project"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Reflect Node
class MathReflectNode : public BlueprintNode
{
public:
	MathReflectNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathReflectNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Reflect"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Rotate Angle Axis Node
class MathRotateAngleAxisNode : public BlueprintNode
{
public:
	MathRotateAngleAxisNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathRotateAngleAxisNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.RotateAngleAxis"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// ============================================================================
// MATH NODES - Constants
// ============================================================================

// Pi Constant Node
class MathPiNode : public BlueprintNode
{
public:
	MathPiNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathPiNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Pi"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// TwoPi Constant Node
class MathTwoPiNode : public BlueprintNode
{
public:
	MathTwoPiNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathTwoPiNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.TwoPi"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// HalfPi Constant Node
class MathHalfPiNode : public BlueprintNode
{
public:
	MathHalfPiNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathHalfPiNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.HalfPi"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Infinity Constant Node
class MathInfinityNode : public BlueprintNode
{
public:
	MathInfinityNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathInfinityNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Infinity"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};

// Epsilon Constant Node
class MathEpsilonNode : public BlueprintNode
{
public:
	MathEpsilonNode();
	bool Execute() override;
	ExecutionResult ExecuteFlow() override;
};

struct MathEpsilonNode_Factory : public GraphNodeFactory
{
	std::string GetTypeKey() const override { return "Math.Epsilon"; }
	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery*) const override;
};
