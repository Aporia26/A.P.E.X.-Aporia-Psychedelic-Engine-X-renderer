#include "editor/UI/MainMenuLogic.h"

#include <algorithm>
#include <cmath>

void MainMenuBarController::HandleModeHotkey(
    bool imguiWantsKeyboard,
    bool tabPressed,
    const MainMenuBarActions& actions
) const 
{
    if (!imguiWantsKeyboard && tabPressed && actions.onTogglePlayEdit) 
    {
        actions.onTogglePlayEdit();
    }
}

void MainMenuBarController::SetTool(EditorGizmoTool tool) 
{
    activeTool = tool;
}

void MainMenuBarController::SetDebugMode(Scene& scene, ViewportDebugMode mode) const {
    scene.debugView = mode;
}

void MainMenuBarController::SnapCameraToAxis(const glm::vec3& axisDir, const MainMenuBarActions& actions) const 
{
    if (!actions.onSetCameraView) return;

    float lenSq = glm::dot(axisDir, axisDir);
    if (lenSq < 1e-6f) return;

    const float distance = 4.0f;
    glm::vec3 dir = axisDir / std::sqrt(lenSq);

    // Camera sits at +dir * distance looking back toward origin (-dir)
    glm::vec3 camPos = dir * distance;
    glm::vec3 lookDir = glm::normalize(-dir);

    float pitchRad = std::asin(std::clamp(lookDir.y, -0.985f, 0.985f));
    float cosPitch = std::cos(pitchRad);

    float yawRad = 0.0f;
    if (std::abs(cosPitch) > 1e-4f) {
        yawRad = std::atan2(lookDir.z / cosPitch, lookDir.x / cosPitch);
    }

    actions.onSetCameraView(camPos, glm::degrees(yawRad), glm::degrees(pitchRad));
}