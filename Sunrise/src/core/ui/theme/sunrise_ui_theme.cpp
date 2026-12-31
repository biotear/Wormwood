#include "sunrise_ui_theme.h"

#include <algorithm>
#include <imgui.h>

#include "../scaling/dpi/ui_dpi_scaling.h"

namespace sunrise::core::ui::theme {
namespace {

/** 8-pixel rounding softens the main surface without wasting panel space. */
constexpr float kWindowRounding = 8.0F;
/** 6-pixel rounding keeps controls distinct from the main surface. */
constexpr float kControlRounding = 6.0F;
/** 1-pixel borders stay clear at common display scales. */
constexpr float kBorderWidth = 1.0F;
/** Controls use color contrast instead of a second inner border. */
constexpr float kNoFrameBorderWidth = 0.0F;
/** 12 by 10 padding leaves room around dense settings controls. */
constexpr ImVec2 kWindowPadding{12.0F, 10.0F};
/** 10 by 6 spacing keeps settings easy to scan. */
constexpr ImVec2 kItemSpacing{10.0F, 6.0F};
/** 7 by 4 padding gives navigation and settings controls one shared spacing. */
constexpr ImVec2 kFramePadding{7.0F, 4.0F};

/** Starlight ice-white stays crisp against deep celestial indigo panels. */
constexpr ImVec4 kText{0.81F, 0.90F, 1.00F, 1.0F};
/** Muted slate-blue marks inactive, dimmed, or explanatory text. */
constexpr ImVec4 kMutedText{0.47F, 0.56F, 0.70F, 1.0F};
/** Void midnight navy forms the main window canvas. */
constexpr ImVec4 kWindow{0.035F, 0.055F, 0.102F, 0.98F};
/** Deep nebula indigo separates child panels and popups from the canvas. */
constexpr ImVec4 kPanel{0.078F, 0.129F, 0.220F, 1.0F};
/** Slate-blue control tone marks passive buttons, frames, and scroll thumbs. */
constexpr ImVec4 kControl{0.135F, 0.215F, 0.345F, 1.0F};
/** Lighter celestial slate gives a restrained pointer response. */
constexpr ImVec4 kControlHovered{0.195F, 0.300F, 0.460F, 1.0F};
/** Amber-gold starlight identifies selection, checkmarks, and active accents. */
constexpr ImVec4 kAccent{0.957F, 0.694F, 0.259F, 1.0F};
/** Brighter flare gold keeps hovered active controls distinct. */
constexpr ImVec4 kAccentHovered{1.000F, 0.810F, 0.430F, 1.0F};
/** Ember-rust from the lower-right glow preserves text contrast on press. */
constexpr ImVec4 kAccentActive{0.851F, 0.357F, 0.149F, 1.0F};
/** Mid-tone celestial slate separates regions without harsh outlines. */
constexpr ImVec4 kBorder{0.169F, 0.271F, 0.420F, 1.0F};
/** Translucent gold-amber selection keeps highlighted text legible. */
constexpr ImVec4 kSelection{0.957F, 0.694F, 0.259F, 0.26F};
/** Unselected tabs sit between the panel and passive controls. */
constexpr ImVec4 kTab{0.098F, 0.157F, 0.263F, 1.0F};
/** Selected tabs blend into the active surface below them. */
constexpr ImVec4 kTabSelected{0.155F, 0.245F, 0.390F, 1.0F};
/** Table headers step slightly above the underlying panel. */
constexpr ImVec4 kTableHeader{0.120F, 0.195F, 0.325F, 1.0F};
/** Soft starlight tint separates alternating rows across wide tables. */
constexpr ImVec4 kTableRowAlt{0.81F, 0.90F, 1.00F, 0.035F};
/** Subtle rose-flare tint for secondary highlights/links if needed. */
constexpr ImVec4 kRoseFlare{0.788F, 0.478F, 0.545F, 1.0F};
/** A zero-alpha shadow turns off the unused second window edge. */
constexpr ImVec4 kTransparent{};

} // namespace

/** Applies the celestial Freas-inspired colors and DPI-scaled sizes. */
void apply() noexcept {
    const float fontSizeBase = ImGui::GetStyle().FontSizeBase;
    ImGuiStyle style{};
    ImGui::StyleColorsDark(&style);
    style.WindowPadding = kWindowPadding;
    style.FramePadding = kFramePadding;
    style.ItemSpacing = kItemSpacing;
    style.WindowRounding = kWindowRounding;
    style.ChildRounding = kControlRounding;
    style.PopupRounding = kControlRounding;
    style.FrameRounding = kControlRounding;
    style.GrabRounding = kControlRounding;
    style.ScrollbarRounding = kControlRounding;
    style.WindowBorderSize = kBorderWidth;
    style.ChildBorderSize = kBorderWidth;
    style.PopupBorderSize = kBorderWidth;
    style.FrameBorderSize = kNoFrameBorderWidth;

    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = kText;
    colors[ImGuiCol_TextDisabled] = kMutedText;
    colors[ImGuiCol_WindowBg] = kWindow;
    colors[ImGuiCol_ChildBg] = kPanel;
    colors[ImGuiCol_PopupBg] = kPanel;
    colors[ImGuiCol_Border] = kBorder;
    colors[ImGuiCol_BorderShadow] = kTransparent;
    colors[ImGuiCol_FrameBg] = kControl;
    colors[ImGuiCol_FrameBgHovered] = kControlHovered;
    colors[ImGuiCol_FrameBgActive] = kAccentActive;
    colors[ImGuiCol_TitleBg] = kWindow;
    colors[ImGuiCol_TitleBgActive] = kWindow;
    colors[ImGuiCol_TitleBgCollapsed] = kWindow;
    colors[ImGuiCol_ScrollbarBg] = kPanel;
    colors[ImGuiCol_ScrollbarGrab] = kControl;
    colors[ImGuiCol_ScrollbarGrabHovered] = kControlHovered;
    colors[ImGuiCol_ScrollbarGrabActive] = kAccentActive;
    colors[ImGuiCol_CheckMark] = kAccent;
    colors[ImGuiCol_SliderGrab] = kAccent;
    colors[ImGuiCol_SliderGrabActive] = kAccentHovered;
    colors[ImGuiCol_Button] = kControl;
    colors[ImGuiCol_ButtonHovered] = kControlHovered;
    colors[ImGuiCol_ButtonActive] = kAccentActive;
    colors[ImGuiCol_Header] = kSelection;
    colors[ImGuiCol_HeaderHovered] = kControlHovered;
    colors[ImGuiCol_HeaderActive] = kAccentActive;
    colors[ImGuiCol_Separator] = kBorder;
    colors[ImGuiCol_SeparatorHovered] = kAccent;
    colors[ImGuiCol_SeparatorActive] = kAccentHovered;
    colors[ImGuiCol_ResizeGrip] = kSelection;
    colors[ImGuiCol_ResizeGripHovered] = kAccent;
    colors[ImGuiCol_ResizeGripActive] = kAccentHovered;
    colors[ImGuiCol_TextSelectedBg] = kSelection;
    colors[ImGuiCol_NavCursor] = kAccent;
    colors[ImGuiCol_Tab] = kTab;
    colors[ImGuiCol_TabHovered] = kControlHovered;
    colors[ImGuiCol_TabSelected] = kTabSelected;
    colors[ImGuiCol_TabSelectedOverline] = kAccent;
    colors[ImGuiCol_TabDimmed] = kPanel;
    colors[ImGuiCol_TabDimmedSelected] = kControl;
    colors[ImGuiCol_TabDimmedSelectedOverline] = kBorder;
    colors[ImGuiCol_TableHeaderBg] = kTableHeader;
    colors[ImGuiCol_TableBorderStrong] = kBorder;
    colors[ImGuiCol_TableBorderLight] = kBorder;
    colors[ImGuiCol_TableRowBg] = kTransparent;
    colors[ImGuiCol_TableRowBgAlt] = kTableRowAlt;
    colors[ImGuiCol_TextLink] = kRoseFlare;
    colors[ImGuiCol_TreeLines] = kBorder;
    colors[ImGuiCol_DragDropTarget] = kAccent;

    // Scaling a fresh default style stops repeated monitor changes from building up error.
    const float scale = scaling::dpi::current();
    style.ScaleAllSizes(scale);
    // ScaleAllSizes truncates this one to a whole number, so any factor below 1 zeroes it and the
    // cursor draws with no area. Held at 1 instead, which is the size it is authored at.
    style.MouseCursorScale = (std::max)(1.0F, style.MouseCursorScale);
    style.FontSizeBase = fontSizeBase;
    style.FontScaleMain = scale;
    ImGui::GetStyle() = style;
}

} // namespace sunrise::core::ui::theme