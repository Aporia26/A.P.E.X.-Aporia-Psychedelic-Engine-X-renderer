#include "Window.h"
#include <iostream>
#include "Log.h"
#include <stb_image.h>
#include <filesystem>

static std::string GetReadableKeyName(int key, int scancode) {
    // 1. Handle special keys that don't have a single printable character
    switch (key) {
        case GLFW_KEY_TAB:        return "TAB";
        case GLFW_KEY_ESCAPE:     return "ESC";
        case GLFW_KEY_SPACE:      return "SPACE";
        case GLFW_KEY_ENTER:      return "ENTER";
        case GLFW_KEY_BACKSPACE:  return "BACKSPACE";
        case GLFW_KEY_LEFT_SHIFT: return "L_SHIFT";
        case GLFW_KEY_LEFT_CONTROL: return "L_CTRL";
        case GLFW_KEY_UP:         return "UP";
        case GLFW_KEY_DOWN:       return "DOWN";
        case GLFW_KEY_LEFT:       return "LEFT";
        case GLFW_KEY_RIGHT:      return "RIGHT";
    }
    // 2. Ask GLFW for the readable key label (e.g., "W", "A", "S", "D", "1", etc.)
    const char* name = glfwGetKeyName(key, scancode);
    if (name) return std::string(name);

    return "KEY_" + std::to_string(key);
}

static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int /*mods*/)
{
  Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
      if (!win) return;

      if (key >= 0 && key < 1024) 
      {
          if (action == GLFW_PRESS) 
          {
            win->input.keys[key] = true;
            APEX_INFO("[Input] KeyPressed: {}", GetReadableKeyName(key, scancode));

              if (key == GLFW_KEY_TAB) 
              {
                  win->input.tabPressed = true;
              }
          } 
          else if (action == GLFW_RELEASE) 
          {
              win->input.keys[key] = false;
          }
      }
}

static void MouseButtonCallback(GLFWwindow* window, int button, int action, int /*mods*/) 
{
    Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!win) return;

    const char* btnName = (button == GLFW_MOUSE_BUTTON_LEFT) ? "Left" :
                      (button == GLFW_MOUSE_BUTTON_RIGHT) ? "Right" :
                      (button == GLFW_MOUSE_BUTTON_MIDDLE) ? "Middle" : "Extra";

    if (button >= 0 && button < 8) 
    {
        win->input.mouseButtons[button] = (action == GLFW_PRESS);
        APEX_INFO("[Input] MouseButton Pressed: {}", btnName);
    }
}

static void CursorPosCallback(GLFWwindow* window, double xpos, double ypos) 
{
    Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!win) return;

    if (win->input.firstMouse) 
    {
        win->input.mouseX = static_cast<float>(xpos);
        win->input.mouseY = static_cast<float>(ypos);
        win->input.firstMouse = false;
    }

    float fx = static_cast<float>(xpos);
    float fy = static_cast<float>(ypos);

    win->input.mouseDeltaX += fx - win->input.mouseX;
    win->input.mouseDeltaY += win->input.mouseY - fy; // Reversed Y
    win->input.mouseX = fx;
    win->input.mouseY = fy;
}

static void FramebufferSizeCallback(GLFWwindow* window, int w, int h) 
{
    Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!win || w <= 0 || h <= 0) return;

    win->width = w;
    win->height = h;
    glViewport(0, 0, w, h);

    APEX_INFO("[Window] Resized to {}x{}", w, h);
}

static void ScrollCallback(GLFWwindow* window, double /*xoffset*/, double yoffset) {
    Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!win) return;
    win->input.scrollDeltaY += static_cast<float>(yoffset);
}

bool Window::Init(int w, int h, const std::string& title) 
{
    width = w;
    height = h;

    if (!glfwInit()) 
    {
        std::cerr << "[APEX] Failed to initialize GLFW!\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    handle = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!handle)
     {
        std::cerr << "[APEX] Failed to create GLFW window!\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(handle);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) 
    {
        std::cerr << "[APEX] Failed to initialize GLAD!\n";
        return false;
    }

//load title icon
std::filesystem::path iconPath = "assets/res/Editor.png";
if (std::filesystem::exists(iconPath)) {
    int iconW = 0, iconH = 0, iconChannels = 0;
    unsigned char* pixels = stbi_load(iconPath.string().c_str(), &iconW, &iconH, &iconChannels, 4);
    if (pixels) {
        GLFWimage image{ iconW, iconH, pixels };
        glfwSetWindowIcon(handle, 1, &image);
        stbi_image_free(pixels);
        APEX_INFO("Window titlebar icon loaded!");
    } else {
        APEX_WARN("stbi_load failed on valid file: {}", iconPath.string());
    }
} else {
    APEX_WARN("Icon missing at: {}", std::filesystem::absolute(iconPath).string());
    APEX_WARN("Icon load failed: {}", stbi_failure_reason());
}



    glfwSetWindowUserPointer(handle, this);
    glfwSetKeyCallback(handle, KeyCallback);
    glfwSetMouseButtonCallback(handle, MouseButtonCallback);
    glfwSetCursorPosCallback(handle, CursorPosCallback);
    glfwSetScrollCallback(handle, ScrollCallback);
    glfwSetFramebufferSizeCallback(handle, FramebufferSizeCallback);

    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);
    return true;
}

void Window::PollEvents() 
{
    input.tabPressed  = false;
    input.scrollDeltaY = 0.0f;
    input.mouseDeltaX = 0.0f;
    input.mouseDeltaY = 0.0f;
    glfwPollEvents();
}

void Window::SetCursorLocked(bool locked) 
{
    glfwSetInputMode(handle, GLFW_CURSOR, locked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    input.firstMouse = true;
}

bool Window::ShouldClose() const 
{
    return glfwWindowShouldClose(handle) != 0;
}

void Window::SwapBuffers() 
{
    glfwSwapBuffers(handle);
}

void Window::Shutdown() 
{
    if (handle) {
        glfwDestroyWindow(handle);
        handle = nullptr;
    }
    glfwTerminate();
}