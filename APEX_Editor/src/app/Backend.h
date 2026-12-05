#pragma once

#include <string>
#include "app/SceneData.h"
#include "app/Window.h"
#include "app/Log.h"
#include "renderer/Renderer.h"
#include "editor/ImGuiLayer.h"
#include "editor/UI/MainMenuLogic.h"
#include "editor/UI/MainMenuView.h"


class Backend
{
 public:
    Backend(int width, int height, const std::string& title);
    ~Backend();

    bool Init(int width, int height, const std::string& title);
    void Run();
    void Shutdown();

    MainMenuBarActions BuildMenuBarActions();

    Scene& GetScene() { return m_Scene; }
    const Scene& GetScene() const { return m_Scene; }

 private:
    void ToggleMode();
    void UpdateCamera(float dt);
    void RenderFrame();

    Window m_Window;
    Scene m_Scene;
    AssetCache m_Assets;
     Renderer m_Renderer;
   ImGuiLayer m_ImGui;
   MainMenuBarController m_MenuBarController; 
   MainMenuBarView m_MenuBarView;

    glm::vec3 m_CameraPos = glm::vec3(0.0f, 2.0f, 6.0f);
    float m_Yaw = -90.0f;
    float m_Pitch = -10.0f;
    float m_MoveSpeed = 6.0f;
    float m_MouseSensitivity = 0.12f;

    bool m_Initialized = false;
   
};