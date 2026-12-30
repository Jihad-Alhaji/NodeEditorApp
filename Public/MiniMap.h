#pragma once
#include "Widget.h"
#include "GraphView.h"
#include <memory>

namespace NodeEditor
{

class MiniMap : public Widget
{
public:
	MiniMap(std::shared_ptr<GraphView> graphView);
	virtual ~MiniMap() = default;

	virtual void Draw() override;
	virtual void UpdateLayout(const Rect& ParentRect) override;
	virtual bool OnMouseClick(WidgetEvent& e) override;
	virtual bool OnMouseMove(WidgetEvent& e) override;
	virtual bool OnMouseRelease(WidgetEvent& e) override;

	void SetVisible(bool visible) { bVisible = visible; }
	bool IsVisible() const { return bVisible; }
	void ToggleVisibility() { bVisible = !bVisible; }

	// Configuration
	void SetSize(const ImVec2& size) { m_MapSize = size; }
	void SetPosition(const ImVec2& pos) { m_MapPosition = pos; }

protected:
	std::shared_ptr<GraphView> m_GraphView;
	ImVec2 m_MapSize = ImVec2(200, 150);
	ImVec2 m_MapPosition = ImVec2(0, 0); // Relative to parent bottom-right

	// Viewport indicator
	ImVec2 m_ViewportRectMin;
	ImVec2 m_ViewportRectMax;
	bool m_DraggingViewport = false;
	ImVec2 m_DragStartMousePos;
	ImVec2 m_DragStartViewportPos;

	// Rendering helpers
	void DrawBackground(ImDrawList* dl);
	void DrawNodes(ImDrawList* dl);
	void DrawViewportIndicator(ImDrawList* dl);
	void DrawBorder(ImDrawList* dl);

	// Coordinate conversion
	ImVec2 GraphToMiniMap(const ImVec2& graphPos) const;
	ImVec2 MiniMapToGraph(const ImVec2& miniMapPos) const;
	float GetScale() const;
};

} // namespace NodeEditor