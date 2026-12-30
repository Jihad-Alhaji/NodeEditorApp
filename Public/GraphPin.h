#pragma once
#include "Widget.h"
#include <string>
#include <memory>
#include <unordered_map>
#include <cstdint>
#include <nlohmann.hpp>

namespace NodeEditor
{
class GraphView; class GraphNode;
enum class EPinType { Input, Output };
enum class EPinRole { Data, Flow };

class GraphPin : public Widget, public std::enable_shared_from_this<GraphPin>
{
public:
	EPinType Type = EPinType::Input;
	EPinRole Role = EPinRole::Data;
	static constexpr float PinCircleRadius = 8.0f;

	std::string Name;
	// Stable semantic identity from the node definition; independent of label and PinId.
	std::string PinKey;

	// weak backref to owning node
	std::weak_ptr<class GraphNode> ParentNode;

	GraphPin();
	virtual bool IsFlowPin() const { return Role == EPinRole::Flow; }
	virtual bool AllowMultipleConnections() const;
	virtual bool AllowConnectionWith(std::shared_ptr<GraphPin> other) const;
	void Draw() override;
	virtual void Tick(double DeltaTime) override;
	virtual void DrawContextMenu();
	bool OnRecieveDrop(WidgetEvent& e) override;
	virtual bool OnMouseEnter(WidgetEvent& e) override;
	virtual bool OnMouseLeave(WidgetEvent& e) override;

	void SetName(std::string pinName) { Name = std::move(pinName); };

	inline bool IsConnected() const { return !Connections.empty(); }
	void DisconnectAll();

	virtual nlohmann::json SaveProperties() const { return nlohmann::json::object(); }
	virtual bool LoadProperties(const nlohmann::json& value, std::string& diagnostic) { if (!value.is_object() || !value.empty()) { diagnostic = "unsupported pin properties"; return false; } return true; }


	//effectively its index in the parent node
	uint8_t PinId = -1;

	std::unordered_map<size_t, std::weak_ptr<class GraphConnection>> Connections;

	uint8_t bShowPinName : 1 = true;
	uint8_t bDrawContent : 1 = false;

	// Pin type identifier for color lookup (e.g., "flow", "int", "float", "bool", "string", "vector", "object")
	std::string PinDataType = "default";

	//draws the pin circle
	virtual void DrawPinHandle();

	//draws the pin name
	virtual void DrawPinHeader();

	//draws the pin content, if any
	virtual void DrawPinContent() {};

	// Getters for animation state (used by GraphView for flow animation)
	float GetFlowDashOffset() const { return m_FlowDashOffset; }
	float GetHoverAnim() const { return m_HoverAnim; }
	float GetConnectedAnim() const { return m_ConnectedAnim; }

protected:
	// Animation state
	float m_HoverAnim = 0.0f;        // 0.0 -> 1.0
	float m_ConnectedAnim = 0.0f;    // 0.0 -> 1.0
	float m_FlowDashOffset = 0.0f;   // For animated flow connections
};

class GraphConnection : public std::enable_shared_from_this<GraphConnection>
{
public:
    GraphConnection(std::shared_ptr<GraphPin> from, std::shared_ptr<GraphPin> to);
   
    std::weak_ptr<GraphPin> From;
    std::weak_ptr<GraphPin> To;

    // generated from pin and node ids
    size_t ConnectionId = -1;

protected:
    friend class GraphView;
    void Connect();
    void Disconnect();
};


}


