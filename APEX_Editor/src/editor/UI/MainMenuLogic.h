#pragma once

#include <functional>
#include <glm/glm.hpp>
#include "app/SceneData.h"

enum class EditorGizmoTool
{
    SELECT = 0,
    TRANSLATE = 1,
    ROTATE = 2,
    SCALE = 3
};

struct MainMenuBarActions {
    std::function<void()> onNewScene;
    std::function<void()> onOpenProject;
    std::function<void()> onSaveProject;
    std::function<void()> onExit;
    std::function<void()> onTogglePlayEdit;
    std::function<void(const glm::vec3& pos, float yawDeg, float pitchDeg)> onSetCameraView;
};

class MainMenuBarController {
public:
    EditorGizmoTool activeTool = EditorGizmoTool::TRANSLATE;

    void HandleModeHotkey(bool imguiWantsKeyboard, bool tabPressed, const MainMenuBarActions& actions) const;
    void SetTool(EditorGizmoTool tool);
    void SetDebugMode(Scene& scene, ViewportDebugMode mode) const;
    void SnapCameraToAxis(const glm::vec3& axisDir, const MainMenuBarActions& actions) const;
};