# Node Editor App - Development Plan

## Current State Assessment

### ✅ Completed Features
- Core widget system with layout, events, drag-drop
- Graph view with zoom/pan, node dragging, connections
- Blueprint visual scripting with flow execution
- Node types: Start, Print Message, int, float, bool, string, debug_print, default
- Pin types: flow, int, float, bool, string, default
- JSON serialization (schema v1) with save/load
- Lua scripting integration
- Registry system for extensibility
- Basic ImGui-based UI
- **Modern Theme System** (Dark/Light modes, custom fonts, animations) - **COMPLETE**
- **MiniMap Widget** (viewport indicator, click-to-pan, node/connection rendering) - **COMPLETE**

### 🔧 Technical Debt / Issues
1. **Node Types**: Limited set (no math, logic, control flow, variables) - **IN PROGRESS**
2. **Execution**: No debugging, breakpoints, step-through
3. **Data Flow**: No data pin connections implemented in execution
4. **Persistence**: No file dialogs, only hardcoded paths
5. **Testing**: No unit tests or integration tests
6. **Documentation**: Limited API documentation
7. **Error Handling**: Minimal validation feedback in UI

---

## Phase 1: Foundation & Modernization (Weeks 1-2) - **MOSTLY COMPLETE**

### 1.1 Modern UI Theme System - **COMPLETE**
- [x] Create `Theme.h/.cpp` with color palette, spacing, typography
- [x] Implement dark/light theme switching
- [x] Style all widgets (nodes, pins, connections, panels)
- [x] Add rounded corners, shadows, animations
- [x] Custom node header styles per category

### 1.2 Improved Widget System - **PARTIAL**
- [ ] Add layout constraints (anchors, margins, padding)
- [ ] Implement widget animation system
- [ ] Add tooltip support
- [ ] Keyboard navigation (Tab, arrows, Enter)
- [ ] Context menu improvements (icons, shortcuts)

### 1.3 Graph View Enhancements - **PARTIAL**
- [x] Mini-map/overview panel
- [ ] Grid snapping toggle
- [ ] Multi-select nodes (box select, Ctrl+click)
- [ ] Group nodes (comment boxes)
- [ ] Search/filter nodes in context menu
- [ ] Zoom to fit / zoom to selection

---

## Phase 2: Core Node Library Expansion (Weeks 2-4) - **IN PROGRESS**

### 2.1 Extended Nodes Implementation - **CURRENT PRIORITY**
- [ ] **Implement ExtendedNodes.cpp** with all 50+ node types from ExtendedNodes.h
- [ ] Math Binary: Add, Subtract, Multiply, Divide, Modulo, Power, Min, Max
- [ ] Math Unary: Negate, Abs, Sqrt, Sin, Cos, Tan, Asin, Acos, Atan, Log, Log10, Exp, Floor, Ceil, Round, Sign
- [ ] Math Constants: Pi, E
- [ ] Logic: Branch, Compare (Equal, NotEqual, Less, LessEqual, Greater, GreaterEqual, NearlyEqual), And, Or, Xor, Nand, Nor, Xnor, Not
- [ ] Control Flow: Sequence, DoOnce, FlipFlop, Gate, Delay, ForLoop, WhileLoop
- [ ] Variables: GetVariable, SetVariable (with VariableRegistry singleton)
- [ ] Conversion: ToString, ToInt, ToFloat, ToBool
- [ ] String: Concat, Format, Length, Substring, Contains
- [ ] Vector: Vector2, Vector3 constructors, Vector2/3 ops (Add, Subtract, Multiply, Divide, Dot, Cross, Length, Normalize, Distance, Lerp)
- [ ] Debug/Utility: Print, Comment, Reroute
- [ ] Factory Create() methods for all nodes
- [ ] Register all factories in BlueprintGraph.cpp::RegisterBlueprintGraph()

### 2.2 Math Nodes (from ExtendedNodes.h)
- [ ] Add, Subtract, Multiply, Divide (float/int)
- [ ] Modulo, Power, Square Root
- [ ] Min, Max, Clamp, Lerp
- [ ] Trigonometric (sin, cos, tan, asin, acos, atan2)
- [ ] Vector2/3/4 operations

### 2.3 Logic Nodes (from ExtendedNodes.h)
- [ ] Comparison (==, !=, <, >, <=, >=)
- [ ] Boolean (AND, OR, NOT, XOR)
- [ ] Branch (if/else with flow outputs)
- [ ] Switch (enum/int/string)
- [ ] Gate (flow control)

### 2.4 Control Flow Nodes (from ExtendedNodes.h)
- [ ] Sequence (execute in order)
- [ ] Loop (for, while, foreach)
- [ ] Delay / Timer
- [ ] Event nodes (OnStart, OnUpdate, Custom Events)
- [ ] Function/Subgraph calls

### 2.5 Variable Nodes (from ExtendedNodes.h)
- [ ] Get/Set Variable (local, global)
- [ ] Variable types: int, float, bool, string, vector
- [ ] Array/List operations
- [ ] Object/Struct support (future)

### 2.6 Data Conversion Nodes (from ExtendedNodes.h)
- [ ] ToString, ToInt, ToFloat, ToBool
- [ ] Format String
- [ ] Parse String

---

## Phase 3: Advanced Editor Features (Weeks 4-6)

### 3.1 Debugging System
- [ ] Breakpoints on nodes
- [ ] Step execution (step into, over, out)
- [ ] Watch window (pin values at runtime)
- [ ] Execution trace/history
- [ ] Visual execution highlighting

### 3.2 Properties Panel (VB_Details)
- [ ] Node property inspector
- [ ] Pin value editors
- [ ] Category-based organization
- [ ] Custom property drawers per type
- [ ] Undo/Redo support

### 3.3 Graph Management
- [ ] Multiple graph tabs
- [ ] Subgraphs / Functions
- [ ] Graph templates
- [ ] Import/Export (file dialogs)
- [ ] Version control integration hints

### 3.4 Search & Navigation
- [ ] Global node search (Ctrl+P)
- [ ] Go to definition
- [ ] Find references
- [ ] Bookmarks

---

## Phase 4: Runtime & Integration (Weeks 6-8)

### 4.1 Runtime Compiler
- [ ] Bytecode compilation
- [ ] Standalone runtime library
- [ ] C API for embedding
- [ ] Performance profiling

### 4.2 Plugin System
- [ ] Dynamic library loading
- [ ] Plugin manifest format
- [ ] API for custom nodes/pins/graphs
- [ ] Example plugins

### 4.3 Lua Integration Enhancement
- [ ] Lua node creation API
- [ ] Scriptable node behavior
- [ ] Editor scripting (automation)
- [ ] REPL console

---

## Phase 5: Polish & Production Ready (Weeks 8-10)

### 5.1 Testing Infrastructure
- [ ] Unit test framework (GoogleTest)
- [ ] Graph execution tests
- [ ] Serialization round-trip tests
- [ ] UI automation tests

### 5.2 Documentation
- [ ] API reference (Doxygen)
- [ ] User guide
- [ ] Plugin development guide
- [ ] Tutorial videos

### 5.3 Performance
- [ ] Large graph optimization (1000+ nodes)
- [ ] Lazy loading
- [ ] Memory profiling
- [ ] Frame time optimization

### 5.4 Packaging
- [ ] Installer creation
- [ ] Auto-update mechanism
- [ ] Crash reporting
- [ ] Telemetry (opt-in)

---

## Immediate Next Steps (This Week)

### Priority 1: Extended Nodes Implementation - **CRITICAL PATH**
1. **Implement ExtendedNodes.cpp** - All 50+ node types from ExtendedNodes.h
2. Start with Math Binary Ops (Add, Subtract, Multiply, Divide)
3. Implement factory Create() methods with proper pin setup
4. Register in BlueprintGraph.cpp
5. Build and test each batch of 5-10 nodes

### Priority 2: Graph View UX (Agent 3)
1. Box selection (multi-select)
2. Group/comment nodes
3. Search in context menu
4. Zoom to fit / zoom to selection

### Priority 3: Properties Panel (Agent 3)
1. Implement VB_Details with property inspector
2. Connect to focused node changes
3. Add pin value editors

### Priority 4: Debugging System (Agent 4)
1. Breakpoint system
2. Step execution
3. Watch window

---

## Technical Specifications

### Theme System Design
```cpp
struct ThemeColors {
	// Node colors
	ImVec4 NodeBackground;
	ImVec4 NodeHeader;
	ImVec4 NodeHeaderHovered;
	ImVec4 NodeHeaderActive;
	ImVec4 NodeBorder;
	ImVec4 NodeSelectedBorder;

	// Pin colors by type
	ImVec4 PinFlow;
	ImVec4 PinInt;
	ImVec4 PinFloat;
	ImVec4 PinBool;
	ImVec4 PinString;
	ImVec4 PinDefault;

	// Connection
	ImVec4 ConnectionActive;
	ImVec4 ConnectionHovered;
	ImVec4 ConnectionDragging;

	// Background
	ImVec4 GridLine;
	ImVec4 GridLineMajor;
	ImVec4 CanvasBackground;

	// Text
	ImVec4 TextPrimary;
	ImVec4 TextSecondary;
	ImVec4 TextDisabled;
};

class Theme {
public:
	static Theme& Get();
	void SetDark();
	void SetLight();
	void ApplyToImGui();
	const ThemeColors& Colors() const;
};
```

### Node Factory Registration Pattern
```cpp
// In RegisterBlueprintGraph() or plugin entry point
reg->RegisterNode("Blueprint", "Branch", std::make_shared<BranchNode_Factory>());
reg->RegisterNode("Blueprint", "Add", std::make_shared<MathNode_Factory>("Add", ...));
```

### Property System Design
```cpp
class PropertyDrawer {
public:
	virtual void Draw(const std::string& label, void* value) = 0;
	virtual bool DrawPinContent(GraphPin* pin) = 0;
};

// Register per-type drawers
PropertyRegistry::Register<int>(std::make_unique<IntPropertyDrawer>());
PropertyRegistry::Register<float>(std::make_unique<FloatPropertyDrawer>());
```

---

## Agent Assignment Plan

### Agent 1: UI/Theme Specialist - **COMPLETE**
- ✅ Modern theme system (Dark/Light modes)
- ✅ Widget styling
- ✅ Graph view visual improvements
- ✅ MiniMap widget
- ✅ Animations and transitions

### Agent 2: Node Library Developer - **IN PROGRESS**
- 🔄 **ExtendedNodes.cpp implementation** (50+ node types)
- Math nodes implementation
- Logic nodes (branch, comparison, boolean)
- Control flow nodes
- Variable nodes
- Registration in BlueprintGraph.cpp

### Agent 3: Editor Features Engineer - **PENDING**
- Properties panel (VB_Details)
- Multi-select, grouping
- Search/filter system
- Toolbar & menus
- Undo/Redo system

### Agent 4: Runtime & Debugging Engineer - **PENDING**
- Breakpoint system
- Step-through debugger
- Watch window
- Execution visualization

### Agent 5: Infrastructure & Testing Engineer - **PENDING**
- Unit test setup
- Serialization tests
- Build system improvements (CMake, CI/CD)
- Documentation generation
- Plugin system

---

## Success Metrics

| Metric | Target |
|--------|--------|
| Node types available | 30+ |
| Graph execution time (100 nodes) | < 1ms |
| UI frame time | < 16ms (60 FPS) |
| Test coverage | > 80% |
| Documentation coverage | 100% public API |
| Theme customization | Full dark/light + custom |

---

## Risk Mitigation

| Risk | Mitigation |
|------|------------|
| ARC-SDK API changes | Abstract behind interfaces, version pinning |
| ImGui version conflicts | Vendor ImGui, test upgrades in branch |
| Performance on large graphs | Implement spatial partitioning, virtualization |
| Plugin ABI compatibility | C-style plugin API, versioned interfaces |
| Lua integration complexity | Sandbox Lua, limit API surface |

---

## File Structure After Implementation

```
NodeEditorApp/
├── Public/
│   ├── Theme.h
│   ├── PropertySystem.h
│   ├── Debugger.h
│   ├── MiniMap.h
│   ├── GroupNode.h
│   └── ... (existing)
├── Private/
│   ├── Theme.cpp
│   ├── PropertySystem.cpp
│   ├── Debugger.cpp
│   ├── MiniMap.cpp
│   ├── GroupNode.cpp
│   ├── Nodes/
│   │   ├── MathNodes.h/.cpp
│   │   ├── LogicNodes.h/.cpp
│   │   ├── ControlFlowNodes.h/.cpp
│   │   └── VariableNodes.h/.cpp
│   └── ... (existing)
├── Resources/
│   ├── Themes/
│   │   ├── Dark.theme.json
│   │   └── Light.theme.json
│   └── ...
├── Tests/
│   ├── GraphExecutionTests.cpp
│   ├── SerializationTests.cpp
│   └── NodeTests.cpp
└── Docs/
	├── ARCHITECTURE.md
	├── DEVELOPMENT_PLAN.md
	├── API_REFERENCE.md
	└── PLUGIN_GUIDE.md
```