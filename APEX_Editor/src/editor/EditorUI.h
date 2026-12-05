#pragma once

#include <functional>
#include <glm/glm.hpp>
#include "app/SceneData.h"

struct EditorActions
{
    std::function<void()> onNewProject;
    std::function<void()> onOpenProject;
    std::function<void()> onSaveProject;
    std::function<void()> onTogglePlayEdit;
    std::function<void(const glm::vec3& dir)> onSnapViewDirection; 
};

class EditorUI
{
 public:
    void DrawMainMenuAndToolbar(
        Scene& scene,
        const glm::vec3& cameraFront,
        const EditorActions& actions
    );
};