#include "editor/ImGuiLayer.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include "app/Log.h"

ImGuiLayer::~ImGuiLayer() {
    Shutdown();
}

bool ImGuiLayer::Init(GLFWwindow* window, const char* glslVersion) {
    if (m_Initialized) return true;
    if (!window) {
        APEX_ERROR("[ImGuiLayer] Cannot initialize with null GLFWwindow");
        return false;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    EditorUITheme::ApplyGlassyDark();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 4.0f;
    style.FrameRounding = 3.0f;

    if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
        APEX_ERROR("[ImGuiLayer] Failed to initialize ImGui GLFW backend");
        ImGui::DestroyContext();
        return false;
    }

    if (!ImGui_ImplOpenGL3_Init(glslVersion)) {
        APEX_ERROR("[ImGuiLayer] Failed to initialize ImGui OpenGL3 backend");
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        return false;
    }

    m_Initialized = true;
    APEX_INFO("[ImGuiLayer] Initialized ({})", glslVersion);
    return true;
}

void ImGuiLayer::BeginFrame() {
    if (!m_Initialized) return;
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImGuiLayer::EndFrame() {
    if (!m_Initialized) return;
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ImGuiLayer::Shutdown() {
    if (!m_Initialized) return;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    m_Initialized = false;
    APEX_INFO("[ImGuiLayer] Shutdown complete");
}

bool ImGuiLayer::WantsMouse() const {
    if (!m_Initialized) return false;
    return ImGui::GetIO().WantCaptureMouse;
}

bool ImGuiLayer::WantsKeyboard() const {
    if (!m_Initialized) return false;
    return ImGui::GetIO().WantCaptureKeyboard;
}