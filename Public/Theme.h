#pragma once
#include <imgui/imgui.h>
#include <string>
#include <memory>

namespace NodeEditor
{

// Forward declaration
class Theme;

/// Color palette for a theme (dark or light)
struct ThemeColors
{
	// Primary backgrounds
	ImVec4 BG_Primary      = ImVec4(0.09f, 0.09f, 0.11f, 1.00f);  // #17171C
	ImVec4 BG_Secondary    = ImVec4(0.13f, 0.13f, 0.15f, 1.00f);  // #212126
	ImVec4 BG_Tertiary     = ImVec4(0.17f, 0.17f, 0.20f, 1.00f);  // #2B2B33
	ImVec4 BG_Hover        = ImVec4(0.22f, 0.22f, 0.25f, 1.00f);  // #383840
	ImVec4 BG_Active       = ImVec4(0.27f, 0.27f, 0.30f, 1.00f);  // #44444D

	// Accent colors
	ImVec4 Accent_Primary  = ImVec4(0.20f, 0.55f, 0.95f, 1.00f);  // #338CF2 (Blue)
	ImVec4 Accent_Blue     = ImVec4(0.20f, 0.55f, 0.95f, 1.00f);  // #338CF2
	ImVec4 Accent_Green    = ImVec4(0.18f, 0.75f, 0.45f, 1.00f);  // #2EBF73
	ImVec4 Accent_Orange   = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);  // #F29926
	ImVec4 Accent_Red      = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);  // #E64D4D
	ImVec4 Accent_Purple   = ImVec4(0.65f, 0.45f, 0.90f, 1.00f);  // #A673E6
	ImVec4 Accent_Pink     = ImVec4(0.95f, 0.45f, 0.70f, 1.00f);  // #F273B3

	// Text
	ImVec4 Text_Primary    = ImVec4(0.95f, 0.95f, 0.96f, 1.00f);  // #F2F2F5
	ImVec4 Text_Secondary  = ImVec4(0.70f, 0.70f, 0.72f, 1.00f);  // #B3B3B8
	ImVec4 Text_Disabled   = ImVec4(0.45f, 0.45f, 0.48f, 1.00f);  // #73737A
	ImVec4 Text_Inverse    = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);  // #141419

	// Borders
	ImVec4 Border_Subtle   = ImVec4(0.20f, 0.20f, 0.23f, 1.00f);  // #33333A
	ImVec4 Border_Default  = ImVec4(0.28f, 0.28f, 0.31f, 1.00f);  // #47474F
	ImVec4 Border_Focus    = ImVec4(0.20f, 0.55f, 0.95f, 1.00f);  // Accent_Blue

	// Node type header colors
	ImVec4 Node_Event      = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);  // Orange
	ImVec4 Node_Action     = ImVec4(0.20f, 0.55f, 0.95f, 1.00f);  // Blue
	ImVec4 Node_Logic      = ImVec4(0.65f, 0.45f, 0.90f, 1.00f);  // Purple
	ImVec4 Node_Math       = ImVec4(0.18f, 0.75f, 0.45f, 1.00f);  // Green
	ImVec4 Node_Data       = ImVec4(0.95f, 0.45f, 0.70f, 1.00f);  // Pink
	ImVec4 Node_Flow       = ImVec4(0.50f, 0.50f, 0.55f, 1.00f);  // Gray
	ImVec4 Node_Custom     = ImVec4(0.60f, 0.70f, 0.80f, 1.00f);  // Light blue

	// Pin colors by type
	ImVec4 Pin_Flow        = ImVec4(0.60f, 0.60f, 0.65f, 1.00f);  // Gray
	ImVec4 Pin_Int         = ImVec4(0.00f, 0.67f, 1.00f, 1.00f);  // Blue
	ImVec4 Pin_Float       = ImVec4(0.16f, 0.78f, 0.47f, 1.00f);  // Green
	ImVec4 Pin_Bool        = ImVec4(0.86f, 0.24f, 0.24f, 1.00f);  // Red
	ImVec4 Pin_String      = ImVec4(0.86f, 0.31f, 0.78f, 1.00f);  // Pink
	ImVec4 Pin_Vector      = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);  // Orange
	ImVec4 Pin_Object      = ImVec4(0.65f, 0.45f, 0.90f, 1.00f);  // Purple
	ImVec4 Pin_Default     = ImVec4(0.08f, 0.86f, 0.82f, 1.00f);  // Teal

	// Connection colors
	ImVec4 Conn_Default    = ImVec4(0.45f, 0.55f, 0.70f, 0.90f);  // Muted blue
	ImVec4 Conn_Hovered    = ImVec4(0.20f, 0.55f, 0.95f, 1.00f);  // Accent_Blue
	ImVec4 Conn_Selected   = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);  // Accent_Orange
	ImVec4 Conn_Dragging   = ImVec4(0.95f, 0.95f, 0.96f, 0.70f);  // White semi-transparent
	ImVec4 Conn_Error      = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);  // Accent_Red

	// Graph background grid
	ImVec4 Grid_Minor      = ImVec4(1.00f, 1.00f, 1.00f, 0.02f);  // Very subtle
	ImVec4 Grid_Major      = ImVec4(1.00f, 1.00f, 1.00f, 0.05f);  // Slightly visible

	// Shadow
	ImVec4 Shadow_Color    = ImVec4(0.00f, 0.00f, 0.00f, 0.30f);

	// Selection glow
	ImVec4 Selection_Glow  = ImVec4(0.20f, 0.55f, 0.95f, 0.30f);  // Accent_Blue at 30%

	// Error state
	ImVec4 Error_BG        = ImVec4(0.30f, 0.10f, 0.10f, 1.00f);
	ImVec4 Error_Border    = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);

	// Disabled state opacity
	float Disabled_Opacity = 0.5f;

	// Create dark theme colors
	static ThemeColors Dark();

	// Create light theme colors
	static ThemeColors Light();
};

/// Theme singleton managing dark/light mode and ImGui styling
class Theme
{
public:
	enum class Mode
	{
		Dark,
		Light,
		System // Follow system preference (future)
	};

	// Singleton access
	static Theme& Get();

	// Non-copyable, non-movable
	Theme(const Theme&) = delete;
	Theme& operator=(const Theme&) = delete;
	Theme(Theme&&) = delete;
	Theme& operator=(Theme&&) = delete;

	// Initialize theme system (call once at app startup)
	void Initialize(const std::string& resourcesPath);

	// Apply current theme to ImGui style
	void ApplyToImGui();

	// Switch theme mode
	void SetMode(Mode mode);
	Mode GetMode() const { return m_Mode; }

	// Toggle between dark and light
	void ToggleMode();

	// Get current color palette
	const ThemeColors& GetColors() const { return m_Colors; }

	// Get font pointers
	ImFont* GetFontRegular() const { return m_FontRegular; }
	ImFont* GetFontMedium() const { return m_FontMedium; }
	ImFont* GetFontSemiBold() const { return m_FontSemiBold; }
	ImFont* GetFontBold() const { return m_FontBold; }
	ImFont* GetFontMono() const { return m_FontMono; }
	ImFont* GetFontIcons() const { return m_FontIcons; }

	// Font sizes
	static constexpr float FontSize_Small   = 11.0f;
	static constexpr float FontSize_Normal  = 13.0f;
	static constexpr float FontSize_Medium  = 14.0f;
	static constexpr float FontSize_Large   = 16.0f;
	static constexpr float FontSize_XLarge  = 20.0f;

	// Spacing constants
	static constexpr float Space_1 = 4.0f;
	static constexpr float Space_2 = 8.0f;
	static constexpr float Space_3 = 12.0f;
	static constexpr float Space_4 = 16.0f;
	static constexpr float Space_5 = 20.0f;
	static constexpr float Space_6 = 24.0f;
	static constexpr float Space_8 = 32.0f;
	static constexpr float Space_10 = 40.0f;
	static constexpr float Space_12 = 48.0f;
	static constexpr float Space_16 = 64.0f;

	// Border radius
	static constexpr float Radius_Small  = 4.0f;
	static constexpr float Radius_Medium = 6.0f;
	static constexpr float Radius_Large  = 8.0f;
	static constexpr float Radius_Full   = 9999.0f;

	// Shadow constants
	static constexpr ImVec2 Shadow_Offset_Small  = ImVec2(0, 1);
	static constexpr ImVec2 Shadow_Offset_Medium = ImVec2(0, 4);
	static constexpr ImVec2 Shadow_Offset_Large  = ImVec2(0, 8);
	static constexpr float Shadow_Blur_Small  = 3.0f;
	static constexpr float Shadow_Blur_Medium = 8.0f;
	static constexpr float Shadow_Blur_Large  = 16.0f;

	// Node dimensions
	static constexpr float Node_Min_Width      = 160.0f;
	static constexpr float Node_Max_Width      = 400.0f;
	static constexpr float Node_Header_Height  = 28.0f;
	static constexpr float Node_Pin_Height     = 24.0f;
	static constexpr float Node_Content_Padding = 12.0f;
	static constexpr float Node_Horiz_Padding  = 16.0f;
	static constexpr float Node_Vert_Spacing   = 4.0f;

	// Pin dimensions
	static constexpr float Pin_Radius          = 8.0f;
	static constexpr float Pin_Hover_Radius    = 10.0f;
	static constexpr float Pin_Connected_Radius = 9.0f;

	// Connection dimensions
	static constexpr float Conn_Width_Default  = 3.0f;
	static constexpr float Conn_Width_Hovered  = 4.0f;
	static constexpr float Conn_Width_Selected = 5.0f;
	static constexpr float Conn_Control_Offset = 50.0f; // * zoom
	static constexpr float Connection_FlowWidth = 3.0f;
	static constexpr float Connection_DataWidth = 2.0f;

	// Animation timing
	static constexpr float Anim_Fast    = 0.10f; // 100ms
	static constexpr float Anim_Normal  = 0.20f; // 200ms
	static constexpr float Anim_Slow    = 0.30f; // 300ms
	static constexpr float Anim_Bounce  = 0.40f; // 400ms

	// Helper: Convert ImVec4 to ImU32 with alpha
	static ImU32 ToU32(const ImVec4& color, float alpha = 1.0f);

	// Helper: Get pin color by type name
	ImVec4 GetPinColor(const std::string& pinType) const;

	// Helper: Get node header color by type name
	ImVec4 GetNodeHeaderColor(const std::string& nodeType) const;

	// Helper: Draw rounded rect with shadow
	void DrawShadowedRect(ImDrawList* dl, const ImVec2& a, const ImVec2& b, 
						  const ImVec4& bgColor, float rounding, 
						  const ImVec2& shadowOffset = Shadow_Offset_Medium,
						  float shadowBlur = Shadow_Blur_Medium) const;

private:
	Theme() = default;
	~Theme() = default;

	void LoadFonts(const std::string& resourcesPath);
	void UpdateColorsForMode();
	void ApplyImGuiStyle(ImGuiStyle& style);

	Mode m_Mode = Mode::Dark;
	ThemeColors m_Colors = ThemeColors::Dark();

	// Fonts
	ImFont* m_FontRegular   = nullptr;
	ImFont* m_FontMedium    = nullptr;
	ImFont* m_FontSemiBold  = nullptr;
	ImFont* m_FontBold      = nullptr;
	ImFont* m_FontMono      = nullptr;
	ImFont* m_FontIcons     = nullptr;

	std::string m_ResourcesPath;
};

} // namespace NodeEditor