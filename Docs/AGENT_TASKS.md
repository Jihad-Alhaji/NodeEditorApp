# Agent Task Assignments

## Overview
This document defines the tasks for 5 specialized agents working in parallel on the Node Editor App modernization and extension.

---

## Agent 1: UI/Theme Specialist
**Focus**: Modern UI theme system, visual polish, animations

### Tasks
1. **Create Theme System** (`Public/Theme.h`, `Private/Theme.cpp`)
   - Define `ThemeColors` struct with all color constants
   - Implement `Theme` singleton with dark/light mode
   - Add `ApplyToImGui()` method for ImGui style integration
   - Load custom fonts (Inter, JetBrains Mono)

2. **Apply Theme to Existing Widgets**
   - Update `GraphNode::Draw()` with new node design
   - Update `GraphPin::Draw()` with type-based colors
   - Update `GraphView::DrawBackgroundGrid()` with subtle grid
   - Update `GraphView::DrawConnection()` with styled curves
   - Update `UIManager` and all layout widgets

3. **Graph View Enhancements**
   - Add `MiniMap` widget (`Public/MiniMap.h`, `Private/MiniMap.cpp`)
   - Implement viewport indicator and click-to-pan
   - Add zoom/pan indicators
   - Implement grid snapping toggle

4. **Animations & Transitions**
   - Node creation/deletion scale animation
   - Panel slide animations
   - Connection dash animation for flow pins
   - Hover glow effects

5. **High DPI & Accessibility**
   - Test and fix high DPI scaling
   - Color blind safe palette verification
   - Keyboard navigation support

### Deliverables
- `Public/Theme.h`, `Private/Theme.cpp`
- `Public/MiniMap.h`, `Private/MiniMap.cpp`
- Updated: `GraphNode.cpp`, `GraphPin.cpp`, `GraphView.cpp`, `Widget.cpp`
- Font files in `Resources/Fonts/`

---

## Agent 2: Node Library Developer
**Focus**: Expand node library with essential node types

### Status: IN PROGRESS - ExtendedNodes.h created, ExtendedNodes.cpp needs implementation

### Tasks
1. **ExtendedNodes.cpp Implementation** (`Private/ExtendedNodes.cpp`) - **CURRENT PRIORITY**
   - Implement all 50+ node classes declared in `Public/ExtendedNodes.h`
   - Math Binary: Add, Subtract, Multiply, Divide, Modulo, Power, Min, Max
   - Math Unary: Negate, Abs, Sqrt, Sin, Cos, Tan, Asin, Acos, Atan, Log, Log10, Exp, Floor, Ceil, Round, Sign
   - Math Constants: Pi, E
   - Logic: Branch, Compare (Equal, NotEqual, Less, LessEqual, Greater, GreaterEqual, NearlyEqual), And, Or, Xor, Nand, Nor, Xnor, Not
   - Control Flow: Sequence, DoOnce, FlipFlop, Gate, Delay, ForLoop, WhileLoop
   - Variables: GetVariable, SetVariable (with VariableRegistry singleton)
   - Conversion: ToString, ToInt, ToFloat, ToBool
   - String: Concat, Format, Length, Substring, Contains
   - Vector: Vector2, Vector3 constructors, Vector2/3 ops (Add, Subtract, Multiply, Divide, Dot, Cross, Length, Normalize, Distance, Lerp)
   - Debug/Utility: Print, Comment, Reroute
   - Factory Create() methods for all nodes

2. **Registration**
   - Update `RegisterBlueprintGraph()` in `BlueprintGraph.cpp`
   - Register all new node factories
   - Organize in context menu categories

### Deliverables
- `Private/ExtendedNodes.cpp` - **FULL IMPLEMENTATION NEEDED**
- Updated: `Private/BlueprintGraph.cpp` (registration)
- Reference: `Docs/EXTENDED_NODES_HANDOFF.md` for implementation patterns

---

## Agent 3: Editor Features Engineer
**Focus**: Properties panel, search, multi-select, grouping, UX improvements

### Tasks
1. **Properties Panel** (`Public/PropertyPanel.h`, `Private/PropertyPanel.cpp`)
   - Implement `VB_Details` as property inspector
   - Connect to `GraphView::OnFocusedNodeChanged`
   - Show node title, type, icon
   - Display editable properties per node type
   - Show pin values for input pins (editable)
   - Add category sections (Transform, Properties, Pins)
   - Custom property drawers per type

2. **Node Search & Context Menu** (`Public/NodeSearch.h`, `Private/NodeSearch.cpp`)
   - Searchable node palette (Ctrl+P or right-click)
   - Categorized view (Math, Logic, Flow, Variables, etc.)
   - Favorites/recent nodes
   - Keyboard navigation (arrows, enter)
   - Filter by pin compatibility (show only valid nodes)

3. **Multi-Select & Grouping**
   - Box selection (drag on background)
   - Ctrl+Click to add/remove from selection
   - Shift+Click for range select
   - Group selected nodes (Ctrl+G)
   - Comment boxes (free-form annotations)
   - Move/group operations on selection

4. **Graph Navigation**
   - Mini-map integration (from Agent 1)
   - Zoom to fit (F), Zoom to selection (Shift+F)
   - Bookmarks (Ctrl+1-9 to save, 1-9 to jump)
   - Find node by name (Ctrl+F)
   - Go to definition (F12 on custom nodes)

5. **Toolbar & Menus** (`Public/Toolbar.h`, `Private/Toolbar.cpp`)
   - Top toolbar widget
   - File: New, Open, Save, Save As (with file dialogs)
   - Edit: Undo/Redo (Ctrl+Z/Y), Cut/Copy/Paste/Duplicate/Delete
   - View: Grid toggle, Mini-map toggle, Snap toggle
   - Execute: Play, Stop, Step, Breakpoint toggle
   - Search: Global node search
   - Settings: Theme, Preferences

6. **Undo/Redo System**
   - Command pattern for graph operations
   - Node add/remove/move
   - Connection add/remove
   - Property changes
   - Property panel integration

### Deliverables
- `Public/PropertyPanel.h`, `Private/PropertyPanel.cpp`
- `Public/NodeSearch.h`, `Private/NodeSearch.cpp`
- `Public/Toolbar.h`, `Private/Toolbar.cpp`
- `Public/UndoRedo.h`, `Private/UndoRedo.cpp`
- `Public/GroupNode.h`, `Private/GroupNode.cpp`
- Updated: `NGEditor.cpp`, `GraphView.cpp`, `GraphNode.cpp`

---

## Agent 4: Runtime & Debugging Engineer
**Focus**: Debugging system, execution visualization, runtime improvements

### Tasks
1. **Breakpoint System** (`Public/Debugger.h`, `Private/Debugger.cpp`)
   - Breakpoint toggle on nodes (F9 or click gutter)
   - Breakpoint conditions (expression evaluation)
   - Breakpoint hit count
   - Breakpoint management window

2. **Step Execution**
   - Step Into (F11) - enter subgraphs/functions
   - Step Over (F10) - execute current node, pause at next
   - Step Out (Shift+F11) - exit current subgraph
   - Continue (F5) - run to next breakpoint
   - Pause (Break) - pause execution

3. **Watch Window & Data Inspection**
   - Watch expressions (pin values, variables)
   - Data tips on hover (show pin values during debug)
   - Pin value visualization (color-coded by type)
   - Call stack for subgraph execution

4. **Execution Visualization**
   - Highlight executing node (pulsing border)
   - Show flow path (animated connection highlight)
   - Execution trace log (timestamped node executions)
   - Performance profiling (time per node)

5. **Debug UI Integration**
   - Debug toolbar (Play, Pause, Step, Stop, Restart)
   - Breakpoints panel
   - Watch panel
   - Call stack panel
   - Output/Log panel

6. **Runtime Improvements**
   - Subgraph/Function support
   - Async node execution (for long-running operations)
   - Execution cancellation
   - Error recovery (continue from error)

### Deliverables
- `Public/Debugger.h`, `Private/Debugger.cpp`
- `Public/WatchWindow.h`, `Private/WatchWindow.cpp`
- `Public/ExecutionVisualizer.h`, `Private/ExecutionVisualizer.cpp`
- Updated: `BlueprintGraph.cpp`, `BlueprintNode.cpp`, `NGEditor.cpp`

---

## Agent 5: Infrastructure & Testing Engineer
**Focus**: Build system, testing, documentation, plugin system

### Tasks
1. **Testing Infrastructure**
   - Set up GoogleTest in solution
   - Create `Tests/` project
   - Unit tests for:
	 - Graph serialization round-trip
	 - Node execution logic
	 - Pin connection validation
	 - Registry operations
	 - Math node accuracy
   - Integration tests for graph execution

2. **Build System Improvements**
   - Add CMake support (cross-platform)
   - Configure CI/CD (GitHub Actions)
   - Static analysis (clang-tidy, cppcheck)
   - Code formatting (clang-format)
   - Dependency management (vcpkg/Conan)

3. **Plugin System Implementation**
   - Dynamic library loading (`PluginManager.h/.cpp`)
   - Plugin manifest parsing (JSON)
   - Plugin API versioning
   - Example plugins (Math, Text, Network)
   - Plugin development documentation

4. **Documentation Generation**
   - Doxygen configuration
   - API reference generation
   - Build documentation site
   - Tutorial markdown files

5. **Performance Optimization**
   - Profile large graphs (1000+ nodes)
   - Spatial partitioning for hit testing
   - Virtualized node rendering
   - Connection culling
   - Memory pooling for connections

6. **Code Quality**
   - Fix compiler warnings
   - Add static assertions
   - Improve error messages
   - Add assertions in debug builds
   - Code review checklist

### Deliverables
- `Tests/` project with test files
- `CMakeLists.txt` for cross-platform build
- `.github/workflows/ci.yml`
- `Public/PluginManager.h`, `Private/PluginManager.cpp`
- `Public/Profiler.h`, `Private/Profiler.cpp`
- Doxygen config and generated docs
- Example plugins in `Resources/Plugins/`
- Updated `.clang-format`, `.clang-tidy`

---

## Coordination Protocol

### Communication
- Agents work in parallel on separate file sets
- Shared interfaces defined in `Public/` headers
- Weekly sync via this document updates
- Conflict resolution: Agent 1 owns UI styles, Agent 3 owns panel layout

### Integration Points
| Component | Owner | Consumers |
|-----------|-------|-----------|
| Theme | Agent 1 | All |
| MiniMap | Agent 1 | Agent 3 |
| PropertyPanel | Agent 3 | Agent 4 |
| NodeSearch | Agent 3 | All |
| Debugger | Agent 4 | Agent 3 |
| PluginManager | Agent 5 | All |
| UndoRedo | Agent 3 | All |

### Build Validation
Each agent must ensure:
- Code compiles in Debug x64
- No new compiler warnings
- Existing tests pass
- New tests added for new functionality

### Definition of Done
- [ ] Feature implemented and tested
- [ ] Code reviewed (self-review)
- [ ] Documentation updated
- [ ] No regressions in existing functionality
- [ ] Performance within budget (<16ms frame)

---

## Timeline

| Week | Agent 1 | Agent 2 | Agent 3 | Agent 4 | Agent 5 |
|------|---------|---------|---------|---------|---------|
| 1 | Theme, Fonts | Math Nodes | Property Panel | Breakpoints | Test Setup |
| 2 | Node Styling | Logic Nodes | Node Search | Step Execution | CI/CD |
| 3 | MiniMap | Control Flow | Multi-Select | Watch Window | Plugin System |
| 4 | Animations | Variables | Grouping | Visualization | Perf Optimization |
| 5 | Polish | Conversions | Toolbar | Debug UI | Documentation |

---

## Risk Mitigation

| Risk | Owner | Mitigation |
|------|-------|------------|
| Theme conflicts | Agent 1 | Define CSS-like variable system |
| Node registration conflicts | Agent 2 | Use unique type keys, namespace |
| Panel layout conflicts | Agent 3 | Agent 1 owns chrome, Agent 3 owns content |
| Debugger integration | Agent 4 | Define clear debugger interface |
| Build breaks | Agent 5 | CI on every push, feature branches |

---

## Success Criteria

- [ ] Modern dark/light theme applied throughout
- [ ] 30+ node types available
- [ ] Properties panel fully functional
- [ ] Breakpoint debugging working
- [ ] Unit tests >80% coverage
- [ ] Plugin system loads example plugins
- [ ] 60 FPS with 500 nodes
- [ ] Documentation complete for public API