# Next Agent Prompt: Extended Nodes Implementation

## Copy this prompt to start the next agent:

---

**Task**: Implement all 50+ node types declared in `ExtendedNodes.h` into `ExtendedNodes.cpp`

**Context**: 
- Node Editor App using ARC-SDK with ImGui
- Visual scripting system (BlueprintGraph) with flow execution
- Theme system and MiniMap already implemented
- ExtendedNodes.h created with full declarations
- ExtendedNodes.cpp exists but is EMPTY - needs full implementation

**Files to work with**:
- `Private/ExtendedNodes.cpp` - MAIN TARGET (empty, needs ~4000 lines)
- `Public/ExtendedNodes.h` - Reference (complete declarations)
- `Private/BlueprintNodes.cpp` - Reference implementation (Start, PrintMessage nodes)
- `Public/BlueprintPins.h` - Pin types available
- `Private/BlueprintGraph.cpp` - Registration point (RegisterBlueprintGraph)

**Node Categories to Implement** (in priority order):
1. **Math Binary**: Add, Subtract, Multiply, Divide, Modulo, Power, Min, Max
2. **Math Unary**: Negate, Abs, Sqrt, Sin, Cos, Tan, Asin, Acos, Atan, Log, Log10, Exp, Floor, Ceil, Round, Sign
3. **Logic**: Branch, Compare (Equal, NotEqual, Less, LessEqual, Greater, GreaterEqual, NearlyEqual), And, Or, Xor, Nand, Nor, Xnor, Not
4. **Control Flow**: Sequence, DoOnce, FlipFlop, Gate, Delay, ForLoop, WhileLoop
5. **Variables**: GetVariable, SetVariable (with VariableRegistry singleton)
6. **Conversion**: ToString, ToInt, ToFloat, ToBool
7. **String**: Concat, Format, Length, Substring, Contains
8. **Vector**: Vector2, Vector3 constructors, Vector2/3 ops (Add, Subtract, Multiply, Divide, Dot, Cross, Length, Normalize, Distance, Lerp)
9. **Debug/Utility**: Print, Comment, Reroute
10. **Constants**: Pi, E, etc.

**Each node needs**:
- Constructor with pin setup
- Execute() for data nodes / ExecuteFlow() for flow nodes
- SaveProperties() / LoadProperties() for serialization
- DrawContents() for inline UI
- Factory Create() method with proper pin registration

**Pin Types** (from BlueprintPins.h):
- BlueprintFlowPin (flow execution)
- BlueprintPin_Integer, BlueprintPin_Float, BlueprintPin_Boolean, BlueprintPin_String
- BlueprintPin_Vector2, BlueprintPin_Vector3, BlueprintPin_Vector4
- BlueprintPin_Rotator, BlueprintPin_Transform

**Registration**: After implementation, register all factories in `BlueprintGraph.cpp::RegisterBlueprintGraph()`

**Deliverable**: Working ExtendedNodes.cpp that compiles and all nodes appear in context menu

**Reference**: See `Docs/EXTENDED_NODES_HANDOFF.md` for detailed patterns and examples

---

## Agent Launch Command

```bash
# Use the code-testing-vs:code-testing-implementer agent with this prompt
```

## Success Criteria
- [ ] All 50+ node classes implemented in ExtendedNodes.cpp
- [ ] All factory Create() methods implemented
- [ ] Project builds without errors
- [ ] All nodes appear in "Add Nodes" context menu
- [ ] Basic execution works for each node type
- [ ] Serialization (Save/Load) works for nodes with properties

## Estimated Time
- 2-3 sessions (implement in batches of 5-10 nodes, test each batch)