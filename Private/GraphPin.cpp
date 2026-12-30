#include "GraphPin.h"
#include "GraphNode.h"
#include "GraphView.h"
#include "Theme.h"
#include <Hash.h>
#include <algorithm>
namespace NodeEditor
{
    GraphConnection::GraphConnection(std::shared_ptr<GraphPin> from, std::shared_ptr<GraphPin> to) :
        From{ from }, To{ to }
    {
        ConnectionId = from->ParentNode.lock()->NodeId;
        hash_combine(ConnectionId, from->PinId, to->ParentNode.lock()->NodeId, to->PinId);
    }

    void GraphConnection::Connect()
    {
        auto f = From.lock();
        auto t = To.lock();
        if (f && t)
        {
            auto ref = shared_from_this();
            f->Connections[ConnectionId] = ref;
            t->Connections[ConnectionId] = ref;
        }
    }

    void GraphConnection::Disconnect()
    {
        auto f = From.lock();
        auto t = To.lock();
        if (f && t)
        {
            f->Connections.erase(ConnectionId);
            t->Connections.erase(ConnectionId);
        }
    }

    GraphPin::GraphPin() :Widget("pin")
    {
        bTickAllowed = true; // Enable tick for animations
        Size = { 16,16 };
        HorizontalAlign = EAlign::Center;
        VerticalAlign = EAlign::Top;
        bDraggable = true;
        m_HoverAnim = 0.0f;
        m_ConnectedAnim = 0.0f;
        m_FlowDashOffset = 0.0f;
    }
    bool GraphPin::AllowMultipleConnections() const
    {
		//flow pins can have one out connection, and multiple in connections, data pins can have multiple connections
		if (IsFlowPin())
		{
			return Type == EPinType::Output? false : true;
		}
        return true;
    }

    bool GraphPin::AllowConnectionWith(std::shared_ptr<GraphPin> other) const
    {
        if (!other)
        {
            return false;
        }
        //flow pins can only connect to flow pins, data pins can only connect to data pins
        if (Role != other->Role)
        {
            return false;
        }
        return true;
    }

	void GraphPin::Tick(double DeltaTime)
	{
		const float dt = static_cast<float>(DeltaTime);
		const auto& theme = Theme::Get();

		// Hover animation
		float hoverTarget = bHovered ? 1.0f : 0.0f;
		m_HoverAnim += (hoverTarget - m_HoverAnim) * std::min(1.0f, dt * 12.0f);

		// Connected animation
		float connectedTarget = IsConnected() ? 1.0f : 0.0f;
		m_ConnectedAnim += (connectedTarget - m_ConnectedAnim) * std::min(1.0f, dt * 8.0f);

		// Flow dash animation
		if (IsFlowPin() && IsConnected())
		{
			m_FlowDashOffset += dt * 100.0f; // pixels per second
			if (m_FlowDashOffset > 20.0f)
				m_FlowDashOffset -= 20.0f;
		}

		Widget::Tick(DeltaTime);
	}

	void GraphPin::Draw()
	{
		ImGui::PushID(this);
		ImDrawList* dl = ImGui::GetWindowDrawList();
		const auto& theme = Theme::Get();
		const auto& colors = theme.GetColors();

		ImVec2 center = AbsoluteRect.Center();

		auto parent = ParentNode.lock();
		auto graph = parent ? parent->GetGraph() : nullptr;
		float zoom = graph ? graph->GetZoom() : 1.f;

		ImGui::SetCursorScreenPos(AbsoluteRect.Min);
		ImGui::BeginGroup();
		ImGui::InvisibleButton("btn", AbsoluteRect.Size());
		if (ImGui::BeginPopupContextItem("PinCtxMenu"))
		{
			DrawContextMenu();
			ImGui::EndPopup();
		}

		DrawPinHandle();
		if (bShowPinName)
			DrawPinHeader();
		if (bDrawContent && Type == EPinType::Input)
			DrawPinContent();

		ImGui::EndGroup();

		// Draw hover glow
		if (m_HoverAnim > 0.0f)
		{
			float glowRadius = Theme::Pin_Radius + 3.0f * m_HoverAnim;
			ImVec4 pinColor = theme.GetPinColor(PinDataType);
			// Pulsing glow
			float pulse = (std::sin(ImGui::GetTime() * 4.0f) + 1.0f) * 0.5f;
			float glowAlpha = m_HoverAnim * 0.4f * (0.5f + pulse * 0.5f);
			dl->AddCircle(center, glowRadius, Theme::ToU32(pinColor, glowAlpha), 0, 2.0f + m_HoverAnim * 2.0f);
		}

		// Handle drawing the connection line when dragging a pin
		if (bDragged)
		{
			ImDrawList* fgDl = ImGui::GetForegroundDrawList();
			ImVec2 mPos = ImGui::GetMousePos();
			float offset = (Type == EPinType::Output ? 50.f : -50.f) * zoom;

			ImVec4 pinColor = theme.GetPinColor(PinDataType);
			ImU32 dragColor = Theme::ToU32(pinColor, 0.8f);

			if (IsFlowPin())
			{
				// Dashed line for flow pins
				fgDl->AddBezierCubic(center, {center.x + offset, center.y}, {mPos.x - offset, mPos.y}, mPos, dragColor, Theme::Conn_Width_Default, 10.0f);
			}
			else
			{
				fgDl->AddBezierCubic(center, {center.x + offset, center.y}, {mPos.x - offset, mPos.y}, mPos, dragColor, Theme::Conn_Width_Default);
			}
		}
		ImGui::PopID();
	}

	void GraphPin::DrawContextMenu()
	{
		if (ImGui::Selectable("Disconnect"))
		{
			DisconnectAll();
		}
	}

	bool GraphPin::OnMouseEnter(WidgetEvent& e)
	{
		return false;
	}

	bool GraphPin::OnMouseLeave(WidgetEvent& e)
	{
		return false;
	}

    bool GraphPin::OnRecieveDrop(WidgetEvent& e)
    {
        GraphPin* inPin = static_cast<GraphPin*>(e.Payload);
        //connect pins of different types, that are not the same pin and that are on different nodes
        if (inPin && inPin != this && inPin->Type != Type && ParentNode.lock() != inPin->ParentNode.lock())
        {
            GraphView* g = ParentNode.lock()->GetGraph();

            //always make connects from an output pin to an input pin
            std::shared_ptr<GraphConnection> conn{};
            if (Type == EPinType::Input)
            {
                conn = std::make_shared<GraphConnection>(inPin->shared_from_this(), shared_from_this());
            }
            else
            {
                conn = std::make_shared<GraphConnection>(shared_from_this() , inPin->shared_from_this());
            }

            //add connection to graph
            g->AddConnection(std::move(conn));
            return true;
        }
        return false;
    }

    void GraphPin::DisconnectAll()
    {
        if (!IsConnected())
        {
            return;
        }
        auto g = ParentNode.lock()->GetGraph();
        //this safely loops until all connections has be removed
        auto oldConns = std::move(Connections);
        for (const auto& [id,conn] : oldConns) {
            g->RemoveConnection(id);
        }
    }

    void GraphPin::DrawPinHandle()
    {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        const auto& theme = Theme::Get();
        const auto& colors = theme.GetColors();

        ImVec2 center = AbsoluteRect.Center();
        ImVec4 pinColor = theme.GetPinColor(PinDataType);
        float radius = Theme::Pin_Radius;

        // Base circle
        ImU32 fillColor = Theme::ToU32(pinColor);
        dl->AddCircleFilled(center, radius, fillColor);

        // Connected state: inner white dot
        if (m_ConnectedAnim > 0.0f)
        {
            float innerRadius = 3.0f * m_ConnectedAnim;
            ImU32 innerColor = Theme::ToU32(colors.Text_Inverse, m_ConnectedAnim);
            dl->AddCircleFilled(center, innerRadius, innerColor);
        }

        // Subtle border
        ImU32 borderColor = Theme::ToU32(pinColor, 0.5f);
        dl->AddCircle(center, radius, borderColor, 0, 1.0f);

        // Flow pin indicator: small triangle/diamond inside
        if (IsFlowPin())
        {
            float triSize = radius * 0.5f;
            ImU32 triColor = Theme::ToU32(colors.Text_Inverse);
            if (Type == EPinType::Output)
            {
                // Right-pointing triangle
                dl->AddTriangleFilled(
                    ImVec2(center.x - triSize * 0.5f, center.y - triSize),
                    ImVec2(center.x - triSize * 0.5f, center.y + triSize),
                    ImVec2(center.x + triSize, center.y),
                    triColor
                );
            }
            else
            {
                // Left-pointing triangle
                dl->AddTriangleFilled(
                    ImVec2(center.x + triSize * 0.5f, center.y - triSize),
                    ImVec2(center.x + triSize * 0.5f, center.y + triSize),
                    ImVec2(center.x - triSize, center.y),
                    triColor
                );
            }
        }
    }

    void GraphPin::DrawPinHeader()
    {
		ImGui::SameLine(Type == EPinType::Input ? 0.0f : -ImGui::CalcTextSize(Name.c_str()).x - 4.0f);
		ImGui::Text(Name.c_str());
    }


}

