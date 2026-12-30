# Node Editor App - Architecture Documentation

## Overview

The Node Editor App is a visual scripting editor built on top of the **ARC-SDK** (Application Runtime Core SDK), a modular C++ framework providing:
- Event-driven architecture
- Lua integration (LuaJIT)
- Plugin system
- Serialization and resource management
- ImGui-based GUI tools

## High-Level Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                        MyApp (ArcApp)                           │
├─────────────────────────────────────────────────────────────────┤
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────────┐  │
│  │  UIManager   │  │ NodeEditor   │  │   Lua Scripting      │  │
│  │  (Widget     │  │  Registry    │  │   (main.lua)         │  │
│  │   System)    │  │              │  │                      │  │
│  └──────┬───────┘  └──────┬───────┘  └──────────────────────┘  │
│         │                 │                                      │
│         ▼                 ▼                                      │
│  ┌──────────────────────────────────────────────────────────┐   │
│  │                    NGEditor (Widget)                      │   │
│  │  ┌─────────────────┐  ┌─────────────────────────────┐    │   │
│  │  │   GraphView     │  │      VB_Details             │    │   │
│  │  │  (Blueprint)    │  │   (Properties Panel)        │    │   │
│  │  └─────────────────┘  └─────────────────────────────┘    │   │
│  └──────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────┘
```

## Core Modules

### 1. ARC-SDK Framework (External Dependency)
Located in `Deps/Include/` and `Deps/Src/`:
- **ArcCore**: Core utilities, serialization, resource management, event system
- **ArcApp**: Application base class, window management, ImGui integration
- **ArcInput**: Input handling
- **ArcRx**: Reactive extensions, image management
- **ArcLog**: Asynchronous logging system

### 2. Widget System (`Public/Widget.h`, `Private/Widget.cpp`)
Base class for all UI elements:
- Hierarchical layout system (Parent/Children)
- Event routing (bubbling up the hierarchy)
- Drag & drop support
- Focus/hover management
- Tick/Draw lifecycle

### 3. UI Layout Widgets
- **UI_HorizontalBox** / **UI_VerticalBox**: Flexible layout containers
- **UIManager**: Root widget manager, handles input dispatch, layout updates

### 4. Node Editor Core (`Public/GraphView.h`, `Public/GraphNode.h`, `Public/GraphPin.h`)
- **GraphView**: Canvas for nodes, handles zoom/pan, connections, serialization
- **GraphNode**: Base node class with input/output pins
- **GraphPin**: Connection endpoints with type/role system
- **GraphConnection**: Links between pins

### 5. Blueprint System (`Public/Blueprint*.h`, `Private/Blueprint*.cpp`)
Visual scripting implementation:
- **BlueprintGraph**: Flow execution engine with validation
- **BlueprintNode**: Executable nodes with flow/data pins
- **BlueprintPins**: Typed pins (flow, int, float, bool, string)
- **Execution Engine**: Validates graph structure, executes flow paths

### 6. Registry System (`Public/NodeEditorRegistery.h`)
Singleton factory registry for:
- Graph types (Blueprint)
- Node types (Start, Print Message, int, float, bool, string, debug_print, default)
- Pin types (flow, int, float, bool, string, default)

### 7. Serialization (`GraphView::SaveDocument` / `LoadDocument`)
JSON schema v1 for graph persistence:
- Nodes with positions, types, properties, pin data
- Connections with stable pin keys
- Graph type identification

## Data Flow

```
User Input → UIManager → Widget Event System → GraphView/GraphNode/GraphPin
															  ↓
											  BlueprintGraph::Execute()
															  ↓
											  Node Execution → Logging/Output
```

## Build System
- Visual Studio 2022 (v145 toolset)
- C++20 standard
- x64 Debug/Release configurations
- Dependencies: GLFW, LuaJIT, nlohmann/json, ImGui

## Extension Points
1. **New Graph Types**: Implement `GraphViewFactory`
2. **New Node Types**: Implement `GraphNodeFactory` + register in `RegisterBlueprintGraph()`
3. **New Pin Types**: Implement `GraphPinFactory` + register in `RegisterBlueprintGraph()`
4. **Lua Scripts**: Add scripts in `Resources/Scripts/`
5. **Plugins**: Dynamic library loading (planned)