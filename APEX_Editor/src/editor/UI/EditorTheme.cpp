#include "editor/UI/EditorTheme.h"

#include <imgui.h>

void EditorUITheme::ApplyGlassyDark() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    style.WindowRounding    = 6.0f;
    style.ChildRounding     = 6.0f;
    style.FrameRounding     = 4.0f;
    style.PopupRounding     = 6.0f;
    style.ScrollbarRounding = 6.0f;
    style.GrabRounding      = 4.0f;
    style.WindowBorderSize  = 1.0f;
    style.PopupBorderSize   = 1.0f;
    style.FrameBorderSize   = 0.0f;
   style.WindowPadding     = ImVec2(10.0f, 7.0f);
    style.FramePadding      = ImVec2(9.0f, 5.0f);
    style.ItemSpacing       = ImVec2(6.0f, 5.0f);
    style.ItemInnerSpacing  = ImVec2(5.0f, 4.0f);

    colors[ImGuiCol_WindowBg]         = ImVec4(0.07f, 0.08f, 0.11f, 0.76f);
    colors[ImGuiCol_ChildBg]          = ImVec4(0.08f, 0.09f, 0.13f, 0.65f);
    colors[ImGuiCol_PopupBg]          = ImVec4(0.08f, 0.09f, 0.12f, 0.88f);
    colors[ImGuiCol_MenuBarBg]        = ImVec4(0.06f, 0.07f, 0.10f, 0.80f);
    colors[ImGuiCol_Border]           = ImVec4(1.00f, 1.00f, 1.00f, 0.12f);

    colors[ImGuiCol_FrameBg]          = ImVec4(0.14f, 0.16f, 0.22f, 0.65f);
    colors[ImGuiCol_FrameBgHovered]   = ImVec4(0.20f, 0.24f, 0.34f, 0.80f);
    colors[ImGuiCol_FrameBgActive]    = ImVec4(0.26f, 0.32f, 0.46f, 0.92f);

    colors[ImGuiCol_Button]           = ImVec4(0.13f, 0.15f, 0.21f, 0.62f);
    colors[ImGuiCol_ButtonHovered]    = ImVec4(0.24f, 0.35f, 0.54f, 0.84f);
    colors[ImGuiCol_ButtonActive]     = ImVec4(0.30f, 0.47f, 0.75f, 0.95f);

    colors[ImGuiCol_Header]           = ImVec4(0.22f, 0.32f, 0.48f, 0.55f);
    colors[ImGuiCol_HeaderHovered]    = ImVec4(0.28f, 0.42f, 0.64f, 0.75f);
    colors[ImGuiCol_HeaderActive]     = ImVec4(0.32f, 0.50f, 0.78f, 0.90f);

    colors[ImGuiCol_Separator]        = ImVec4(1.00f, 1.00f, 1.00f, 0.12f);
    colors[ImGuiCol_Text]             = ImVec4(0.93f, 0.95f, 0.98f, 1.00f);
    colors[ImGuiCol_TextDisabled]     = ImVec4(0.56f, 0.60f, 0.68f, 1.00f);
}