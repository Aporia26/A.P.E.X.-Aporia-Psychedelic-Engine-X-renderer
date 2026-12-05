#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

struct InputState
{
    bool keys[1024] = {false};
    bool mouseButtons[8] = {false};
    float scrollDeltaY = 0.0f;
    bool tabPressed = false;
    float mouseX = 0.0f;
    float mouseY = 0.0f;
    float mouseDeltaX = 0.0f;
    float mouseDeltaY = 0.0f;
    bool firstMouse = true;
};

struct Window
{
    GLFWwindow* handle = nullptr;
    int width = 1600;
    int height = 900;
    InputState input;

    bool Init(int w, int h, const std::string& title);
    void PollEvents();
    void SetCursorLocked(bool locked);
    bool ShouldClose() const;
    void SwapBuffers();
    void Shutdown();
};