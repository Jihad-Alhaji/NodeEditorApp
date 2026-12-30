# Node Editor App - API Reference

## Core Classes

### Widget (Base Class)
```cpp
class Widget {
public:
	// Lifecycle
	virtual void Construct();
	virtual void Destruct();
	virtual void Tick(double DeltaTime);
	virtual void Draw();

	// Layout
	virtual void UpdateLayout(const Rect& ParentRect);

	// Event Handling
	virtual bool HandleEvent(WidgetEvent& Event);
	virtual bool OnEvent(WidgetEvent& Event);

	// Hierarchy
	void AddChild(std::shared_ptr<Widget> Child);
	const std::vector<std::shared_ptr<Widget>>& GetChildren() const;
	Widget* GetParent() const;

	// Properties
	void SetPosition(Vec2 InPos);
	void SetSize(Vec2 InSize);
	void SetAutoSize(bool b);
	void SetVisible(bool v);
	void SetAlignment(EAlign HAlign, EAlign VAlign);

	// Drag & Drop
	virtual void OnDragStarted();
	virtual void OnDragUpdate(const ImVec2& mPos, const ImVec2& delta);
	virtual void OnDragEnded();
	virtual bool OnRecieveDrop(WidgetEvent& e);
	bool IsDraggable() const;
};
```

### UIManager
```cpp
class UIManager {
public:
	UIManager(Vec2 Size);

	void AddRootWidget(std::shared_ptr<Widget> Widget);
	void UpdateLayout();
	void Tick(double DeltaTime);
	void Draw();
	void HandleEvents();
	void DispatchEvent(WidgetEvent& Event, bool OnlyOnHovered = true);
	void SetViewRect(Rect newRect);

	// Drag & Drop
	bool BeginDrag(Widget* wid);
	void UpdateDrag();
	void EndDrag(bool drop = true);
	bool IsDragging() const;
};
```

### GraphView
```cpp
class GraphView : public Widget, public ISerializationInterface {
public:
	using DocumentArchive = nlohmann::json;

	GraphView();

	// Coordinate conversion
	ImVec2 ScreenToGraph(const ImVec2& screenPos) const;
	ImVec2 GraphToScreen(const ImVec2& graphPos) const;

	// Node management
	void AddNode(std::shared_ptr<GraphNode> node);
	std::vector<std::shared_ptr<GraphNode>> GetNodes() const;
	void RemoveNode(size_t id);

	// Connection management
	void AddConnection(std::shared_ptr<GraphConnection>&& conn);
	void RemoveConnection(size_t connId);
	std::vector<std::shared_ptr<GraphConnection>> GetConnections() const;

	// Serialization
	DocumentArchive SaveDocument(const std::string& graphType) const;
	bool LoadDocument(const DocumentArchive& document, const std::string& expectedGraphType, std::string& diagnostic);
	bool Load(const DocumentArchive& archive) override;
	void Save(DocumentArchive& archive) override;

	// Node dragging
	void BeginDragNode(std::shared_ptr<GraphNode> n);
	void UpdateDragNode(const ImVec2& mouseDelta);
	void EndDragNode();

	// Focus
	void SetFocusedNode(std::weak_ptr<GraphNode> n);
	Structures::TMultiDelegate<std::weak_ptr<GraphNode>> OnFocusedNodeChanged;

	// Events
	void PushEvent(ARC::Event&& e);

protected:
	virtual void DrawConnection(const GraphConnection& con);
	virtual void DrawContextMenu();
};
```

### GraphNode
```cpp
class GraphNode : public Widget, public std::enable_shared_from_this<GraphNode> {
public:
	std::string Title;
	ImVec2 GraphPos = { 0, 0 };
	ImVec2 NodeSize = { 160, 80 };
	size_t NodeId = -1;
	uint64_t DocumentId = 0;
	std::string TypeKey;

	std::vector<std::shared_ptr<GraphPin>> Inputs;
	std::vector<std::shared_ptr<GraphPin>> Outputs;

	GraphNode(const std::string& title);

	// Serialization
	virtual nlohmann::json SaveProperties() const;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic);
	virtual nlohmann::json SavePins() const;
	virtual bool LoadPins(const nlohmann::json& value, std::string& diagnostic);

	// Pin management
	void AddPin(std::shared_ptr<GraphPin> pin);

	// Utilities
	void DisconnectAll();
	void DeleteNode();
	void DublicateNode();

	// Graph access
	inline GraphView* GetGraph() const;

protected:
	virtual void DrawContextMenu();
	virtual void DrawContents() {}

	std::shared_ptr<UI_VerticalBox> VB_InPins;
	std::shared_ptr<UI_VerticalBox> VB_OutPins;
};
```

### GraphPin
```cpp
class GraphPin : public Widget, public std::enable_shared_from_this<GraphPin> {
public:
	enum class EPinType { Input, Output };
	enum class EPinRole { Data, Flow };

	EPinType Type = EPinType::Input;
	EPinRole Role = EPinRole::Data;
	const static inline float PinCircleRadius = 8;

	std::string Name;
	std::string PinKey;  // Stable semantic identity
	std::weak_ptr<GraphNode> ParentNode;

	GraphPin();

	virtual bool IsFlowPin() const { return Role == EPinRole::Flow; }
	virtual bool AllowMultipleConnections() const;
	virtual bool AllowConnectionWith(std::shared_ptr<GraphPin> other) const;

	void SetName(std::string pinName);
	inline bool IsConnected() const { return !Connections.empty(); }
	void DisconnectAll();

	// Serialization
	virtual nlohmann::json SaveProperties() const;
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic);

	uint8_t PinId = -1;
	std::unordered_map<size_t, std::weak_ptr<GraphConnection>> Connections;

	uint8_t bShowPinName : 1 = true;
	uint8_t bDrawContent : 1 = false;
	ImColor PinColor = IM_COL32(20, 220, 210, 220);

protected:
	virtual void DrawPinHandle();
	virtual void DrawPinHeader();
	virtual void DrawPinContent() {}
};
```

### GraphConnection
```cpp
class GraphConnection : public std::enable_shared_from_this<GraphConnection> {
public:
	GraphConnection(std::shared_ptr<GraphPin> from, std::shared_ptr<GraphPin> to);

	std::weak_ptr<GraphPin> From;
	std::weak_ptr<GraphPin> To;
	size_t ConnectionId = -1;

protected:
	friend class GraphView;
	void Connect();
	void Disconnect();
};
```

### BlueprintGraph
```cpp
class BlueprintGraph : public GraphView {
public:
	struct ExecutionResult {
		struct StartResult {
			size_t StartNodeId = 0;
			bool Executed = false;
			bool Success = false;
			std::size_t StepsExecuted = 0;
			std::string Diagnostic;
		};
		bool Success = false;
		std::string Diagnostic;
		std::size_t StepsExecuted = 0;
		std::vector<StartResult> StartResults;
	};

	static constexpr std::size_t DefaultStepLimit = 1024;

	BlueprintGraph();
	ExecutionResult Execute(std::size_t stepLimit = DefaultStepLimit);

protected:
	void DrawContextMenu() override;
};
```

### BlueprintNode
```cpp
class BlueprintNode : public GraphNode {
public:
	struct ExecutionResult {
		enum class Outcome { Failure, Continue, Complete };
		Outcome Result = Outcome::Failure;
		std::string OutputPinKey;
		std::string Diagnostic;

		static ExecutionResult Continue(std::string outputPinKey);
		static ExecutionResult Complete();
		static ExecutionResult Failure(std::string diagnostic);
	};

	using Args_t = std::vector<std::shared_ptr<GraphPin>>;
	using Function_t = std::function<bool(const Args_t&, const Args_t&)>;

	BlueprintNode();
	Function_t Function;

	void DrawContextMenu() override;
	bool ExecuteFromHere();
	virtual bool Execute();
	virtual ExecutionResult ExecuteFlow();
	virtual bool IsStartNode() const { return false; }
};
```

### NodeEditorRegistery (Singleton)
```cpp
class NodeEditorRegistery {
public:
	static NodeEditorRegistery* Get();
	static NodeEditorRegistery& GetChecked();
	static void Initialize();

	// Graph types
	void RegisterGraph(const std::string& Key, std::shared_ptr<GraphViewFactory>&& factory);
	std::vector<std::string> GetRegisteredGraphs();
	GraphViewFactory* GetGraphFactory(const std::string& Key);
	std::shared_ptr<GraphView> SpawnGraph(const std::string& Key);
	void UnregisterGraph(const std::string& Key);

	// Node types
	void RegisterNode(const std::string& GraphKey, const std::string& Key, std::shared_ptr<GraphNodeFactory>&& factory);
	std::vector<std::string> GetRegisteredNodes(const std::string& GraphKey);
	GraphNodeFactory* GetNodeFactory(const std::string& GraphKey, const std::string& Key);
	std::shared_ptr<GraphNode> SpawnNode(const std::string& GraphKey, const std::string& Key);
	void UnregisterNode(const std::string& GraphKey, const std::string& Key);

	// Pin types
	void RegisterPin(const std::string& Key, std::shared_ptr<GraphPinFactory>&& factory);
	std::vector<std::string> GetRegisteredPins();
	GraphPinFactory* GetPinFactory(const std::string& Key);
	std::shared_ptr<GraphPin> SpawnPin(const std::string& Key);
	void UnregisterPin(const std::string& Key);
};
```

## Factory Interfaces

### GraphViewFactory
```cpp
struct GraphViewFactory {
	virtual std::string GetTypeKey() const { return {}; }
	virtual std::shared_ptr<GraphView> Create(NodeEditorRegistery* Registery) const = 0;
};
```

### GraphNodeFactory
```cpp
struct GraphNodeFactory {
	virtual std::string GetTypeKey() const { return {}; }
	virtual std::shared_ptr<GraphNode> Create(NodeEditorRegistery* Registery) const = 0;
};
```

### GraphPinFactory
```cpp
struct GraphPinFactory {
	virtual std::shared_ptr<GraphPin> Create(NodeEditorRegistery* Registery) const = 0;
};
```

## Built-in Node Types (Blueprint Graph)

| Type Key | Title | Description |
|----------|-------|-------------|
| `Start` | Start | Entry point, single flow output |
| `Print Message` | Print Message | Logs message, flow in/out |
| `default` | default node | Generic flow node |
| `int` | integer | Integer value pin |
| `float` | float | Float value pin |
| `bool` | boolean | Boolean value pin |
| `string` | string | String value pin |
| `debug_print` | print | Debug print with data input |

## Built-in Pin Types

| Type Key | Class | Role | Color |
|----------|-------|------|-------|
| `flow` | BlueprintFlowPin | Flow | Gray |
| `int` | BlueprintPin_Integer | Data | Blue |
| `float` | BlueprintPin_Float | Data | Green |
| `bool` | BlueprintPin_Boolean | Data | Red |
| `string` | BlueprintPin_String | Data | Pink |
| `default` | GraphPin | Data | Teal |

## Serialization Format (Schema v1)

```json
{
  "schema_version": 1,
  "graph_type": "Blueprint",
  "next_node_id": "14",
  "nodes": [
	{
	  "id": "11",
	  "type": "Start",
	  "position": { "x": 686.8, "y": 140.3 },
	  "properties": {},
	  "pins": {
		"inputs": {},
		"outputs": { "exec.out": {} }
	  }
	}
  ],
  "connections": [
	{
	  "from": { "node_id": "11", "pin_key": "exec.out" },
	  "to": { "node_id": "12", "pin_key": "exec.in" }
	}
  ]
}
```

## Event System

### WidgetEvent
```cpp
enum class EEventType {
	None, MouseMove, MouseClick, MouseRelease, MouseWheel,
	MouseEnter, MouseLeave, FocusGained, FocusLost,
	KeyDown, KeyUp, Drop
};

struct WidgetEvent {
	EEventType Type = EEventType::None;
	Vec2 MousePos = {};
	Vec2 Value = {};
	int Key = 0;
	void* Payload = nullptr;
};
```

## Extension Guide

### Adding a New Node Type
1. Create node class inheriting from `BlueprintNode` or `GraphNode`
2. Create factory class inheriting from `GraphNodeFactory`
3. Register in `RegisterBlueprintGraph()` or plugin entry:
```cpp
auto factory = std::make_shared<MyNode_Factory>();
factory->TypeKey = "MyNode";
factory->Title = "My Node";
factory->Inputs.push_back({ "flow", "in", "exec.in" });
factory->Outputs.push_back({ "flow", "out", "exec.out" });
factory->Function = [](const Args_t& in, const Args_t& out) { return true; };
reg->RegisterNode("Blueprint", "MyNode", std::move(factory));
```

### Adding a New Pin Type
1. Create pin class inheriting from `GraphPin` or `BlueprintPin_*`
2. Create factory class inheriting from `GraphPinFactory`
3. Register:
```cpp
reg->RegisterPin("mytype", std::make_shared<MyPin_Factory>());
```

### Adding a New Graph Type
1. Create graph class inheriting from `GraphView`
2. Create factory class inheriting from `GraphViewFactory`
3. Register:
```cpp
reg->RegisterGraph("MyGraph", std::make_shared<MyGraph_Factory>());
```