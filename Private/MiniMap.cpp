#include "MiniMap.h"
#include "GraphNode.h"
#include "GraphPin.h"
#include "Theme.h"
#include <imgui/imgui.h>
#include <algorithm>

namespace NodeEditor
{

MiniMap::MiniMap(std::shared_ptr<GraphView> graphView)
	: Widget("MiniMap"), m_GraphView(std::move(graphView))
{
	bTickAllowed = false;
	bVisible = true;
	Size = m_MapSize;
}

void MiniMap::UpdateLayout(const Rect& ParentRect)
{
	// Position at bottom-right of parent with some margin
	const float margin = 12.0f;
	Position = ImVec2(
		ParentRect.Max.x - m_MapSize.x - margin,
		ParentRect.Max.y - m_MapSize.y - margin
	);
	Size = m_MapSize;

	AbsoluteRect.Min = ParentRect.Min + Position;
	AbsoluteRect.Max = AbsoluteRect.Min + Size;

	// Propagate to children (none for MiniMap)
	for (auto& Child : Children)
	{
		if (Child->IsVisible())
			Child->UpdateLayout(AbsoluteRect);
	}
}

void MiniMap::Draw()
{
	if (!bVisible || !m_GraphView)
		return;

	ImDrawList* dl = ImGui::GetWindowDrawList();
	const auto& theme = Theme::Get();
	const auto& colors = theme.GetColors();

	DrawBackground(dl);
	DrawNodes(dl);
	DrawViewportIndicator(dl);
	DrawBorder(dl);
}

void MiniMap::DrawBackground(ImDrawList* dl)
{
	const auto& colors = Theme::Get().GetColors();

	// Background
	dl->AddRectFilled(AbsoluteRect.Min, AbsoluteRect.Max, 
					  Theme::ToU32(colors.BG_Secondary), Theme::Radius_Medium);

	// Subtle grid pattern
	float gridSize = 20.0f;
	ImU32 gridColor = Theme::ToU32(colors.Grid_Minor);
	for (float x = AbsoluteRect.Min.x; x < AbsoluteRect.Max.x; x += gridSize)
	{
		dl->AddLine(ImVec2(x, AbsoluteRect.Min.y), ImVec2(x, AbsoluteRect.Max.y), gridColor);
	}
	for (float y = AbsoluteRect.Min.y; y < AbsoluteRect.Max.y; y += gridSize)
	{
		dl->AddLine(ImVec2(AbsoluteRect.Min.x, y), ImVec2(AbsoluteRect.Max.x, y), gridColor);
	}
}

void MiniMap::DrawNodes(ImDrawList* dl)
{
	if (!m_GraphView)
		return;

	const auto& colors = Theme::Get().GetColors();
	float scale = GetScale();

	for (const auto& node : m_GraphView->GetNodes())
	{
		if (!node->IsVisible())
			continue;

		// Get node position in graph space
		ImVec2 graphPos = node->GraphPos;
		ImVec2 nodeSize = node->NodeSize * m_GraphView->GetZoom();

		// Convert to minimap coordinates
		ImVec2 mmPos = GraphToMiniMap(graphPos);
		ImVec2 mmSize = ImVec2(nodeSize.x * scale, nodeSize.y * scale);

		// Clamp to minimap bounds
		ImVec2 a = ImVec2(
			std::max(mmPos.x, AbsoluteRect.Min.x + 1),
			std::max(mmPos.y, AbsoluteRect.Min.y + 1)
		);
		ImVec2 b = ImVec2(
			std::min(mmPos.x + mmSize.x, AbsoluteRect.Max.x - 1),
			std::min(mmPos.y + mmSize.y, AbsoluteRect.Max.y - 1)
		);

		if (a.x >= b.x || a.y >= b.y)
			continue;

		// Determine node color based on type
		ImVec4 nodeColor = Theme::Get().GetNodeHeaderColor(node->TypeKey);
		ImU32 fillColor = Theme::ToU32(nodeColor, 0.7f);
		ImU32 borderColor = Theme::ToU32(nodeColor, 1.0f);

		// Draw node rectangle
		dl->AddRectFilled(a, b, fillColor, 2.0f);
		dl->AddRect(a, b, borderColor, 2.0f, 0, 1.0f);

		// Draw pin indicators (small dots)
		float pinScale = 2.0f * scale;
		for (const auto& pin : node->Inputs)
		{
			if (pin->IsConnected())
			{
				ImVec2 pinPos = GraphToMiniMap(pin->GetAbsoluteRect().Center());
				if (AbsoluteRect.Contains(pinPos))
				{
					dl->AddCircleFilled(pinPos, pinScale, Theme::ToU32(Theme::Get().GetPinColor("default")));
				}
			}
		}
		for (const auto& pin : node->Outputs)
		{
			if (pin->IsConnected())
			{
				ImVec2 pinPos = GraphToMiniMap(pin->GetAbsoluteRect().Center());
				if (AbsoluteRect.Contains(pinPos))
				{
					dl->AddCircleFilled(pinPos, pinScale, Theme::ToU32(Theme::Get().GetPinColor("default")));
				}
			}
		}
	}

	// Draw connections (subtle lines)
	ImU32 connColor = Theme::ToU32(colors.Conn_Default, 0.3f);
	for (const auto& conn : m_GraphView->GetConnections())
	{
		auto from = conn->From.lock();
		auto to = conn->To.lock();
		if (!from || !to) continue;

		ImVec2 p1 = GraphToMiniMap(from->GetAbsoluteRect().Center());
		ImVec2 p2 = GraphToMiniMap(to->GetAbsoluteRect().Center());

		if (AbsoluteRect.Contains(p1) || AbsoluteRect.Contains(p2))
		{
			dl->AddLine(p1, p2, connColor, 0.5f * scale);
		}
	}
}

void MiniMap::DrawViewportIndicator(ImDrawList* dl)
{
	const auto& colors = Theme::Get().GetColors();

	// Calculate viewport rectangle in minimap coordinates
	ImVec2 viewMin = m_GraphView->ScreenToGraph(m_GraphView->GetAbsoluteRect().Min);
	ImVec2 viewMax = m_GraphView->ScreenToGraph(m_GraphView->GetAbsoluteRect().Max);

	m_ViewportRectMin = GraphToMiniMap(viewMin);
	m_ViewportRectMax = GraphToMiniMap(viewMax);

	// Clamp to minimap bounds
	m_ViewportRectMin.x = std::clamp(m_ViewportRectMin.x, AbsoluteRect.Min.x, AbsoluteRect.Max.x);
	m_ViewportRectMin.y = std::clamp(m_ViewportRectMin.y, AbsoluteRect.Min.y, AbsoluteRect.Max.y);
	m_ViewportRectMax.x = std::clamp(m_ViewportRectMax.x, AbsoluteRect.Min.x, AbsoluteRect.Max.x);
	m_ViewportRectMax.y = std::clamp(m_ViewportRectMax.y, AbsoluteRect.Min.y, AbsoluteRect.Max.y);

	// Draw viewport rectangle
	ImU32 viewportColor = Theme::ToU32(colors.Text_Primary, 0.8f);
	ImU32 viewportFill = Theme::ToU32(colors.Text_Primary, 0.1f);

	dl->AddRectFilled(m_ViewportRectMin, m_ViewportRectMax, viewportFill);
	dl->AddRect(m_ViewportRectMin, m_ViewportRectMax, viewportColor, 0.0f, 0, 1.5f);

	// Draw corner handles for resize indication
	float handleSize = 4.0f;
	ImU32 handleColor = Theme::ToU32(colors.Text_Primary);
	dl->AddRectFilled(
		ImVec2(m_ViewportRectMin.x - handleSize * 0.5f, m_ViewportRectMin.y - handleSize * 0.5f),
		ImVec2(m_ViewportRectMin.x + handleSize * 0.5f, m_ViewportRectMin.y + handleSize * 0.5f),
		handleColor
	);
	dl->AddRectFilled(
		ImVec2(m_ViewportRectMax.x - handleSize * 0.5f, m_ViewportRectMax.y - handleSize * 0.5f),
		ImVec2(m_ViewportRectMax.x + handleSize * 0.5f, m_ViewportRectMax.y + handleSize * 0.5f),
		handleColor
	);
}

void MiniMap::DrawBorder(ImDrawList* dl)
{
	const auto& colors = Theme::Get().GetColors();
	ImU32 borderColor = Theme::ToU32(colors.Border_Default);
	dl->AddRect(AbsoluteRect.Min, AbsoluteRect.Max, borderColor, Theme::Radius_Medium, 0, 1.5f);
}

ImVec2 MiniMap::GraphToMiniMap(const ImVec2& graphPos) const
{
	if (!m_GraphView)
		return AbsoluteRect.Min;

	float scale = GetScale();
	ImVec2 graphOrigin = m_GraphView->GetCanvasOrigin(); // Graph (0,0) in screen space
	ImVec2 graphSize = m_GraphView->GetSize() / m_GraphView->GetZoom(); // Graph view size in graph space

	// Center of graph view in graph coordinates
	ImVec2 viewCenter = m_GraphView->ScreenToGraph(m_GraphView->GetAbsoluteRect().Center());

	// Minimap center
	ImVec2 mmCenter = AbsoluteRect.Center();

	// Convert: graphPos -> offset from view center -> scaled -> minimap center
	ImVec2 offset = graphPos - viewCenter;
	return ImVec2(mmCenter.x + offset.x * scale, mmCenter.y + offset.y * scale);
}

ImVec2 MiniMap::MiniMapToGraph(const ImVec2& miniMapPos) const
{
	if (!m_GraphView)
		return ImVec2(0, 0);

	float scale = GetScale();
	ImVec2 mmCenter = AbsoluteRect.Center();
	ImVec2 viewCenter = m_GraphView->ScreenToGraph(m_GraphView->GetAbsoluteRect().Center());

	ImVec2 offset = ImVec2((miniMapPos.x - mmCenter.x) / scale, (miniMapPos.y - mmCenter.y) / scale);
	return viewCenter + offset;
}

float MiniMap::GetScale() const
{
	if (!m_GraphView)
		return 1.0f;

	// Scale so the entire graph view fits in minimap with some padding
	float graphViewWidth = m_GraphView->GetSize().x / m_GraphView->GetZoom();
	float graphViewHeight = m_GraphView->GetSize().y / m_GraphView->GetZoom();

	float scaleX = m_MapSize.x / graphViewWidth;
	float scaleY = m_MapSize.y / graphViewHeight;

	return std::min(scaleX, scaleY) * 0.9f; // 90% to leave some margin
}

bool MiniMap::OnMouseClick(WidgetEvent& e)
{
	if (!bVisible || !m_GraphView)
		return false;

	// Check if clicking on viewport indicator
	if (m_ViewportRectMax.x > m_ViewportRectMin.x && m_ViewportRectMax.y > m_ViewportRectMin.y)
	{
		if (e.MousePos.x >= m_ViewportRectMin.x && e.MousePos.x <= m_ViewportRectMax.x &&
			e.MousePos.y >= m_ViewportRectMin.y && e.MousePos.y <= m_ViewportRectMax.y)
		{
			m_DraggingViewport = true;
			m_DragStartMousePos = e.MousePos;
			m_DragStartViewportPos = m_GraphView->GetScrollOffset();
			return true;
		}
	}

	// Click anywhere on minimap to pan
	if (AbsoluteRect.Contains(e.MousePos))
	{
		ImVec2 graphPos = MiniMapToGraph(e.MousePos);
		ImVec2 screenCenter = m_GraphView->GetAbsoluteRect().Center();
		ImVec2 targetScreenPos = m_GraphView->GraphToScreen(graphPos);
		ImVec2 delta = screenCenter - targetScreenPos;
		m_GraphView->GetScrollOffset() += delta / m_GraphView->GetZoom();
		return true;
	}

	return false;
}

bool MiniMap::OnMouseMove(WidgetEvent& e)
{
	if (!bVisible || !m_GraphView || !m_DraggingViewport)
		return false;

	ImVec2 delta = ImVec2(e.MousePos.x - m_DragStartMousePos.x, e.MousePos.y - m_DragStartMousePos.y);
	float scale = GetScale();

	// Convert minimap delta to graph space delta
	ImVec2 graphDelta = ImVec2(delta.x / scale, delta.y / scale);
	m_GraphView->GetScrollOffset() = m_DragStartViewportPos - graphDelta;

	return true;
}

bool MiniMap::OnMouseRelease(WidgetEvent& e)
{
	if (m_DraggingViewport)
	{
		m_DraggingViewport = false;
		return true;
	}
	return false;
}

} // namespace NodeEditor