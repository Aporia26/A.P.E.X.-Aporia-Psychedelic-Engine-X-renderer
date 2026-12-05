#pragma once

#include <glm/glm.hpp>
#include "app/SceneData.h"
#include "renderer/Framebuffer.h"
#include "renderer/Shader.h"
#include "renderer/AssetCache.h"

class Renderer
{
 public:
    Renderer() = default;
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool Init(int width, int height);
    void Resize(int width, int height);
    void Shutdown();

    void RenderSceneToHDR(
        const Scene& scene,
        AssetCache& assets,
        const glm::vec3& cameraPos,
        const glm::mat4& view,
        const glm::mat4& projection
    );

    void RenderPostProcess(
        const Scene& scene,
        int targetWidth,
        int targetHeight,
        unsigned int targetFramebuffer = 0
    );

    unsigned int GetHDRColorTexture() const { return m_SceneFBO.GetColorTexture(); }

 private:
    void CreateScreenQuad();
    void DestroyScreenQuad();

    Framebuffer m_SceneFBO;
    Shader m_SceneShader;
    Shader m_PostShader;

    unsigned int m_QuadVAO = 0;
    unsigned int m_QuadVBO = 0;
    bool m_Initialized = false;
};