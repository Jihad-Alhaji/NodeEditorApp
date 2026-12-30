# Node Editor App - UI Design Guide

## Design Philosophy

**Modern, Professional, Developer-Focused**

The Node Editor should feel like a first-class development tool - comparable to Unreal Engine's Blueprint editor, Shader Graph, or modern node-based tools like TouchDesigner, Houdini, or Blender's Geometry Nodes.

## Color System

### Dark Theme (Default)
```cpp
// Primary palette
const ImVec4 BG_PRIMARY      = ImVec4(0.09f, 0.09f, 0.11f, 1.00f);  // #17171C
const ImVec4 BG_SECONDARY    = ImVec4(0.13f, 0.13f, 0.15f, 1.00f);  // #212126
const ImVec4 BG_TERTIARY     = ImVec4(0.17f, 0.17f, 0.20f, 1.00f);  // #2B2B33
const ImVec4 BG_HOVER        = ImVec4(0.22f, 0.22f, 0.25f, 1.00f);  // #383840
const ImVec4 BG_ACTIVE       = ImVec4(0.27f, 0.27f, 0.30f, 1.00f);  // #44444D

// Accent colors
const ImVec4 ACCENT_BLUE     = ImVec4(0.20f, 0.55f, 0.95f, 1.00f);  // #338CF2
const ImVec4 ACCENT_GREEN    = ImVec4(0.18f, 0.75f, 0.45f, 1.00f);  // #2EBF73
const ImVec4 ACCENT_ORANGE   = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);  // #F29926
const ImVec4 ACCENT_RED      = ImVec4(0.90f, 0.30f, 0.30f, 1.00f);  // #E64D4D
const ImVec4 ACCENT_PURPLE   = ImVec4(0.65f, 0.45f, 0.90f, 1.00f);  // #A673E6
const ImVec4 ACCENT_PINK     = ImVec4(0.95f, 0.45f, 0.70f, 1.00f);  // #F273B3

// Text
const ImVec4 TEXT_PRIMARY    = ImVec4(0.95f, 0.95f, 0.96f, 1.00f);  // #F2F2F5
const ImVec4 TEXT_SECONDARY  = ImVec4(0.70f, 0.70f, 0.72f, 1.00f);  // #B3B3B8
const ImVec4 TEXT_DISABLED   = ImVec4(0.45f, 0.45f, 0.48f, 1.00f);  // #73737A
const ImVec4 TEXT_INVERSE    = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);  // #141419

// Borders
const ImVec4 BORDER_SUBTLE   = ImVec4(0.20f, 0.20f, 0.23f, 1.00f);  // #33333A
const ImVec4 BORDER_DEFAULT  = ImVec4(0.28f, 0.28f, 0.31f, 1.00f);  // #47474F
const ImVec4 BORDER_FOCUS    = ACCENT_BLUE;

// Node type colors (for headers)
const ImVec4 NODE_EVENT      = ACCENT_ORANGE;    // Start, Event nodes
const ImVec4 NODE_ACTION     = ACCENT_BLUE;      // Print, Debug, Execute
const ImVec4 NODE_LOGIC      = ACCENT_PURPLE;    // Branch, Compare, Boolean
const ImVec4 NODE_MATH       = ACCENT_GREEN;     // Add, Multiply, Math
const ImVec4 NODE_DATA       = ACCENT_PINK;      // Variables, Get/Set
const ImVec4 NODE_FLOW       = ImVec4(0.50f, 0.50f, 0.55f, 1.00f); // Sequence, Loop
const ImVec4 NODE_CUSTOM     = ImVec4(0.60f, 0.70f, 0.80f, 1.00f); // User nodes
```

### Light Theme
```cpp
const ImVec4 BG_PRIMARY      = ImVec4(0.98f, 0.98f, 0.99f, 1.00f);  // #FAFAFC
const ImVec4 BG_SECONDARY    = ImVec4(0.93f, 0.93f, 0.95f, 1.00f);  // #EEEEF2
const ImVec4 BG_TERTIARY     = ImVec4(0.88f, 0.88f, 0.91f, 1.00f);  // #E1E1E8
const ImVec4 BG_HOVER        = ImVec4(0.82f, 0.82f, 0.86f, 1.00f);  // #D1D1DB
const ImVec4 BG_ACTIVE       = ImVec4(0.76f, 0.76f, 0.81f, 1.00f);  // #C2C2CF

const ImVec4 TEXT_PRIMARY    = ImVec4(0.12f, 0.12f, 0.14f, 1.00f);  // #1F1F23
const ImVec4 TEXT_SECONDARY  = ImVec4(0.35f, 0.35f, 0.38f, 1.00f);  // #595961
const ImVec4 TEXT_DISABLED   = ImVec4(0.55f, 0.55f, 0.58f, 1.00f);  // #8C8C94

const ImVec4 BORDER_SUBTLE   = ImVec4(0.85f, 0.85f, 0.88f, 1.00f);  // #D9D9E1
const ImVec4 BORDER_DEFAULT  = ImVec4(0.75f, 0.75f, 0.79f, 1.00f);  // #BFBFCB
```

## Typography

### Font Stack
```cpp
// Primary: Inter (modern, readable, great for code)
// Fallback: System UI, -apple-system, BlinkMacSystemFont, Segoe UI, Roboto

// Sizes
const float FONT_SIZE_SMALL   = 11.0f;  // Pin labels, tooltips
const float FONT_SIZE_NORMAL  = 13.0f;  // Node titles, body text
const float FONT_SIZE_MEDIUM  = 14.0f;  // Headers, panel titles
const float FONT_SIZE_LARGE   = 16.0f;  // Graph title, major headers
const float FONT_SIZE_XLARGE  = 20.0f;  // Splash, empty state

// Weights
const int FONT_WEIGHT_REGULAR = 400;
const int FONT_WEIGHT_MEDIUM  = 500;
const int FONT_WEIGHT_SEMIBOLD = 600;
const int FONT_WEIGHT_BOLD    = 700;
```

### Font Loading
```cpp
void LoadFonts(ImGuiIO& io) {
	io.Fonts->Clear();

	// Base font
	ImFontConfig config;
	config.OversampleH = 2;
	config.OversampleV = 2;
	config.RasterizerMultiply = 1.2f;

	ImFont* mainFont = io.Fonts->AddFontFromFileTTF(
		"Resources/Fonts/Inter-Regular.ttf", 
		FONT_SIZE_NORMAL, 
		&config
	);

	// Bold for headers
	ImFont* boldFont = io.Fonts->AddFontFromFileTTF(
		"Resources/Fonts/Inter-SemiBold.ttf", 
		FONT_SIZE_NORMAL, 
		&config
	);

	// Monospace for code/values
	ImFont* monoFont = io.Fonts->AddFontFromFileTTF(
		"Resources/Fonts/JetBrainsMono-Regular.ttf", 
		FONT_SIZE_SMALL, 
		&config
	);

	io.FontDefault = mainFont;

	// Merge icons (FontAwesome or custom)
	static const ImWchar icons_ranges[] = { 0xf000, 0xf3ff, 0 };
	ImFontConfig icons_config;
	icons_config.MergeMode = true;
	icons_config.PixelSnapH = true;
	io.Fonts->AddFontFromFileTTF(
		"Resources/Fonts/FontAwesome6-Regular.otf", 
		FONT_SIZE_NORMAL, 
		&icons_config, 
		icons_ranges
	);
}
```

## Spacing System

```cpp
// Base unit: 4px
const float SPACE_1 = 4.0f;   // 4px
const float SPACE_2 = 8.0f;   // 8px
const float SPACE_3 = 12.0f;  // 12px
const float SPACE_4 = 16.0f;  // 16px
const float SPACE_5 = 20.0f;  // 20px
const float SPACE_6 = 24.0f;  // 24px
const float SPACE_8 = 32.0f;  // 32px
const float SPACE_10 = 40.0f; // 40px
const float SPACE_12 = 48.0f; // 48px
const float SPACE_16 = 64.0f; // 64px

// Border radius
const float RADIUS_SMALL  = 4.0f;
const float RADIUS_MEDIUM = 6.0f;
const float RADIUS_LARGE  = 8.0f;
const float RADIUS_FULL   = 9999.0f;

// Shadows
const ImVec2 SHADOW_OFFSET_SMALL = ImVec2(0, 1);
const ImVec2 SHADOW_OFFSET_MEDIUM = ImVec2(0, 4);
const ImVec2 SHADOW_OFFSET_LARGE = ImVec2(0, 8);
const float SHADOW_BLUR_SMALL = 3.0f;
const float SHADOW_BLUR_MEDIUM = 8.0f;
const float SHADOW_BLUR_LARGE = 16.0f;
const ImVec4 SHADOW_COLOR = ImVec4(0, 0, 0, 0.3f);
```

## Node Design

### Node Anatomy
```
┌─────────────────────────────────────┐
│  ▼  Node Title          [×] [⛶] [─] │  ← Header (28px)
│  ─────────────────────────────────  │  ← Divider
│  ● Input Pin    Pin Name    Value ▼ │  ← Input row
│  ● Input Pin    Pin Name    Value ▼ │
│                                     │  ← Content area
│  [ Custom Widget Content ]          │
│                                     │
│  ─────────────────────────────────  │  ← Divider
│  Pin Name    Value ▼    ● Output Pin│  ← Output row
│  Pin Name    Value ▼    ● Output Pin│
└─────────────────────────────────────┘
```

### Node Dimensions
```cpp
const float NODE_MIN_WIDTH     = 160.0f;
const float NODE_MAX_WIDTH     = 400.0f;
const float NODE_HEADER_HEIGHT = 28.0f;
const float NODE_PIN_HEIGHT    = 24.0f;
const float NODE_CONTENT_PADDING = 12.0f;
const float NODE_HORIZONTAL_PADDING = 16.0f;
const float NODE_VERTICAL_SPACING = 4.0f;
```

### Node States
```cpp
// Default
NodeBackground = BG_SECONDARY
NodeBorder = BORDER_SUBTLE
HeaderBackground = BG_TERTIARY

// Hovered (any part)
HeaderBackground = BG_HOVER
Border = BORDER_DEFAULT

// Selected
Border = BORDER_FOCUS (2px)
Glow effect: AddRect with ACCENT_BLUE at 0.3 alpha, radius + 4px

// Executing (debug)
HeaderBackground = NODE_EVENT (pulsing)
Border = NODE_EVENT

// Error
Border = ACCENT_RED
HeaderBackground = ImVec4(0.3f, 0.1f, 0.1f, 1.0f)

// Disabled
Opacity = 0.5
Text = TEXT_DISABLED
```

### Pin Design
```cpp
const float PIN_RADIUS = 8.0f;
const float PIN_HOVER_RADIUS = 10.0f;
const float PIN_CONNECTED_RADIUS = 9.0f;

// Pin colors by type
PinFlow     = ImVec4(0.60f, 0.60f, 0.65f, 1.00f);  // Gray
PinInt      = ImVec4(0.00f, 0.67f, 1.00f, 1.00f);  // Blue
PinFloat    = ImVec4(0.16f, 0.78f, 0.47f, 1.00f);  // Green
PinBool     = ImVec4(0.86f, 0.24f, 0.24f, 1.00f);  // Red
PinString   = ImVec4(0.86f, 0.31f, 0.78f, 1.00f);  // Pink
PinVector   = ImVec4(0.95f, 0.60f, 0.15f, 1.00f);  // Orange
PinObject   = ImVec4(0.65f, 0.45f, 0.90f, 1.00f);  // Purple
PinDefault  = ImVec4(0.08f, 0.86f, 0.82f, 1.00f);  // Teal

// Pin states
// Default: Solid circle with type color
// Hovered: Ring + glow (PinColor at 0.4 alpha, radius + 3px)
// Connected: Filled + inner dot (white, 3px)
// Dragging: Trail line from pin to mouse
```

### Connection Design
```cpp
// Bezier curve with control points
// Control point offset: 50px * zoom (horizontal)

// States
ConnectionDefault   = ImVec4(0.45f, 0.55f, 0.70f, 0.90f);  // Muted blue
ConnectionHovered   = ACCENT_BLUE;                          // Full brightness
ConnectionSelected  = ACCENT_ORANGE;                        // Highlight
ConnectionDragging  = ImVec4(0.95f, 0.95f, 0.96f, 0.70f);  // White semi-transparent
ConnectionError     = ACCENT_RED;                           // Invalid connection

// Width
const float CONN_WIDTH_DEFAULT = 3.0f;
const float CONN_WIDTH_HOVERED = 4.0f;
const float CONN_WIDTH_SELECTED = 5.0f;

// Flow connections (animated)
// Pulse animation: dash offset animates along curve
// Speed: 1 cycle per second
```

## Graph View

### Background Grid
```cpp
// Major grid: 100px * zoom
// Minor grid: 20px * zoom
// Colors
GridMinor = ImVec4(1.0f, 1.0f, 1.0f, 0.02f);  // Very subtle
GridMajor = ImVec4(1.0f, 1.0f, 1.0f, 0.05f);  // Slightly visible

// Alternative: Subtle texture pattern
// Use 64x64 repeating texture with noise
```

### Mini-map
```cpp
// Position: Bottom-right corner
// Size: 200x150px
// Shows: All nodes as colored rectangles, viewport as white rectangle
// Interaction: Click to pan, drag viewport rect
```

### Viewport Controls
```cpp
// Zoom: Ctrl + Mouse Wheel (0.5x to 2.0x)
// Pan: Middle Mouse Drag / Space + Left Mouse Drag
// Zoom to Fit: F key
// Zoom to Selection: Shift+F
// Reset View: Home key
```

## Panels

### Properties Panel (VB_Details)
```cpp
// Layout
PanelWidth = 300px (resizable, min 240px, max 500px)
HeaderHeight = 40px
SectionSpacing = SPACE_4
ItemSpacing = SPACE_2

// Sections
// 1. Node Header (title, type, icon)
// 2. Node Properties (custom per node)
// 3. Pin Values (editable for input pins)
// 4. Node Info (ID, position, stats)

// Property widgets per type
// String: InputText with label
// Int: DragInt with step 1
// Float: DragFloat with step 0.01
// Bool: Checkbox
// Enum: Combo
// Vector: 2/3/4 DragFloat inline
// Color: ColorEdit3/4
// Curve: Custom curve editor
```

### Toolbar
```cpp
// Top of graph view
// Height: 36px
// Items (left to right):
// - Graph type selector (dropdown)
// - File: New, Open, Save, Save As
// - Edit: Undo, Redo, Cut, Copy, Paste, Delete
// - View: Zoom controls, Mini-map toggle, Grid toggle
// - Execute: Play, Stop, Step, Breakpoint toggle
// - Search: Ctrl+P node search
// - Settings: Theme, Preferences
```

### Context Menus
```cpp
// Graph background right-click
// - Add Node (searchable, categorized)
// - Paste (Ctrl+V)
// - Select All (Ctrl+A)
// - View: Zoom to Fit, Reset View
// - Graph Settings

// Node right-click
// - Cut (Ctrl+X), Copy (Ctrl+C), Paste (Ctrl+V)
// - Duplicate (Ctrl+D)
// - Delete (Del)
// - Disable/Enable
// - Add Comment
// - Collapse/Expand
// - Properties (focus properties panel)

// Pin right-click
// - Disconnect
// - Disconnect All
// - Promote to Variable
// - Rename
```

## Animations

### Timing
```cpp
const float ANIM_FAST    = 0.10f;  // 100ms - hover, focus
const float ANIM_NORMAL  = 0.20f;  // 200ms - panel expand, node select
const float ANIM_SLOW    = 0.30f;  // 300ms - panel slide, zoom
const float ANIM_BOUNCE  = 0.40f;  // 400ms - spring effects

// Easing
// EaseOutCubic: Standard for most transitions
// EaseOutBack: For playful elements (node creation)
// EaseInOutCubic: For panel slides
```

### Key Animations
```cpp
// Node creation: Scale 0.8 → 1.0 with EaseOutBack (200ms)
// Node deletion: Scale 1.0 → 0.8 + fade with EaseInCubic (150ms)
// Connection draw: Dash offset animation (continuous)
// Panel slide: Transform X with EaseInOutCubic (250ms)
// Tooltip: Fade + scale 0.95 → 1.0 (100ms)
// Hover glow: Pulse on pins (2s cycle)
// Execution highlight: Pulse node border (500ms per step)
```

## Icons

### Icon System
Use FontAwesome 6 or custom SVG icons rendered via ImGui:

```cpp
// Common icons
ICON_PLAY          = "\uf04b"   // Execute
ICON_PAUSE         = "\uf04c"   // Pause
ICON_STOP          = "\uf04d"   // Stop
ICON_STEP          = "\uf051"   // Step
ICON_BREAKPOINT    = "\uf111"   // Breakpoint (circle)
ICON_SEARCH        = "\uf002"   // Search
ICON_PLUS          = "\uf067"   // Add node
ICON_TRASH         = "\uf1f8"   // Delete
ICON_COPY          = "\uf0c5"   // Copy
ICON_PASTE         = "\uf0ea"   // Paste
ICON_DUPLICATE     = "\uf24d"   // Duplicate
ICON_UNDO          = "\uf0e2"   // Undo
ICON_REDO          = "\uf01e"   // Redo
ICON_SETTINGS      = "\uf013"   // Settings
ICON_EYE           = "\uf06e"   // Toggle visibility
ICON_GRID          = "\uf00a"   // Grid
ICON_MINIMAP       = "\uf217"   // Mini-map
ICON_FOLDER        = "\uf07b"   // File
ICON_SAVE          = "\uf0c7"   // Save
ICON_CODE          = "\uf121"   // Code/Script
ICON_VARIABLE      = "\uf6c2"   // Variable
ICON_FUNCTION      = "\uf013"   // Function
ICON_BRANCH        = "\uf126"   // Branch
ICON_LOOP          = "\uf01e"   // Loop
ICON_MATH          = "\uf1ec"   // Math
ICON_LOGIC         = "\uf132"   // Logic
```

## Responsive Behavior

### Breakpoints
```cpp
// Graph view adapts to available space
// Min graph width: 400px (shows mini-map collapsed)
// Min properties width: 240px
// If total width < 800px: Auto-hide properties, show on node select
```

### High DPI
```cpp
// Scale all sizes by ImGui::GetIO().FontGlobalScale
// Use ImVec2 for all positions/sizes (already DPI-aware in ImGui)
// Icons: Use font-based icons (scale with text)
// Textures: Provide @2x, @3x variants or use SDF
```

## Accessibility

### Color Blind Safe
- Never rely on color alone for state
- Use shape + color (e.g., filled vs outline pins)
- Provide pattern/texture alternatives for connections
- Test with deuteranopia, protanopia, tritanopia simulators

### Keyboard Navigation
- Tab: Cycle focusable elements
- Arrow keys: Navigate nodes in graph
- Enter/Space: Activate focused element
- Escape: Cancel drag, close menus, deselect
- Shortcuts: Document all in help menu

### Screen Reader
- ImGui doesn't support screen readers natively
- Provide alternative text-based representation
- Export graph as text/JSON for external tools

## Implementation Checklist

### Phase 1: Core Theme
- [ ] Create `Theme.h/.cpp` with color constants
- [ ] Implement `Theme::ApplyToImGui()` 
- [ ] Add theme switching (dark/light/custom)
- [ ] Load custom fonts (Inter, JetBrains Mono)
- [ ] Apply to all existing widgets

### Phase 2: Node Styling
- [ ] Redesign `GraphNode::Draw()` with new layout
- [ ] Style pins with type colors
- [ ] Add node state visual feedback
- [ ] Implement connection styling
- [ ] Add selection glow effect

### Phase 3: Graph View
- [ ] Redesign background grid
- [ ] Add mini-map widget
- [ ] Improve viewport controls
- [ ] Add zoom/pan indicators

### Phase 4: Panels
- [ ] Build properties panel (VB_Details)
- [ ] Create toolbar widget
- [ ] Redesign context menus
- [ ] Add search/filter in node menu

### Phase 5: Polish
- [ ] Add animations (node create/delete, panel slide)
- [ ] Implement keyboard shortcuts
- [ ] Add tooltips everywhere
- [ ] Polish drag-drop visual feedback
- [ ] Test high DPI, color blind modes

## Resources Needed

### Fonts (add to Resources/Fonts/)
- Inter-Regular.ttf
- Inter-Medium.ttf
- Inter-SemiBold.ttf
- Inter-Bold.ttf
- JetBrainsMono-Regular.ttf
- FontAwesome6-Regular.otf

### Textures (add to Resources/Textures/)
- grid_pattern.png (64x64, subtle noise)
- node_shadow.png (for drop shadows)
- connection_flow.png (animated dash texture)

### Icons
- Use FontAwesome 6 Free (font-based, no texture needed)
- Or create custom SVG icon set