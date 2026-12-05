#include "editor/EditorUI.h"
#include <cmath>
#include <imgui.h>
#include <imgui_internal.h>

static const char* DebugModeLabel(ViewportDebugMode mode)
{
    switch (mode)
    {
        case ViewportDebugMode::LIT:            return "Lit";
        case ViewportDebugMode::ALBEDO_ONLY:    return "Albedo Only";
        case ViewportDebugMode::NORMALS_ONLY:   return "Normals Only";
        case ViewportDebugMode::ROUGHNESS_ONLY: return "Roughness Only";
        case ViewportDebugMode::METALLIC_ONLY:  return "Metallic Only";
        default:                                return "Lit";
    }
}

void EditorUI::DrawMainMenuAndToolbar(
    Scene& scene,
    const glm::vec3& cameraFront,
    const EditorActions& actions
) {
    // 1. Main Menu Bar
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene")) {
                if (actions.onNewProject) actions.onNewProject();
            }
            if (ImGui::MenuItem("Open Project...")) {
                if (actions.onOpenProject) actions.onOpenProject();
            }
            if (ImGui::MenuItem("Save Project")) {
                if (actions.onSaveProject) actions.onSaveProject();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Esc")) {
                // Handled in Backend if desired
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Mode")) {
            bool isPlay = (scene.mode == EngineMode::PLAY);
            if (ImGui::MenuItem("Edit Mode", nullptr, !isPlay)) {
                if (isPlay && actions.onTogglePlayEdit) actions.onTogglePlayEdit();
            }
            if (ImGui::MenuItem("Play Mode", nullptr, isPlay)) {
                if (!isPlay && actions.onTogglePlayEdit) actions.onTogglePlayEdit();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Toggle Edit / Play", "Tab")) {
                if (actions.onTogglePlayEdit) actions.onTogglePlayEdit();
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View")) {
            ImGui::TextDisabled("Buffer Mode");
            const ViewportDebugMode modes[] = {
                ViewportDebugMode::LIT,
                ViewportDebugMode::ALBEDO_ONLY,
                ViewportDebugMode::NORMALS_ONLY,
                ViewportDebugMode::ROUGHNESS_ONLY,
                ViewportDebugMode::METALLIC_ONLY
            };
            for (ViewportDebugMode m : modes) {
                bool selected = (scene.debugView == m);
                if (ImGui::MenuItem(DebugModeLabel(m), nullptr, selected)) {
                    scene.debugView = m;
                }
            }

            if (actions.onSnapViewDirection) {
                ImGui::Separator();
                ImGui::TextDisabled("Snap Camera Axis");
                if (ImGui::MenuItem("+X (Right)"))  actions.onSnapViewDirection(glm::vec3( 1.0f,  0.0f,  0.0f));
                if (ImGui::MenuItem("-X (Left)"))   actions.onSnapViewDirection(glm::vec3(-1.0f,  0.0f,  0.0f));
                if (ImGui::MenuItem("+Y (Top)"))    actions.onSnapViewDirection(glm::vec3( 0.0f, -1.0f,  0.001f));
                if (ImGui::MenuItem("-Y (Bottom)")) actions.onSnapViewDirection(glm::vec3( 0.0f,  1.0f,  0.001f));
                if (ImGui::MenuItem("+Z (Front)"))  actions.onSnapViewDirection(glm::vec3( 0.0f,  0.0f,  1.0f));
                if (ImGui::MenuItem("-Z (Back)"))   actions.onSnapViewDirection(glm::vec3( 0.0f,  0.0f, -1.0f));
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Tools")) {
            auto toolItem = [&](const char* label, TransformTool tool) {
                bool active = (scene.activeTool == tool);
                if (ImGui::MenuItem(label, nullptr, active)) {
                    scene.activeTool = tool;
                }
            };
            toolItem("Select", TransformTool::SELECT);
            toolItem("Translate", TransformTool::TRANSLATE);
            toolItem("Rotate", TransformTool::ROTATE);
            toolItem("Scale", TransformTool::SCALE);
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }

    // 2. Compact Top Viewport Strip (Mode + Gizmo Tools + Debug Mode + Live XYZ Direction)
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x, viewport->WorkPos.y));
    ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, 0.0f));

    ImGuiWindowFlags barFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 6.0f));
    if (ImGui::Begin("##ViewportToolbar", nullptr, barFlags)) {
        bool isPlay = (scene.mode == EngineMode::PLAY);
        if (ImGui::Button(isPlay ? "PLAYING (Tab)" : "EDIT (Tab)")) {
            if (actions.onTogglePlayEdit) actions.onTogglePlayEdit();
        }

        ImGui::SameLine();
        ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
        ImGui::SameLine();

        auto toolButton = [&](const char* label, TransformTool tool) {
            bool selected = (scene.activeTool == tool);
            if (selected) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.52f, 0.88f, 1.0f));
            }
            if (ImGui::Button(label)) {
                scene.activeTool = tool;
            }
            if (selected) {
                ImGui::PopStyleColor();
            }
            ImGui::SameLine();
        };

        toolButton("Select", TransformTool::SELECT);
        toolButton("Translate", TransformTool::TRANSLATE);
        toolButton("Rotate", TransformTool::ROTATE);
        toolButton("Scale", TransformTool::SCALE);

        ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
        ImGui::SameLine();

        ImGui::SetNextItemWidth(150.0f);
        if (ImGui::BeginCombo("##DebugMode", DebugModeLabel(scene.debugView))) {
            const ViewportDebugMode modes[] = {
                ViewportDebugMode::LIT,
                ViewportDebugMode::ALBEDO_ONLY,
                ViewportDebugMode::NORMALS_ONLY,
                ViewportDebugMode::ROUGHNESS_ONLY,
                ViewportDebugMode::METALLIC_ONLY
            };
            for (ViewportDebugMode m : modes) {
                bool isSelected = (scene.debugView == m);
                if (ImGui::Selectable(DebugModeLabel(m), isSelected)) {
                    scene.debugView = m;
                }
                if (isSelected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }

        ImGui::SameLine();
        float rightTextWidth = 235.0f;
        float avail = ImGui::GetContentRegionAvail().x;
        if (avail > rightTextWidth) {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + avail - rightTextWidth);
        }

        ImGui::TextColored(ImVec4(0.95f, 0.35f, 0.35f, 1.0f), "X: %.2f", cameraFront.x);
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.35f, 0.90f, 0.45f, 1.0f), "Y: %.2f", cameraFront.y);
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.38f, 0.62f, 1.0f, 1.0f),  "Z: %.2f", cameraFront.z);
    }
    ImGui::End();
    ImGui::PopStyleVar();
}
