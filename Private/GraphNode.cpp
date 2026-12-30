#include "GraphNode.h"
#include "GraphView.h"
#include "GraphPin.h"
#include "Theme.h"
#include <ArcLog/LogSystem.h>
#include <set>
#include <algorithm>

namespace NodeEditor
{
    GraphNode::GraphNode(const std::string& title)
        : Widget("GraphNode"), Title(title)
    {
        Size = NodeSize;
        bTickAllowed = false;
        VB_InPins = std::make_shared<UI_VerticalBox>();
        VB_InPins->SetAlignment(EAlign::Left, EAlign::Center);
        VB_InPins->SetAutoSize(true);
        AddChild(VB_InPins);

        VB_OutPins = std::make_shared<UI_VerticalBox>();
        VB_OutPins->SetAlignment(EAlign::Right, EAlign::Center);
        VB_OutPins->SetAutoSize(true);
        AddChild(VB_OutPins);

        // Animation state
        m_CreationAnim = 1.0f;
        m_DeletionAnim = 0.0f;
        m_HoverAnim = 0.0f;
        m_SelectedAnim = 0.0f;
    }

    void GraphNode::UpdateLayout(const Rect& ParentRect)
    {
        GraphView* view = GetGraph();
        if (!view) return;

        // compute screen position and set Position so UpdateLayout makes AbsoluteRect correct
        ImVec2 screen = view->GraphToScreen(GraphPos);

        // Position is relative to parent (GraphView's AbsoluteRect.Min). We'll set Position accordingly
        Position = screen - ParentRect.Min;
        Size = NodeSize * view->GetZoom();

        AbsoluteRect.Min = screen;
        AbsoluteRect.Max = screen + Size;

        // Propagate to children
        for (auto& Child : Children)
        {
            if (Child->IsVisible())
                Child->UpdateLayout(AbsoluteRect);
        }
    }

    GraphView* GraphNode::GetGraph() const
    {
        return dynamic_cast<GraphView*>(Parent);
    }

    void GraphNode::AddPin(std::shared_ptr<GraphPin> pin)
    {
        if (!pin)
            return;
        pin->ParentNode = shared_from_this();
        if (pin->Type == EPinType::Input)
        {
            VB_InPins->AddChild(pin);
            pin->PinId = static_cast<uint32_t>(Inputs.size());
            Inputs.emplace_back(std::move(pin));
        }
        else
        {
            VB_OutPins->AddChild(pin);
            pin->PinId = static_cast<uint32_t>(Outputs.size());
            Outputs.emplace_back(std::move(pin));
        }
    }
    
    void GraphNode::Tick(double DeltaTime)
    {
        const float dt = static_cast<float>(DeltaTime);
        const auto& theme = Theme::Get();

        // Creation animation: 0.8 -> 1.0 with ease-out-back
        if (m_CreationAnim < 1.0f)
        {
            m_CreationAnim = std::min(1.0f, m_CreationAnim + dt / Theme::Anim_Normal);
            // Ease-out-back
            float t = m_CreationAnim;
            float c1 = 1.70158f;
            float c3 = c1 + 1.0f;
            m_CreationAnim = 1.0f + c3 * std::pow(t - 1.0f, 3) + c1 * std::pow(t - 1.0f, 2);
            m_CreationAnim = std::clamp(m_CreationAnim, 0.0f, 1.0f);
        }

        // Deletion animation: 1.0 -> 0.8 + fade
        if (m_PendingDeletion)
        {
            m_DeletionAnim = std::min(1.0f, m_DeletionAnim + dt / (Theme::Anim_Fast * 0.75f));
            if (m_DeletionAnim >= 1.0f && m_DeletionCallback)
            {
                m_DeletionCallback();
                m_DeletionCallback = nullptr;
                m_PendingDeletion = false;
            }
        }

        // Hover animation
        float hoverTarget = bHovered ? 1.0f : 0.0f;
        m_HoverAnim += (hoverTarget - m_HoverAnim) * std::min(1.0f, dt * 10.0f);

        // Selected animation
        float selectedTarget = bFocused ? 1.0f : 0.0f;
        m_SelectedAnim += (selectedTarget - m_SelectedAnim) * std::min(1.0f, dt * 8.0f);

        // Executing pulse animation
        if (bIsExecuting)
        {
            m_ExecutingAnim += dt * 4.0f; // 2 cycles per second
            if (m_ExecutingAnim > 2.0f * 3.14159f)
                m_ExecutingAnim -= 2.0f * 3.14159f;
        }
        else
        {
            m_ExecutingAnim = 0.0f;
        }

        Widget::Tick(DeltaTime);
    }

    void GraphNode::Draw()
    {
        if (m_PendingDeletion && m_DeletionAnim >= 1.0f)
            return; // Wait for callback

        ImGui::PushID(this);

        ImDrawList* dl = ImGui::GetWindowDrawList();
        const auto& theme = Theme::Get();
        const auto& colors = theme.GetColors();

        ImVec2 a = AbsoluteRect.Min;
        ImVec2 b = AbsoluteRect.Max;

        // Apply creation animation scale
        float animScale = m_CreationAnim;
        if (m_PendingDeletion)
        {
            animScale = 1.0f - m_DeletionAnim * 0.2f; // 1.0 -> 0.8
        }

        ImVec2 center = (a + b) * 0.5f;
        ImVec2 size = (b - a) * animScale;
        a = center - size * 0.5f;
        b = center + size * 0.5f;

        // Apply deletion fade
        float alpha = 1.0f;
        if (m_PendingDeletion)
        {
            alpha = 1.0f - m_DeletionAnim;
        }
        if (bIsDisabled)
        {
            alpha *= colors.Disabled_Opacity;
        }

        // Hit test area (slightly larger for pins)
        ImVec2 hitA = a;
        ImVec2 hitB = b;
        hitA.x -= 8;
        hitB.x += 8;

        ImGui::SetCursorScreenPos(hitA);
        ImGui::SetNextItemAllowOverlap();
        ImGui::InvisibleButton("btn", hitB - hitA);
        if (ImGui::BeginPopupContextItem("NodeCtxMenu"))
        {
            DrawContextMenu();
            ImGui::EndPopup();
        }

        // Determine colors based on state
        ImVec4 bgColor = colors.BG_Secondary;
        ImVec4 headerColor = theme.GetNodeHeaderColor(TypeKey);
        ImVec4 borderColor = colors.Border_Subtle;
        float borderWidth = 1.0f;

        if (bHasError)
        {
            bgColor = colors.Error_BG;
            borderColor = colors.Error_Border;
            borderWidth = 2.0f;
        }
        else if (bIsExecuting)
        {
            // Pulsing header for executing nodes
            float pulse = (std::sin(m_ExecutingAnim) + 1.0f) * 0.5f;
            headerColor = ImVec4(
                headerColor.x * (1.0f - pulse * 0.3f) + colors.Node_Event.x * pulse * 0.3f,
                headerColor.y * (1.0f - pulse * 0.3f) + colors.Node_Event.y * pulse * 0.3f,
                headerColor.z * (1.0f - pulse * 0.3f) + colors.Node_Event.z * pulse * 0.3f,
                headerColor.w
            );
            borderColor = colors.Node_Event;
            borderWidth = 2.0f;
        }
        else if (bFocused)
        {
            borderColor = colors.Border_Focus;
            borderWidth = 2.0f;
        }
        else if (m_HoverAnim > 0.0f)
        {
            // Subtle hover effect on border
            borderColor = ImVec4(
                colors.Border_Subtle.x + (colors.Border_Default.x - colors.Border_Subtle.x) * m_HoverAnim,
                colors.Border_Subtle.y + (colors.Border_Default.y - colors.Border_Subtle.y) * m_HoverAnim,
                colors.Border_Subtle.z + (colors.Border_Default.z - colors.Border_Subtle.z) * m_HoverAnim,
                colors.Border_Subtle.w
            );
            borderWidth = 1.0f + m_HoverAnim * 0.5f;
        }

        // Header background color
        ImVec4 headerBgColor = colors.BG_Tertiary;
        if (m_HoverAnim > 0.0f)
        {
            headerBgColor = ImVec4(
                colors.BG_Tertiary.x + (colors.BG_Hover.x - colors.BG_Tertiary.x) * m_HoverAnim,
                colors.BG_Tertiary.y + (colors.BG_Hover.y - colors.BG_Tertiary.y) * m_HoverAnim,
                colors.BG_Tertiary.z + (colors.BG_Hover.z - colors.BG_Tertiary.z) * m_HoverAnim,
                colors.BG_Tertiary.w
            );
        }

        // Draw node background with shadow
        theme.DrawShadowedRect(dl, a, b, bgColor, Theme::Radius_Medium);

        // Draw border
        dl->AddRect(a, b, Theme::ToU32(borderColor, alpha), Theme::Radius_Medium, 0, borderWidth);

        // Draw header background
        ImVec2 headerB = ImVec2(b.x, a.y + Theme::Node_Header_Height);
        dl->AddRectFilled(a, headerB, Theme::ToU32(headerBgColor, alpha), Theme::Radius_Medium, ImDrawFlags_RoundCornersTop);

        // Draw header accent bar (left side)
        float accentWidth = 4.0f;
        dl->AddRectFilled(
            ImVec2(a.x, a.y),
            ImVec2(a.x + accentWidth, headerB.y),
            Theme::ToU32(headerColor, alpha),
            Theme::Radius_Medium, ImDrawFlags_RoundCornersTopLeft
        );

        // Draw title
        ImFont* titleFont = theme.GetFontSemiBold();
        if (titleFont)
        {
            ImGui::PushFont(titleFont);
        }
        ImVec2 titlePos = ImVec2(a.x + accentWidth + Theme::Space_2, a.y + (Theme::Node_Header_Height - titleFont->FontSize) * 0.5f);
        dl->AddText(titleFont, titleFont->FontSize, titlePos, Theme::ToU32(colors.Text_Primary, alpha), Title.c_str());
        if (titleFont)
        {
            ImGui::PopFont();
        }

        // Draw error indicator
        if (bHasError)
        {
            ImVec2 errPos = ImVec2(b.x - Theme::Node_Header_Height, a.y + 2.0f);
            dl->AddCircleFilled(errPos, 6.0f, Theme::ToU32(colors.Accent_Red, alpha));
            // Error icon (exclamation)
            dl->AddText(titleFont, titleFont->FontSize * 0.8f, ImVec2(errPos.x - 2.0f, errPos.y - 5.0f), Theme::ToU32(colors.Text_Inverse, alpha), "!");
        }

        // Draw executing indicator
        if (bIsExecuting)
        {
            ImVec2 execPos = ImVec2(b.x - Theme::Node_Header_Height, a.y + 2.0f);
            float pulse = (std::sin(m_ExecutingAnim) + 1.0f) * 0.5f;
            dl->AddCircleFilled(execPos, 6.0f + pulse * 3.0f, Theme::ToU32(colors.Node_Event, alpha * (0.5f + pulse * 0.5f)));
        }

        // Draw selection glow
        if (m_SelectedAnim > 0.0f)
        {
            float glowAlpha = m_SelectedAnim * 0.3f;
            ImVec2 glowA = ImVec2(a.x - 4, a.y - 4);
            ImVec2 glowB = ImVec2(b.x + 4, b.y + 4);
            dl->AddRect(glowA, glowB, Theme::ToU32(colors.Selection_Glow, glowAlpha), Theme::Radius_Medium + 4, 0, 2.0f + m_SelectedAnim * 2.0f);
        }

        // Draw contents (custom widget content between pins)
        DrawContents();

        // Draw children (pins)
        Widget::Draw();

        ImGui::PopID();
    }

    void GraphNode::DrawContextMenu()
    {
        if (ImGui::Selectable("Delete"))
        {
            DeleteNode();
        }
        if (ImGui::Selectable("Dublicate"))
        {
            DublicateNode();
        }
        if (ImGui::Selectable("Disconnect"))
        {
            DisconnectAll();
        }
    }

    void GraphNode::DisconnectAll()
    {
        auto g = GetGraph();
        for (auto& pin : Inputs) {
            pin->DisconnectAll();
        }
        for (auto& pin : Outputs) {
            pin->DisconnectAll();
        }
    }

    void GraphNode::DeleteNode()
    {
        GetGraph()->RemoveNode(NodeId);
    }

    void GraphNode::DublicateNode()
    {
        ArcWarning("node dublications still in development")
    }

    nlohmann::json GraphNode::SaveProperties() const
    {
        return nlohmann::json::object();
    }


    bool GraphNode::LoadProperties(const nlohmann::json& value, std::string& diagnostic)
    {
        if (!value.is_object() || !value.empty())
        {
            diagnostic = "unsupported node properties";
            return false;
        }
        return true;
    }

    nlohmann::json GraphNode::SavePins() const
    {
		nlohmann::json inPins = nlohmann::json::object();
        for (const auto& p : Inputs)
        {
			inPins[p->PinKey] = p->SaveProperties();
        }
		nlohmann::json outPins = nlohmann::json::object();
		for (const auto& p : Outputs)
		{
			outPins[p->PinKey] = p->SaveProperties();
		}

        return nlohmann::json({
            {"inputs", inPins},
            {"outputs", outPins}
        });
    }

    bool GraphNode::LoadPins(const nlohmann::json& value, std::string& diagnostic)
    {
        auto fail = [&diagnostic](const std::string& message)
        {
            diagnostic = message;
            return false;
        };

        if (!value.is_object())
            return fail("pins: expected object");

        for (const char* direction : { "inputs", "outputs" })
        {
            if (!value.contains(direction) || !value[direction].is_object())
                return fail(std::string("pins.") + direction + ": expected object");
        }

        auto loadDirection = [&value, &diagnostic](  const std::vector<std::shared_ptr<GraphPin>>& pins,  const char* direction)
        {
			bool result = true;
            for (const auto& pin : pins)
            {
                std::string pinDiagnostic;
                if (!value[direction].contains(pin->PinKey))
                {
                    diagnostic = std::string("pins.") + direction + "." +
                        pin->PinKey + ": pin not found in archive";
                    result = false;
                    continue;
                }
                if (!pin->LoadProperties(value[direction].at(pin->PinKey), pinDiagnostic))
                {
                    diagnostic = std::string("pins.") + direction + "." +
                        pin->PinKey + ": " + pinDiagnostic;
                    result = false;
                }
            }

            return result;
        };

        if (!loadDirection(Inputs, "inputs") || !loadDirection(Outputs, "outputs"))
        {
			ArcWarning("Failed to load pin properties for node " + Title + ": " + diagnostic);
            return false;
        }

        diagnostic.clear();
        return true;
    }


    bool GraphNode::OnMouseClick(WidgetEvent& e)
    {
        // left click: start node drag if clicked in header area
        if (e.Key == ImGuiMouseButton_Left)
        {
            auto gv = GetGraph();
            const auto& r = AbsoluteRect;
            // header region heuristic: top 22 px
            if (e.MousePos.y >= r.Min.y && e.MousePos.y <= r.Min.y + 22.0f)
            {
              //start drag
                gv->BeginDragNode(shared_from_this());
                return true;
            }

            return true;
        }
        return false;
    }

    bool GraphNode::OnMouseRelease(WidgetEvent& e)
    {
        return false;
    }

    bool GraphNode::OnMouseMove(WidgetEvent& e)
    {
        return false;
    }
    bool GraphNode::OnFocusGained(WidgetEvent& Even)
    {
        auto g = GetGraph();
        if (!g)
        {
            return false;
        }
        g->SetFocusedNode(shared_from_this());
        return true;
    }

    bool GraphNode::OnFocusLost(WidgetEvent& Even)
    {
        return false;
    }

    bool GraphNode::OnMouseEnter(WidgetEvent& e)
    {
        return false;
    }

    bool GraphNode::OnMouseLeave(WidgetEvent& e)
    {
        return false;
    }

    void GraphNode::StartCreationAnimation()
    {
        m_CreationAnim = 0.8f; // Start at 0.8, will animate to 1.0 in Tick()
    }

    void GraphNode::StartDeletionAnimation(std::function<void()> onComplete)
    {
        m_PendingDeletion = true;
        m_DeletionAnim = 0.0f;
        m_DeletionCallback = std::move(onComplete);
    }


}
