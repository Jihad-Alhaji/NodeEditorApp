#include "Theme.h"
#include <imgui/imgui.h>
#include <algorithm>
#include <cmath>

namespace NodeEditor
{

// ThemeColors static methods
ThemeColors ThemeColors::Dark()
{
	return ThemeColors(); // Default constructor already has dark values
}

ThemeColors ThemeColors::Light()
{
	ThemeColors c;
	// Primary backgrounds
	c.BG_Primary      = ImVec4(0.98f, 0.98f, 0.99f, 1.00f);  // #FAFAFC
	c.BG_Secondary    = ImVec4(0.93f, 0.93f, 0.95f, 1.00f);  // #EEEEF2
	c.BG_Tertiary     = ImVec4(0.88f, 0.88f, 0.91f, 1.00f);  // #E1E1E8
	c.BG_Hover        = ImVec4(0.82f, 0.82f, 0.86f, 1.00f);  // #D1D1DB
	c.BG_Active       = ImVec4(0.76f, 0.76f, 0.81f, 1.00f);  // #C2C2CF

	// Accent colors (same as dark for brand consistency)
	c.Accent_Blue     = ImVec4(0.20f, 0.55f, 0.95f, 1.00f);  // #338CF2
	c.Accent_Green    = ImVec4(0.18f, 0.75f, 0.45f, 1.00f);  // #2EBF73
	c.Accent_Orange   = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);  // #F29926
	c.Accent_Red      = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);  // #E64D4D
	c.Accent_Purple   = ImVec4(0.65f, 0.45f, 0.90f, 1.00f);  // #A673E6
	c.Accent_Pink     = ImVec4(0.95f, 0.45f, 0.70f, 1.00f);  // #F273B3

	// Text
	c.Text_Primary    = ImVec4(0.12f, 0.12f, 0.14f, 1.00f);  // #1F1F23
	c.Text_Secondary  = ImVec4(0.35f, 0.35f, 0.38f, 1.00f);  // #595961
	c.Text_Disabled   = ImVec4(0.55f, 0.55f, 0.58f, 1.00f);  // #8C8C94
	c.Text_Inverse    = ImVec4(0.98f, 0.98f, 0.99f, 1.00f);  // #FAFAFC

	// Borders
	c.Border_Subtle   = ImVec4(0.85f, 0.85f, 0.88f, 1.00f);  // #D9D9E1
	c.Border_Default  = ImVec4(0.75f, 0.75f, 0.79f, 1.00f);  // #BFBFCB
	c.Border_Focus    = c.Accent_Blue;

	// Node type header colors (same as dark)
	c.Node_Event      = c.Accent_Orange;
	c.Node_Action     = c.Accent_Blue;
	c.Node_Logic      = c.Accent_Purple;
	c.Node_Math       = c.Accent_Green;
	c.Node_Data       = c.Accent_Pink;
	c.Node_Flow       = ImVec4(0.50f, 0.50f, 0.55f, 1.00f);
	c.Node_Custom     = ImVec4(0.60f, 0.70f, 0.80f, 1.00f);

	// Pin colors (same as dark)
	c.Pin_Flow        = ImVec4(0.60f, 0.60f, 0.65f, 1.00f);
	c.Pin_Int         = ImVec4(0.00f, 0.67f, 1.00f, 1.00f);
	c.Pin_Float       = ImVec4(0.16f, 0.78f, 0.47f, 1.00f);
	c.Pin_Bool        = ImVec4(0.86f, 0.24f, 0.24f, 1.00f);
	c.Pin_String      = ImVec4(0.86f, 0.31f, 0.78f, 1.00f);
	c.Pin_Vector      = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);
	c.Pin_Object      = ImVec4(0.65f, 0.45f, 0.90f, 1.00f);
	c.Pin_Default     = ImVec4(0.08f, 0.86f, 0.82f, 1.00f);

	// Connection colors
	c.Conn_Default    = ImVec4(0.45f, 0.55f, 0.70f, 0.90f);
	c.Conn_Hovered    = c.Accent_Blue;
	c.Conn_Selected   = c.Accent_Orange;
	c.Conn_Dragging   = ImVec4(0.20f, 0.20f, 0.25f, 0.70f);  // Dark semi-transparent
	c.Conn_Error      = c.Accent_Red;

	// Graph background grid
	c.Grid_Minor      = ImVec4(0.00f, 0.00f, 0.00f, 0.03f);  // Very subtle dark
	c.Grid_Major      = ImVec4(0.00f, 0.00f, 0.00f, 0.08f);  // Slightly visible

	// Shadow
	c.Shadow_Color    = ImVec4(0.00f, 0.00f, 0.00f, 0.15f);  // Lighter shadow for light theme

	// Selection glow
	c.Selection_Glow  = ImVec4(0.20f, 0.55f, 0.95f, 0.25f);

	// Error state
	c.Error_BG        = ImVec4(1.00f, 0.90f, 0.90f, 1.00f);
	c.Error_Border    = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);

	// Disabled state opacity
	c.Disabled_Opacity = 0.5f;

	return c;
}

// Theme singleton implementation
Theme& Theme::Get()
{
	static Theme instance;
	return instance;
}

void Theme::Initialize(const std::string& resourcesPath)
{
	m_ResourcesPath = resourcesPath;
	LoadFonts(resourcesPath);
	UpdateColorsForMode();
	ApplyToImGui();
}

void Theme::LoadFonts(const std::string& resourcesPath)
{
	ImGuiIO& io = ImGui::GetIO();
	ImFontAtlas* atlas = io.Fonts;
	atlas->Clear();

	ImFontConfig config;
	config.OversampleH = 2;
	config.OversampleV = 2;
	config.RasterizerMultiply = 1.2f;

	std::string fontsDir = resourcesPath + "Fonts/";

	// Load Inter font family
	m_FontRegular  = atlas->AddFontFromFileTTF((fontsDir + "Inter-Regular.ttf").c_str(), FontSize_Normal, &config);
	m_FontMedium   = atlas->AddFontFromFileTTF((fontsDir + "Inter-Medium.ttf").c_str(), FontSize_Normal, &config);
	m_FontSemiBold = atlas->AddFontFromFileTTF((fontsDir + "Inter-SemiBold.ttf").c_str(), FontSize_Normal, &config);
	m_FontBold     = atlas->AddFontFromFileTTF((fontsDir + "Inter-Bold.ttf").c_str(), FontSize_Normal, &config);

	// Load JetBrains Mono for code/values
	m_FontMono = atlas->AddFontFromFileTTF((fontsDir + "JetBrainsMono-Regular.ttf").c_str(), FontSize_Small, &config);

	// Merge FontAwesome icons
	static const ImWchar icons_ranges[] = { 0xf000, 0xf3ff, 0 };
	ImFontConfig icons_config;
	icons_config.MergeMode = true;
	icons_config.PixelSnapH = true;
	icons_config.OversampleH = 2;
	icons_config.OversampleV = 2;
	m_FontIcons = atlas->AddFontFromFileTTF((fontsDir + "FontAwesome6-Regular.otf").c_str(), FontSize_Normal, &icons_config, icons_ranges);

	// Fallback to default font if custom fonts fail to load
	if (!m_FontRegular) m_FontRegular = io.Fonts->Fonts.empty() ? nullptr : io.Fonts->Fonts[0];
	if (!m_FontMedium) m_FontMedium = m_FontRegular;
	if (!m_FontSemiBold) m_FontSemiBold = m_FontRegular;
	if (!m_FontBold) m_FontBold = m_FontRegular;
	if (!m_FontMono) m_FontMono = m_FontRegular;
	if (!m_FontIcons) m_FontIcons = m_FontRegular;

	io.FontDefault = m_FontRegular;
	atlas->Build();
}

void Theme::UpdateColorsForMode()
{
	if (m_Mode == Mode::Light)
		m_Colors = ThemeColors::Light();
	else
		m_Colors = ThemeColors::Dark();
}

void Theme::ApplyImGuiStyle(ImGuiStyle& style)
{
	const auto& c = m_Colors;

	// Window
	style.WindowPadding = ImVec2(Space_3, Space_3);
	style.WindowRounding = Radius_Medium;
	style.WindowBorderSize = 1.0f;
	style.WindowTitleAlign = ImVec2(0.5f, 0.5f);

	// Child
	style.ChildRounding = Radius_Small;
	style.ChildBorderSize = 1.0f;

	// Popup
	style.PopupRounding = Radius_Medium;
	style.PopupBorderSize = 1.0f;

	// Frame
	style.FramePadding = ImVec2(Space_2, Space_1);
	style.FrameRounding = Radius_Small;
	style.FrameBorderSize = 1.0f;

	// Item
	style.ItemSpacing = ImVec2(Space_2, Space_2);
	style.ItemInnerSpacing = ImVec2(Space_1, Space_1);

	// Indent
	style.IndentSpacing = Space_4;

	// Scrollbar
	style.ScrollbarSize = 12.0f;
	style.ScrollbarRounding = Radius_Full;

	// Grab
	style.GrabMinSize = 12.0f;
	style.GrabRounding = Radius_Full;

	// Tab
	style.TabRounding = Radius_Small;
	style.TabBorderSize = 1.0f;

	// Colors
	ImVec4* colors = style.Colors;

	// Text
	colors[ImGuiCol_Text] = c.Text_Primary;
	colors[ImGuiCol_TextDisabled] = c.Text_Disabled;

	// Window
	colors[ImGuiCol_WindowBg] = c.BG_Primary;
	colors[ImGuiCol_ChildBg] = c.BG_Secondary;
	colors[ImGuiCol_PopupBg] = c.BG_Tertiary;

	// Borders
	colors[ImGuiCol_Border] = c.Border_Default;
	colors[ImGuiCol_BorderShadow] = ImVec4(0, 0, 0, 0);

	// Frame
	colors[ImGuiCol_FrameBg] = c.BG_Secondary;
	colors[ImGuiCol_FrameBgHovered] = c.BG_Hover;
	colors[ImGuiCol_FrameBgActive] = c.BG_Active;

	// Title
	colors[ImGuiCol_TitleBg] = c.BG_Tertiary;
	colors[ImGuiCol_TitleBgActive] = c.BG_Tertiary;
	colors[ImGuiCol_TitleBgCollapsed] = c.BG_Secondary;

	// Menu
	colors[ImGuiCol_MenuBarBg] = c.BG_Secondary;

	// Scrollbar
	colors[ImGuiCol_ScrollbarBg] = c.BG_Primary;
	colors[ImGuiCol_ScrollbarGrab] = c.BG_Tertiary;
	colors[ImGuiCol_ScrollbarGrabHovered] = c.BG_Hover;
	colors[ImGuiCol_ScrollbarGrabActive] = c.BG_Active;

	// Check/Slider
	colors[ImGuiCol_CheckMark] = c.Accent_Blue;
	colors[ImGuiCol_SliderGrab] = c.Accent_Blue;
	colors[ImGuiCol_SliderGrabActive] = c.Accent_Blue;

	// Button
	colors[ImGuiCol_Button] = c.BG_Tertiary;
	colors[ImGuiCol_ButtonHovered] = c.BG_Hover;
	colors[ImGuiCol_ButtonActive] = c.BG_Active;

	// Header
	colors[ImGuiCol_Header] = c.BG_Tertiary;
	colors[ImGuiCol_HeaderHovered] = c.BG_Hover;
	colors[ImGuiCol_HeaderActive] = c.BG_Active;

	// Separator
	colors[ImGuiCol_Separator] = c.Border_Subtle;
	colors[ImGuiCol_SeparatorHovered] = c.Border_Default;
	colors[ImGuiCol_SeparatorActive] = c.Border_Focus;

	// Resize grip
	colors[ImGuiCol_ResizeGrip] = c.BG_Tertiary;
	colors[ImGuiCol_ResizeGripHovered] = c.BG_Hover;
	colors[ImGuiCol_ResizeGripActive] = c.BG_Active;

	// Tab
	colors[ImGuiCol_Tab] = c.BG_Tertiary;
	colors[ImGuiCol_TabHovered] = c.BG_Hover;
	colors[ImGuiCol_TabActive] = c.Accent_Blue;
	colors[ImGuiCol_TabUnfocused] = c.BG_Secondary;
	colors[ImGuiCol_TabUnfocusedActive] = c.BG_Tertiary;

	// Plot
	colors[ImGuiCol_PlotLines] = c.Accent_Blue;
	colors[ImGuiCol_PlotLinesHovered] = c.Accent_Orange;
	colors[ImGuiCol_PlotHistogram] = c.Accent_Green;
	colors[ImGuiCol_PlotHistogramHovered] = c.Accent_Orange;

	// Table
	colors[ImGuiCol_TableHeaderBg] = c.BG_Tertiary;
	colors[ImGuiCol_TableBorderStrong] = c.Border_Default;
	colors[ImGuiCol_TableBorderLight] = c.Border_Subtle;
	colors[ImGuiCol_TableRowBg] = c.BG_Primary;
	colors[ImGuiCol_TableRowBgAlt] = c.BG_Secondary;

	// Text link
	colors[ImGuiCol_TextLink] = c.Accent_Blue;

	// Tree
	// colors[ImGuiCol_TreeLines] = c.Border_Subtle; // Not available in this ImGui version

	// Input
	// colors[ImGuiCol_InputTextCursor] = c.Accent_Blue; // Not available in this ImGui version

	// Drag drop
	colors[ImGuiCol_DragDropTarget] = c.Accent_Blue;

	// Nav
	colors[ImGuiCol_NavHighlight] = c.Accent_Blue;
	colors[ImGuiCol_NavWindowingHighlight] = c.Accent_Blue;
	colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0, 0, 0, 0.5f);
	colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0, 0, 0, 0.6f);
}

void Theme::ApplyToImGui()
{
	ImGuiStyle& style = ImGui::GetStyle();
	ApplyImGuiStyle(style);
}

void Theme::SetMode(Mode mode)
{
	if (m_Mode != mode)
	{
		m_Mode = mode;
		UpdateColorsForMode();
		ApplyToImGui();
	}
}

void Theme::ToggleMode()
{
	SetMode(m_Mode == Mode::Dark ? Mode::Light : Mode::Dark);
}

ImU32 Theme::ToU32(const ImVec4& color, float alpha)
{
	ImVec4 c = color;
	c.w *= alpha;
	return ImGui::ColorConvertFloat4ToU32(c);
}

ImVec4 Theme::GetPinColor(const std::string& pinType) const
{
	std::string lower = pinType;
	std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

	if (lower.find("flow") != std::string::npos) return m_Colors.Pin_Flow;
	if (lower.find("int") != std::string::npos || lower.find("integer") != std::string::npos) return m_Colors.Pin_Int;
	if (lower.find("float") != std::string::npos || lower.find("double") != std::string::npos) return m_Colors.Pin_Float;
	if (lower.find("bool") != std::string::npos) return m_Colors.Pin_Bool;
	if (lower.find("string") != std::string::npos || lower.find("text") != std::string::npos) return m_Colors.Pin_String;
	if (lower.find("vector") != std::string::npos || lower.find("vec") != std::string::npos) return m_Colors.Pin_Vector;
	if (lower.find("object") != std::string::npos || lower.find("class") != std::string::npos) return m_Colors.Pin_Object;

	return m_Colors.Pin_Default;
}

ImVec4 Theme::GetNodeHeaderColor(const std::string& nodeType) const
{
	std::string lower = nodeType;
	std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

	if (lower.find("start") != std::string::npos || lower.find("event") != std::string::npos || lower.find("trigger") != std::string::npos)
		return m_Colors.Node_Event;
	if (lower.find("print") != std::string::npos || lower.find("action") != std::string::npos || lower.find("execute") != std::string::npos || lower.find("debug") != std::string::npos)
		return m_Colors.Node_Action;
	if (lower.find("branch") != std::string::npos || lower.find("compare") != std::string::npos || lower.find("logic") != std::string::npos || lower.find("bool") != std::string::npos)
		return m_Colors.Node_Logic;
	if (lower.find("add") != std::string::npos || lower.find("math") != std::string::npos || lower.find("mul") != std::string::npos || lower.find("div") != std::string::npos || lower.find("sub") != std::string::npos)
		return m_Colors.Node_Math;
	if (lower.find("variable") != std::string::npos || lower.find("get") != std::string::npos || lower.find("set") != std::string::npos || lower.find("data") != std::string::npos)
		return m_Colors.Node_Data;
	if (lower.find("sequence") != std::string::npos || lower.find("loop") != std::string::npos || lower.find("flow") != std::string::npos)
		return m_Colors.Node_Flow;

	return m_Colors.Node_Custom;
}

void Theme::DrawShadowedRect(ImDrawList* dl, const ImVec2& a, const ImVec2& b,
							 const ImVec4& bgColor, float rounding,
							 const ImVec2& shadowOffset, float shadowBlur) const
{
	// Draw shadow (multiple layers for softness)
	ImU32 shadowColor = ToU32(m_Colors.Shadow_Color, 0.3f);
	for (int i = 0; i < 3; ++i)
	{
		float offset = shadowOffset.y * (i + 1) * 0.5f;
		float blur = shadowBlur * (i + 1) * 0.4f;
		float alpha = 0.15f / (i + 1);
		ImU32 layerColor = ToU32(m_Colors.Shadow_Color, alpha);
		dl->AddRectFilled(
			ImVec2(a.x + shadowOffset.x, a.y + offset),
			ImVec2(b.x + shadowOffset.x, b.y + offset),
			layerColor, rounding + blur * 0.1f
		);
	}

	// Draw background
	dl->AddRectFilled(a, b, ToU32(bgColor), rounding);
}

} // namespace NodeEditor