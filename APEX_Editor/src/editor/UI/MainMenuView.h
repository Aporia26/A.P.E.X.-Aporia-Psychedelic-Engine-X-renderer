#pragma once

#include <glm/glm.hpp>
#include "app/SceneData.h"
#include "editor/UI/MainMenuLogic.h"

class MainMenuBarView {
public:
    void Draw (
        Scene& scene,
        const glm::vec3& cameraFront,
        MainMenuBarController& controller,
        const MainMenuBarActions& actions
    );
};