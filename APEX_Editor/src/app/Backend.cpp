#include "app/Backend.h"
#include <cmath>
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui/imgui.h>

static glm::vec3 ComputeCameraFront(float yawDeg, float pitchDeg) 
{
    glm::vec3 front;
    front.x = std::cos(glm::radians(yawDeg)) * std::cos(glm::radians(pitchDeg));
    front.y = std::sin(glm::radians(pitchDeg));
    front.z = std::sin(glm::radians(yawDeg)) * std::cos(glm::radians(pitchDeg));
    return glm::normalize(front);
}

Backend::Backend(int width, int height, const std::string& title) 
{
    Init(width, height, title);
}

Backend::~Backend() 
{
    Shutdown();
}

bool Backend::Init(int width, int height, const std::string& title) 
{
    if (m_Initialized) return true;

    Log::Init("apex_editor.log");

    if (!m_Window.Init(width, height, title)) 
    {
        return false;
    }

    //Renderer init
    m_Renderer.Init(width, height);
    if (!m_Renderer.Init(width, height)) {
        return false;
    }
     APEX_INFO("Renderer Initialized");

     m_ImGui.Init(m_Window.handle, "#version 330");
     if (!m_ImGui.Init(m_Window.handle, "#version 330")) {
        return false;
    }
    APEX_INFO("ImGuiLayer Initialized");

    Prop testCube{};
    testCube.name = "TestCube";
    testCube.transform.position = glm::vec3(0.0f, 0.0f, 0.0f);
    testCube.transform.scale = glm::vec3(1.5f);
    testCube.material.baseColor = glm::vec3(0.85f, 0.45f, 0.35f);
    testCube.material.roughness = 0.4f;
    testCube.material.metallic = 0.1f;
    m_Scene.props.push_back(testCube);

   
    Log::LogSystemInfo();

    m_Scene.currentBrowserDir = m_Scene.engineAssetDir;
    m_Initialized = true;
    return true;
}

void Backend::ToggleMode() 
{
    if (m_Scene.mode == EngineMode::EDIT) 
    {
        m_Scene.mode = EngineMode::PLAY;
        m_Window.SetCursorLocked(true);
        APEX_INFO("Mode -> PLAY");
    } 
    else 
    {
        m_Scene.mode = EngineMode::EDIT;
        m_Window.SetCursorLocked(false);
        //std::cout << "[APEX] Mode -> EDIT\n";
        APEX_INFO("Mode -> EDIT");
    }
}

void Backend::UpdateCamera(float dt) 
{
   InputState& in = m_Window.input;
    bool isPlay = (m_Scene.mode == EngineMode::PLAY);
    bool canLook = isPlay || in.mouseButtons[GLFW_MOUSE_BUTTON_RIGHT];

    glm::vec3 front = ComputeCameraFront(m_Yaw, m_Pitch);
    glm::vec3 right = glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));

    if (!isPlay && m_ImGui.WantsMouse()) {
        return;
    }

    // Edit-Mode Zoom (Mouse Scroll) - disabled in Play Mode so scripting/gameplay can use scroll later
    if (!isPlay && std::abs(in.scrollDeltaY) > 0.001f) {
        m_CameraPos += front * (in.scrollDeltaY * 1.5f);
    }

    // Look Rotation (Always active in PLAY, or while Right-Click is held in EDIT)
    if (canLook) {
        m_Yaw   += in.mouseDeltaX * m_MouseSensitivity;
        m_Pitch += in.mouseDeltaY * m_MouseSensitivity;
        m_Pitch = glm::clamp(m_Pitch, -89.0f, 89.0f);
    }

    // Movement: in EDIT requires right-click; in PLAY also yields if ImGui wants keyboard
    bool canMove = canLook && (!isPlay || !m_ImGui.WantsKeyboard());
    if (canMove) {
        float speed = in.keys[GLFW_KEY_LEFT_SHIFT] ? m_MoveSpeed * 2.5f : m_MoveSpeed;
        float step = speed * dt;

        glm::vec3 moveForward = isPlay ? glm::normalize(glm::vec3(front.x, 0.0f, front.z)) : front;

        if (in.keys[GLFW_KEY_W]) m_CameraPos += moveForward * step;
        if (in.keys[GLFW_KEY_S]) m_CameraPos -= moveForward * step;
        if (in.keys[GLFW_KEY_A]) m_CameraPos -= right * step;
        if (in.keys[GLFW_KEY_D]) m_CameraPos += right * step;

        // Vertical fly (Q/E) only in EDIT mode
        if (!isPlay) {
            if (in.keys[GLFW_KEY_E]) m_CameraPos.y += step;
            if (in.keys[GLFW_KEY_Q]) m_CameraPos.y -= step;
        }
    }
}

void Backend::RenderFrame() 
{
    int fbWidth = 0;
    int fbHeight = 0;
    glfwGetFramebufferSize(m_Window.handle, &fbWidth, &fbHeight);
    if (fbWidth <= 0 || fbHeight <= 0) return;

    m_Renderer.Resize(fbWidth, fbHeight);
   // APEX_INFO("[Framebuffer] Resized to: {}x{}", fbWidth, fbHeight);

    glm::vec3 front;
    front.x = std::cos(glm::radians(m_Yaw)) * std::cos(glm::radians(m_Pitch));
    front.y = std::sin(glm::radians(m_Pitch));
    front.z = std::sin(glm::radians(m_Yaw)) * std::cos(glm::radians(m_Pitch));
    front = glm::normalize(front);

    glm::vec3 up(0.0f, 1.0f, 0.0f);
    glm::mat4 view = glm::lookAt(m_CameraPos, m_CameraPos + front, up);

    float aspect = static_cast<float>(fbWidth) / static_cast<float>(fbHeight);
    glm::mat4 projection = glm::perspective(glm::radians(60.0f), aspect, 0.1f, 500.0f);

    m_Renderer.RenderSceneToHDR(m_Scene, m_Assets, m_CameraPos, view, projection);
    m_Renderer.RenderPostProcess(m_Scene, fbWidth, fbHeight, 0);
}

void Backend::Run() 
{
    if (!m_Initialized) return;

    double lastTime = glfwGetTime();

    while (!m_Window.ShouldClose()) 
    {
        double now = glfwGetTime();
        float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        m_Window.PollEvents();

 ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        m_ImGui.BeginFrame();

        //test debug
        static float testSlider = 1.0f;
        static char testBuf[64] = "hello";

        ImGui::Begin("ImGui Test");
        ImGui::Text("Mode: %s", (m_Scene.mode == EngineMode::PLAY) ? "PLAY" : "EDIT");
        ImGui::Text("WantsMouse: %s | WantsKeyboard: %s",
                    m_ImGui.WantsMouse() ? "true" : "false",
                    m_ImGui.WantsKeyboard() ? "true" : "false");
        ImGui::SliderFloat("Test Value", &testSlider, 0.0f, 5.0f);
        ImGui::InputText("Test Input", testBuf, sizeof(testBuf));
        ImGui::End();
        
        //actual mainMenu bar
        glm::vec3 front = ComputeCameraFront(m_Yaw, m_Pitch);

        EditorActions actions;
        actions.onTogglePlayEdit = [this]() { ToggleMode(); };
        actions.onNewProject = [this]() {
            m_Scene.props.clear();
            m_Scene.selectedPropIndex = -1;
            APEX_INFO("[Editor] Created new empty scene");
        };
        actions.onOpenProject = [this]() {
            // Hook up portable-file-dialogues here when ready
            APEX_INFO("[Editor] Open Project requested");
        };
        actions.onSaveProject = [this]() {
            // Hook up scene serialization / portable-file-dialogues here when ready
            APEX_INFO("[Editor] Save Project requested");
        };
        actions.onSnapViewDirection = [this](const glm::vec3& dir) {
            glm::vec3 d = glm::normalize(dir);
            m_Pitch = glm::degrees(std::asin(glm::clamp(d.y, -0.999f, 0.999f)));
            m_Yaw   = glm::degrees(std::atan2(d.z, d.x));
        };

        m_EditorUI.DrawMainMenuAndToolbar(m_Scene, front, actions);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if (m_Window.input.keys[GLFW_KEY_ESCAPE]) 
        {
            glfwSetWindowShouldClose(m_Window.handle, true);
        }

        if (m_Window.input.tabPressed && !m_ImGui.WantsKeyboard()) 
        {
            ToggleMode();
        }

        UpdateCamera(dt);
        RenderFrame();
        m_ImGui.EndFrame();
        m_Window.SwapBuffers();
    }

    Shutdown();
}

void Backend::Shutdown() {
    if (!m_Initialized) return;
    m_Assets.Clear();
    m_ImGui.Shutdown();
    m_Renderer.Shutdown();
    m_Window.Shutdown();
    Log::Shutdown();
    m_Initialized = false;
}