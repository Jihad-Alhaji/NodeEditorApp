# Node Editor App - Plugin Development Guide

## Overview

The Node Editor App supports a plugin system for extending functionality without modifying core code. Plugins are dynamic libraries that register graph types, node types, pin types, and custom UI.

## Plugin Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    Node Editor App                          │
├─────────────────────────────────────────────────────────────┤
│  Plugin Manager                                             │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐  │
│  │  Plugin A   │  │  Plugin B   │  │    Plugin C         │  │
│  │  (Math)     │  │  (AI/ML)    │  │   (Custom)          │  │
│  └──────┬──────┘  └──────┬──────┘  └──────────┬──────────┘  │
│         │                │                     │             │
│         ▼                ▼                     ▼             │
│  ┌─────────────────────────────────────────────────────┐    │
│  │              NodeEditorRegistery                    │    │
│  │  Graphs  │  Nodes (per graph)  │  Pins (global)    │    │
│  └─────────────────────────────────────────────────────┘    │
└─────────────────────────────────────────────────────────────┘
```

## Creating a Plugin

### 1. Project Setup

Create a new dynamic library project (DLL on Windows, .so on Linux):

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(MyPlugin)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Link against ARC-SDK and NodeEditorApp headers
target_include_directories(MyPlugin PRIVATE
	${ARC_SDK_INCLUDE_DIR}
	${NODE_EDITOR_APP_PUBLIC_DIR}
)

add_library(MyPlugin SHARED
	src/MyPlugin.cpp
	src/MyNodes.cpp
	src/MyPins.cpp
)

target_link_libraries(MyPlugin PRIVATE
	ArcCore
	ArcApp
	# ... other ARC deps
)
```

### 2. Plugin Entry Point

Every plugin must export `PluginLoad` and `PluginUnload` functions:

```cpp
// MyPlugin.cpp
#include "NodeEditorRegistery.h"
#include "GraphView.h"
#include "GraphNode.h"
#include "GraphPin.h"

extern "C" {

// Called when plugin is loaded
__declspec(dllexport) void PluginLoad(NodeEditorRegistery* registry) {
	// Register custom graph type
	registry->RegisterGraph("MyGraph", std::make_shared<MyGraphFactory>());

	// Register custom pins
	registry->RegisterPin("my_custom_type", std::make_shared<MyCustomPinFactory>());

	// Register nodes for Blueprint graph
	registry->RegisterNode("Blueprint", "MyCustomNode", std::make_shared<MyCustomNodeFactory>());

	// Register nodes for custom graph
	registry->RegisterNode("MyGraph", "MyNode", std::make_shared<MyNodeFactory>());
}

// Called when plugin is unloaded
__declspec(dllexport) void PluginUnload(NodeEditorRegistery* registry) {
	registry->UnregisterGraph("MyGraph");
	registry->UnregisterPin("my_custom_type");
	registry->UnregisterNode("Blueprint", "MyCustomNode");
	registry->UnregisterNode("MyGraph", "MyNode");
}

} // extern "C"
```

### 3. Custom Pin Type

```cpp
// MyPins.h
#pragma once
#include "GraphPin.h"

class MyCustomPin : public NodeEditor::GraphPin {
public:
	MyCustomPin() {
		Role = EPinRole::Data;
		PinColor = IM_COL32(255, 128, 0, 255); // Orange
		bDrawContent = true;
	}

	void DrawPinContent() override {
		ImGui::PushItemWidth(80.f);
		ImGui::SameLine();
		// Custom widget for your data type
		ImGui::InputText("##custom", &mValue);
	}

	nlohmann::json SaveProperties() const override {
		return { {"value", mValue} };
	}

	bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) override {
		if (value.contains("value") && value["value"].is_string()) {
			mValue = value["value"].get<std::string>();
			return true;
		}
		diagnostic = "Invalid custom pin data";
		return false;
	}

	bool AllowConnectionWith(std::shared_ptr<GraphPin> other) const override {
		// Only connect to same type
		return other && dynamic_cast<MyCustomPin*>(other.get()) != nullptr;
	}

private:
	std::string mValue;
};

class MyCustomPinFactory : public GraphPinFactory {
public:
	std::shared_ptr<NodeEditor::GraphPin> Create(NodeEditorRegistery*) const override {
		return std::make_shared<MyCustomPin>();
	}
};
```

### 4. Custom Node Type

```cpp
// MyNodes.h
#pragma once
#include "BlueprintNode.h"
#include "NodeGraphFactories.h"

class MyCustomNode : public BlueprintNode {
public:
	MyCustomNode() : BlueprintNode() {
		Title = "My Custom Node";
		NodeSize = { 200, 120 };
	}

	bool Execute() override {
		// Get input values
		auto inputPin = GetInputPin("input");
		auto outputPin = GetOutputPin("output");

		if (inputPin && outputPin) {
			// Process data
			// outputPin->SetValue(Process(inputPin->GetValue()));
		}
		return true;
	}

	ExecutionResult ExecuteFlow() override {
		if (!Execute()) return ExecutionResult::Failure("Execution failed");

		// Continue to next flow output
		for (auto& pin : Outputs) {
			if (pin->Role == EPinRole::Flow) {
				return ExecutionResult::Continue(pin->PinKey);
			}
		}
		return ExecutionResult::Complete();
	}

private:
	std::shared_ptr<GraphPin> GetInputPin(const std::string& key) {
		for (auto& pin : Inputs) if (pin->PinKey == key) return pin;
		return nullptr;
	}

	std::shared_ptr<GraphPin> GetOutputPin(const std::string& key) {
		for (auto& pin : Outputs) if (pin->PinKey == key) return pin;
		return nullptr;
	}
};

struct MyCustomNodeFactory : public GraphNodeFactory {
	std::string TypeKey = "MyCustomNode";
	std::string Title = "My Custom Node";

	std::string GetTypeKey() const override { return TypeKey; }

	std::shared_ptr<NodeEditor::GraphNode> Create(NodeEditorRegistery* registry) const override {
		auto node = std::make_shared<MyCustomNode>();
		node->TypeKey = TypeKey;

		// Add flow pins
		auto flowIn = registry->SpawnPin("flow");
		flowIn->SetName("in");
		flowIn->PinKey = "exec.in";
		flowIn->Type = EPinType::Input;
		node->AddPin(std::move(flowIn));

		auto flowOut = registry->SpawnPin("flow");
		flowOut->SetName("out");
		flowOut->PinKey = "exec.out";
		flowOut->Type = EPinType::Output;
		node->AddPin(std::move(flowOut));

		// Add data pins
		auto dataIn = registry->SpawnPin("my_custom_type");
		dataIn->SetName("input");
		dataIn->PinKey = "input";
		dataIn->Type = EPinType::Input;
		node->AddPin(std::move(dataIn));

		auto dataOut = registry->SpawnPin("my_custom_type");
		dataOut->SetName("output");
		dataOut->PinKey = "output";
		dataOut->Type = EPinType::Output;
		node->AddPin(std::move(dataOut));

		return node;
	}
};
```

### 5. Custom Graph Type

```cpp
// MyGraph.h
#pragma once
#include "GraphView.h"
#include "NodeGraphFactories.h"

class MyCustomGraph : public NodeEditor::GraphView {
public:
	MyCustomGraph() {
		Name = "MyCustomGraph";
		// Custom initialization
	}

	void DrawContextMenu() override {
		GraphView::DrawContextMenu();
		ImGui::Separator();
		ImGui::Text("My Custom Graph Actions");
		if (ImGui::Selectable("Custom Action")) {
			// Handle custom action
		}
	}

	// Override execution if needed
	// ExecutionResult Execute() { ... }
};

struct MyGraphFactory : public GraphViewFactory {
	std::string GetTypeKey() const override { return "MyGraph"; }
	std::shared_ptr<NodeEditor::GraphView> Create(NodeEditorRegistery* registry) const override {
		return std::make_shared<MyCustomGraph>();
	}
};
```

## Plugin Manifest (Optional)

Create a `plugin.json` for metadata:

```json
{
  "name": "MyPlugin",
  "version": "1.0.0",
  "description": "Adds custom nodes for data processing",
  "author": "Your Name",
  "api_version": "1.0",
  "dependencies": [],
  "entry_point": "PluginLoad",
  "exit_point": "PluginUnload",
  "provides": {
	"graphs": ["MyGraph"],
	"nodes": {
	  "Blueprint": ["MyCustomNode"],
	  "MyGraph": ["MyNode"]
	},
	"pins": ["my_custom_type"]
  }
}
```

## Loading Plugins

### Automatic Loading
Place plugin DLLs in `Resources/Plugins/` - they load on startup.

### Manual Loading (Runtime)
```cpp
// In your app or via Lua
void LoadPlugin(const std::string& path) {
	auto handle = LoadLibrary(path.c_str()); // Windows
	// void* handle = dlopen(path.c_str(), RTLD_NOW); // Linux

	if (handle) {
		auto loadFunc = (void(*)(NodeEditorRegistery*))GetProcAddress(handle, "PluginLoad");
		if (loadFunc) {
			loadFunc(NodeEditorRegistery::Get());
		}
		// Store handle for later unload
	}
}
```

### Lua Scripting Plugin Nodes
```lua
-- In a Lua script loaded by the app
local registry = NodeEditorRegistery.Get()

-- Create a node factory from Lua
local MyLuaNodeFactory = {}
MyLuaNodeFactory.TypeKey = "LuaNode"
MyLuaNodeFactory.Title = "Lua Script Node"

function MyLuaNodeFactory:Create(registry)
	local node = BlueprintNode:new()
	node.TypeKey = self.TypeKey
	node.Title = self.Title

	-- Add pins via registry
	local flowIn = registry:SpawnPin("flow")
	flowIn:SetName("in")
	flowIn.PinKey = "exec.in"
	flowIn.Type = EPinType.Input
	node:AddPin(flowIn)

	-- ... more pins

	-- Lua execution function
	node.Function = function(inputs, outputs)
		-- Your Lua logic here
		print("Lua node executed!")
		return true
	end

	return node
end

registry:RegisterNode("Blueprint", "LuaNode", MyLuaNodeFactory)
```

## Best Practices

### 1. Version Compatibility
```cpp
// Check API version at load time
extern "C" __declspec(dllexport) int GetPluginAPIVersion() {
	return 1; // Increment on breaking changes
}
```

### 2. Error Handling
```cpp
extern "C" __declspec(dllexport) bool PluginLoad(NodeEditorRegistery* registry) {
	try {
		// Registration code
		return true;
	} catch (const std::exception& e) {
		ArcError("Plugin load failed: " + std::string(e.what()));
		return false;
	}
}
```

### 3. Resource Management
```cpp
// Clean up in PluginUnload
extern "C" __declspec(dllexport) void PluginUnload(NodeEditorRegistery* registry) {
	// Unregister in reverse order
	registry->UnregisterNode("Blueprint", "MyCustomNode");
	registry->UnregisterPin("my_custom_type");
	// ...

	// Release any allocated resources
	MyResourceManager::Shutdown();
}
```

### 4. Thread Safety
- Plugin registration happens on main thread
- Node execution may happen on worker threads
- Use thread-safe data structures for shared state

## Example Plugins

### Math Plugin
- Vector2/3/4 nodes
- Matrix operations
- Trigonometry
- Interpolation

### AI/ML Plugin
- Tensor nodes
- Neural network layers
- Inference execution
- Model loading

### Physics Plugin
- Rigid body nodes
- Collision detection
- Forces/impulses
- Joint constraints

### Network Plugin
- HTTP request nodes
- WebSocket nodes
- Serialization helpers
- Multiplayer sync

## Debugging Plugins

1. **Enable plugin logging**: Set `ARC_LOG_PLUGINS=1` environment variable
2. **Check registration**: Use `NodeEditorRegistery::Get()->GetRegisteredNodes("Blueprint")` in Lua console
3. **Visual Studio**: Attach to process, set breakpoints in plugin code
4. **ImGui Debug**: Use `ImGui::ShowDebugLogWindow()` for UI debugging

## Distribution

1. Build plugin in Release mode
2. Copy DLL to `Resources/Plugins/`
3. Include `plugin.json` manifest
4. Document installation in README
5. Consider code signing for production

## API Reference

See [API_REFERENCE.md](API_REFERENCE.md) for complete class documentation.