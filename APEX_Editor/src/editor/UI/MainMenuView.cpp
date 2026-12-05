#include "editor/UI/MainMenuView.h"

#include <algorithm>
#include <imgui.h>

constexpr float IM_PI = 3.14159265358979323846f; //was just lazy to include imgui_internal

static const char* DebugModeLabel(ViewportDebugMode mode) {
    switch (mode) {
        case ViewportDebugMode::LIT:            return "Lit";
        case ViewportDebugMode::ALBEDO_ONLY:    return "Albedo Only";
        case ViewportDebugMode::NORMALS_ONLY:   return "Normals Only";
        case ViewportDebugMode::ROUGHNESS_ONLY: return "Roughness Only";
        case ViewportDebugMode::METALLIC_ONLY:  return "Metallic Only";
        default:                                return "Lit";
    }
}

static void DrawGizmoIconGlyph(ImDrawList* dl, ImVec2 center, float radius, EditorGizmoTool tool) {
    ImU32 fg = IM_COL32(225, 235, 250, 245);
    switch (tool) {
        case EditorGizmoTool::SELECT: {
            float r = radius * 0.56f;
            dl->AddCircle(center, r, fg, 24, 1.8f);
            dl->AddLine(ImVec2(center.x - r * 1.35f, center.y), ImVec2(center.x + r * 1.35f, center.y), fg, 1.6f);
            dl->AddLine(ImVec2(center.x, center.y - r * 1.35f), ImVec2(center.x, center.y + r * 1.35f), fg, 1.6f);
            break;
        }
        case EditorGizmoTool::TRANSLATE: {
            float len = radius * 0.65f;
            ImU32 colY = IM_COL32(95, 220, 115, 255); // Green Y (up)
            ImU32 colX = IM_COL32(235, 90, 90, 255);  // Red X (right)
            ImU32 colZ = IM_COL32(105, 165, 255, 255); // Blue Z (down-left)

            // Y arrow (up)
            dl->AddLine(center, ImVec2(center.x, center.y - len), colY, 2.0f);
            dl->AddTriangleFilled(
                ImVec2(center.x, center.y - len - 4.0f),
                ImVec2(center.x - 3.5f, center.y - len + 2.5f),
                ImVec2(center.x + 3.5f, center.y - len + 2.5f),
                colY
            );

            // X arrow (right)
            dl->AddLine(center, ImVec2(center.x + len, center.y + len * 0.25f), colX, 2.0f);
            dl->AddTriangleFilled(
                ImVec2(center.x + len + 4.0f, center.y + len * 0.25f),
                ImVec2(center.x + len - 2.5f, center.y + len * 0.25f - 3.5f),
                ImVec2(center.x + len - 2.5f, center.y + len * 0.25f + 3.5f),
                colX
            );

            // Z arrow (down-left)
            ImVec2 zTip(center.x - len * 0.75f, center.y + len * 0.72f);
            dl->AddLine(center, zTip, colZ, 2.0f);
            dl->AddCircleFilled(zTip, 2.6f, colZ);
            break;
        }
        case EditorGizmoTool::ROTATE: {
            float r = radius * 0.58f;
            ImU32 ringCol = IM_COL32(95, 175, 255, 245);
            dl->PathArcTo(center, r, IM_PI * 0.15f, IM_PI * 1.85f, 28);
            dl->PathStroke(ringCol, 0, 2.0f);
            // Arrowhead on ring
            float tipAngle = IM_PI * 1.85f;
            ImVec2 tip(center.x + std::cos(tipAngle) * r, center.y + std::sin(tipAngle) * r);
            dl->AddTriangleFilled(
                ImVec2(tip.x + 3.5f, tip.y - 2.0f),
                ImVec2(tip.x - 2.5f, tip.y - 4.0f),
                ImVec2(tip.x - 1.5f, tip.y + 3.0f),
                ringCol
            );
            break;
        }
        case EditorGizmoTool::SCALE: {
            float outer = radius * 0.56f;
            float inner = radius * 0.30f;
            dl->AddRect(
                ImVec2(center.x - outer, center.y - outer),
                ImVec2(center.x + outer * 0.55f, center.y + outer * 0.55f),
                fg, 2.0f, 0, 1.7f
            );
            dl->AddRect(
                ImVec2(center.x - inner * 0.35f, center.y - inner * 0.35f),
                ImVec2(center.x + outer * 0.95f, center.y + outer * 0.95f),
                IM_COL32(125, 195, 255, 240), 2.0f, 0, 1.7f
            );
            break;
        }
    }
}

void MainMenuBarView::Draw(
    Scene& scene,
    const glm::vec3& cameraFront,
    MainMenuBarController& controller,
    const MainMenuBarActions& actions
) {
    float menuHeight = 0.0f;

    // Slim glassy top menu bar with all your existing menus and text
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f, 5.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f, 4.0f));

    bool menuOpened = ImGui::BeginMainMenuBar();
    if (menuOpened) {
        menuHeight = ImGui::GetWindowSize().y;

        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene")) {
                if (actions.onNewScene) actions.onNewScene();
            }
            if (ImGui::MenuItem("Open Project...", "Ctrl+O")) {
                if (actions.onOpenProject) actions.onOpenProject();
            }
            if (ImGui::MenuItem("Save Project", "Ctrl+S")) {
                if (actions.onSaveProject) actions.onSaveProject();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Esc")) {
                if (actions.onExit) actions.onExit();
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Mode")) {
            bool isPlay = (scene.mode == EngineMode::PLAY);
            ImGui::TextColored(
                isPlay ? ImVec4(0.35f, 0.92f, 0.55f, 1.0f) : ImVec4(0.45f, 0.74f, 1.0f, 1.0f),
                "Active Mode: %s",
                isPlay ? "PLAY" : "EDIT"
            );
            ImGui::Separator();
            ImGui::TextDisabled("Toggle Mode: Tab (keyboard only)");
            ImGui::TextDisabled("Camera Look/Fly: RMB + WASD");
            ImGui::TextDisabled("Zoom (Edit): Mouse Wheel");
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
            ImGui::TextDisabled("Shading Mode");
            const ViewportDebugMode modes[] = {
                ViewportDebugMode::LIT,
                ViewportDebugMode::ALBEDO_ONLY,
                ViewportDebugMode::NORMALS_ONLY,
                ViewportDebugMode::ROUGHNESS_ONLY,
                ViewportDebugMode::METALLIC_ONLY
            };
            for (ViewportDebugMode m : modes) {
                if (ImGui::MenuItem(DebugModeLabel(m), nullptr, scene.debugView == m)) {
                    controller.SetDebugMode(scene, m);
                }
            }

            ImGui::Separator();
            ImGui::TextDisabled("Snap View Direction");
            if (ImGui::MenuItem("+X")) controller.SnapCameraToAxis(glm::vec3( 1.0f,  0.0f,  0.0f), actions);
            if (ImGui::MenuItem("-X")) controller.SnapCameraToAxis(glm::vec3(-1.0f,  0.0f,  0.0f), actions);
            if (ImGui::MenuItem("+Y")) controller.SnapCameraToAxis(glm::vec3( 0.0f,  1.0f,  0.0f), actions);
            if (ImGui::MenuItem("-Y")) controller.SnapCameraToAxis(glm::vec3( 0.0f, -1.0f,  0.0f), actions);
            if (ImGui::MenuItem("+Z")) controller.SnapCameraToAxis(glm::vec3( 0.0f,  0.0f,  1.0f), actions);
            if (ImGui::MenuItem("-Z")) controller.SnapCameraToAxis(glm::vec3( 0.0f,  0.0f, -1.0f), actions);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Tools")) {
            auto toolItem = [&](const char* label, EditorGizmoTool tool) {
                if (ImGui::MenuItem(label, nullptr, controller.activeTool == tool)) {
                    controller.SetTool(tool);
                }
            };
            toolItem("Select", EditorGizmoTool::SELECT);
            toolItem("Translate", EditorGizmoTool::TRANSLATE);
            toolItem("Rotate", EditorGizmoTool::ROTATE);
            toolItem("Scale", EditorGizmoTool::SCALE);
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
    ImGui::PopStyleVar(2);

    // Floating glassy pill bar right below the menu bar
    ImGuiViewport* vp = ImGui::GetMainViewport();
    const float pillHeight = 54.0f;
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + 12.0f, vp->WorkPos.y + 6.0f));
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x - 24.0f, pillHeight));

    ImGuiWindowFlags pillFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 18.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 8.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f, 4.0f));

    if (ImGui::Begin("##MainGlassPillBar", nullptr, pillFlags)) {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        const float btnDiameter = 38.0f;
        const float radius = btnDiameter * 0.5f;

        auto drawRoundToolBtn = [&](const char* id, const char* tooltip, EditorGizmoTool tool) {
            bool active = (controller.activeTool == tool);
            ImVec2 pos = ImGui::GetCursorScreenPos();
            ImVec2 center(pos.x + radius, pos.y + radius);

            ImGui::InvisibleButton(id, ImVec2(btnDiameter, btnDiameter));
            bool hovered = ImGui::IsItemHovered();

            ImU32 fillCol = active
                ? IM_COL32(28, 62, 105, 225)
                : (hovered ? IM_COL32(34, 42, 58, 220) : IM_COL32(20, 24, 34, 200));
            ImU32 borderCol = active
                ? IM_COL32(85, 195, 255, 255)
                : (hovered ? IM_COL32(140, 175, 220, 170) : IM_COL32(255, 255, 255, 38));

            if (active) {
                dl->AddCircle(center, radius + 1.5f, IM_COL32(65, 185, 255, 95), 32, 3.0f);
            }
            dl->AddCircleFilled(center, radius, fillCol, 32);
            dl->AddCircle(center, radius, borderCol, 32, active ? 2.2f : 1.4f);

            DrawGizmoIconGlyph(dl, center, radius, tool);

            if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                controller.SetTool(tool);
            }
            if (hovered) {
                ImGui::SetTooltip("%s", tooltip);
            }
            ImGui::SameLine(0.0f, 8.0f);
        };

        drawRoundToolBtn("##tool_select",    "Select",    EditorGizmoTool::SELECT);
        drawRoundToolBtn("##tool_translate", "Translate", EditorGizmoTool::TRANSLATE);
        drawRoundToolBtn("##tool_rotate",    "Rotate",    EditorGizmoTool::ROTATE);
        drawRoundToolBtn("##tool_scale",     "Scale",     EditorGizmoTool::SCALE);

        ImGui::SameLine(0.0f, 10.0f);
        float comboH = ImGui::GetFrameHeight();
        float yOffset = (pillHeight - 16.0f - comboH) * 0.5f;
        if (yOffset > 0.0f) {
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + yOffset);
        }

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
        ImGui::SetNextItemWidth(135.0f);
        if (ImGui::BeginCombo("##ViewportShadingCombo", DebugModeLabel(scene.debugView))) {
            const ViewportDebugMode modes[] = {
                ViewportDebugMode::LIT,
                ViewportDebugMode::ALBEDO_ONLY,
                ViewportDebugMode::NORMALS_ONLY,
                ViewportDebugMode::ROUGHNESS_ONLY,
                ViewportDebugMode::METALLIC_ONLY
            };
            for (ViewportDebugMode m : modes) {
                bool isSel = (scene.debugView == m);
                if (ImGui::Selectable(DebugModeLabel(m), isSel)) {
                    controller.SetDebugMode(scene, m);
                }
                if (isSel) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        ImGui::PopStyleVar();

        // Centered mode tag + full shortcut text
        bool isPlay = (scene.mode == EngineMode::PLAY);
        const char* modeTag = isPlay ? "[PLAY]" : "[EDIT]";
        const char* hintText = "Tab: Mode | RMB+WASD: Fly | Scroll: Zoom";

        float modeW = ImGui::CalcTextSize(modeTag).x;
        float hintW = ImGui::CalcTextSize(hintText).x;
        float centerGroupW = modeW + 8.0f + hintW;
        float centerX = (ImGui::GetWindowWidth() - centerGroupW) * 0.5f;
        const float axisBlockW = 225.0f;

        if (centerX > ImGui::GetCursorPosX() + 10.0f && (centerX + centerGroupW) < (ImGui::GetWindowWidth() - axisBlockW - 10.0f)) {
            ImGui::SameLine();
            ImGui::SetCursorPosX(centerX);
            ImGui::TextColored(
                isPlay ? ImVec4(0.35f, 0.92f, 0.55f, 1.0f) : ImVec4(0.45f, 0.74f, 1.0f, 1.0f),
                "%s",
                modeTag
            );
            ImGui::SameLine(0.0f, 8.0f);
            ImGui::TextDisabled("%s", hintText);
        }

        // Right-aligned X / Y / Z axis direction buttons + live values
        float rightX = ImGui::GetWindowWidth() - axisBlockW - 10.0f;
        if (rightX > ImGui::GetCursorPosX() + 10.0f) {
            ImGui::SameLine();
            ImGui::SetCursorPosX(rightX);
        } else {
            ImGui::SameLine(0.0f, 10.0f);
        }

        if (ImGui::SmallButton("X")) controller.SnapCameraToAxis(glm::vec3(1.0f, 0.0f, 0.0f), actions);
        ImGui::SameLine(0.0f, 3.0f);
        ImGui::TextColored(ImVec4(0.95f, 0.35f, 0.35f, 1.0f), "%.2f", cameraFront.x);

        ImGui::SameLine(0.0f, 7.0f);
        if (ImGui::SmallButton("Y")) controller.SnapCameraToAxis(glm::vec3(0.0f, 1.0f, 0.0f), actions);
        ImGui::SameLine(0.0f, 3.0f);
        ImGui::TextColored(ImVec4(0.35f, 0.90f, 0.45f, 1.0f), "%.2f", cameraFront.y);

        ImGui::SameLine(0.0f, 7.0f);
        if (ImGui::SmallButton("Z")) controller.SnapCameraToAxis(glm::vec3(0.0f, 0.0f, 1.0f), actions);
        ImGui::SameLine(0.0f, 3.0f);
        ImGui::TextColored(ImVec4(0.38f, 0.65f, 1.00f, 1.0f), "%.2f", cameraFront.z);
    }
    ImGui::End();
    ImGui::PopStyleVar(3);
    (void)menuHeight;
}