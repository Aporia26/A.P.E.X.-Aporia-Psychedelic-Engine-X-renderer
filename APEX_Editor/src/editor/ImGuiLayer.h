#pragma once
#include "editor/UI/EditorTheme.h"

struct GLFWwindow;

class ImGuiLayer
{
 public:
    ImGuiLayer() = default;
    ~ImGuiLayer();

    ImGuiLayer(const ImGuiLayer&) = delete;
    ImGuiLayer& operator=(const ImGuiLayer&) = delete;

    bool Init(GLFWwindow* window, const char* glslVersion = "#version 330");
    void BeginFrame();
    void EndFrame();
    void Shutdown();

    bool WantsMouse() const;
    bool WantsKeyboard() const;

 private:
    bool m_Initialized = false;
};