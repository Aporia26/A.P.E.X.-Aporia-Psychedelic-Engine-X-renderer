#include "renderer/Renderer.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include "app/Log.h"

//tranform our models from editor
static glm::mat4 BuildModelMatrix(const Transform& t)
{
    glm::mat4 m(1.0f);
    m = glm::translate(m, t.position);
    m = glm::rotate(m, glm::radians(t.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m = glm::rotate(m, glm::radians(t.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m = glm::rotate(m, glm::radians(t.rotation.z), glm::vec3(1.0f, 0.0f, 1.0f));
    m = glm::scale(m, t.scale);

    return m;
}

Renderer::~Renderer()
{
    Shutdown();
}

bool Renderer::Init(int width, int height) 
{
    if (m_Initialized) return true;

    if (!m_SceneFBO.Create(width, height)) {
        APEX_ERROR("[Renderer] Failed to create HDR framebuffer");
        return false;
    }

    if (!m_SceneShader.LoadFromFiles("shaders/scene.vert", "shaders/scene.frag")) {
        APEX_ERROR("[Renderer] Failed to load scene shaders");
        return false;
    }

    if (!m_PostShader.LoadFromFiles("shaders/post.vert", "shaders/post.frag")) {
        APEX_ERROR("[Renderer] Failed to load post-processing shaders");
        return false;
    }

    CreateScreenQuad();
    m_Initialized = true;
    APEX_INFO("[Renderer] Initialized ({}x{})", width, height);
    return true;
}

void Renderer::Resize(int width, int height) 
{
    if (!m_Initialized || width <= 0 || height <= 0) return;
    m_SceneFBO.Resize(width, height);

}

void Renderer::CreateScreenQuad() 
{
    // Full-screen quad: pos.xy, uv.xy
    constexpr float quadVerts[] = {
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,

        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };

    glGenVertexArrays(1, &m_QuadVAO);
    glGenBuffers(1, &m_QuadVBO);

    glBindVertexArray(m_QuadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_QuadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVerts), quadVerts, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void*>(0));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void*>(2 * sizeof(float)));

    glBindVertexArray(0);
}

void Renderer::DestroyScreenQuad() 
{
    if (m_QuadVBO != 0) {
        glDeleteBuffers(1, &m_QuadVBO);
        m_QuadVBO = 0;
    }
    if (m_QuadVAO != 0) {
        glDeleteVertexArrays(1, &m_QuadVAO);
        m_QuadVAO = 0;
    }
}

void Renderer::RenderSceneToHDR(
    const Scene& scene,
    AssetCache& assets,
    const glm::vec3& cameraPos,
    const glm::mat4& view,
    const glm::mat4& projection
) 
{
    if (!m_Initialized || !m_SceneFBO.IsValid()) return;

    m_SceneFBO.Bind();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f, 0.06f, 0.08f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_SceneShader.Bind();
    m_SceneShader.SetMat4("uView", view);
    m_SceneShader.SetMat4("uProjection", projection);
    m_SceneShader.SetVec3("uViewPos", cameraPos);

    m_SceneShader.SetVec3("uLightDir", scene.sun.direction);
    m_SceneShader.SetVec3("uLightColor", scene.sun.color);
    m_SceneShader.SetFloat("uLightIntensity", scene.sun.intensity);
    m_SceneShader.SetInt("uDebugMode", static_cast<int>(scene.debugView));

    for (const Prop& prop : scene.props) 
    {
        const Mesh* mesh = prop.meshPath.empty()
            ? assets.GetOrCreateCubeMesh()
            : assets.GetOrLoadMesh(prop.meshPath);
        if (!mesh || mesh->VAO == 0 || mesh->indexCount <= 0) continue;

        glm::mat4 model = BuildModelMatrix(prop.transform);
        m_SceneShader.SetMat4("uModel", model);

        const MaterialData& mat = prop.material;
        m_SceneShader.SetVec3("uBaseColor", mat.baseColor);
        m_SceneShader.SetFloat("uNormalStrength", mat.normalStrength);
        m_SceneShader.SetFloat("uRoughness", mat.roughness);
        m_SceneShader.SetFloat("uMetallic", mat.metallic);

        unsigned int albedoTex = !mat.albedoPath.empty() ? assets.GetOrLoadTexture(mat.albedoPath, true) : 0;
        unsigned int normalTex = !mat.normalPath.empty() ? assets.GetOrLoadTexture(mat.normalPath, false) : 0;
        unsigned int roughTex  = !mat.roughnessPath.empty() ? assets.GetOrLoadTexture(mat.roughnessPath, false) : 0;
        unsigned int metalTex  = !mat.metallicPath.empty() ? assets.GetOrLoadTexture(mat.metallicPath, false) : 0;

        m_SceneShader.SetBool("uHasAlbedoMap", albedoTex != 0);
        m_SceneShader.SetBool("uHasNormalMap", normalTex != 0);
        m_SceneShader.SetBool("uHasRoughnessMap", roughTex != 0);
        m_SceneShader.SetBool("uHasMetallicMap", metalTex != 0);

        if (albedoTex != 0) { glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, albedoTex); m_SceneShader.SetInt("uAlbedoMap", 0); }
        if (normalTex != 0) { glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, normalTex); m_SceneShader.SetInt("uNormalMap", 1); }
        if (roughTex != 0)  { glActiveTexture(GL_TEXTURE2); glBindTexture(GL_TEXTURE_2D, roughTex);  m_SceneShader.SetInt("uRoughnessMap", 2); }
        if (metalTex != 0)  { glActiveTexture(GL_TEXTURE3); glBindTexture(GL_TEXTURE_2D, metalTex);  m_SceneShader.SetInt("uMetallicMap", 3); }

        glBindVertexArray(mesh->VAO);
        glDrawElements(GL_TRIANGLES, mesh->indexCount, GL_UNSIGNED_INT, nullptr);
    }

    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
    m_SceneShader.Unbind();
    m_SceneFBO.Unbind();
}

void Renderer::RenderPostProcess(
    const Scene& scene,
    int targetWidth,
    int targetHeight,
    unsigned int targetFramebuffer
) 
{
    if (!m_Initialized || !m_SceneFBO.IsValid() || targetWidth <= 0 || targetHeight <= 0) return;

    glBindFramebuffer(GL_FRAMEBUFFER, targetFramebuffer);
    glViewport(0, 0, targetWidth, targetHeight);
    glDisable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    m_PostShader.Bind();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_SceneFBO.GetColorTexture());
    m_PostShader.SetInt("uSceneTex", 0);

    const PostProcessSettings& pp = scene.postProcess;
    m_PostShader.SetVec2("uTexelSize", glm::vec2(1.0f / static_cast<float>(m_SceneFBO.GetWidth()),
                                                  1.0f / static_cast<float>(m_SceneFBO.GetHeight())));
    m_PostShader.SetFloat("uExposure", pp.exposure);
    m_PostShader.SetFloat("uContrast", pp.contrast);
    m_PostShader.SetFloat("uSaturation", pp.saturation);
    m_PostShader.SetFloat("uChromaticAberration", pp.chromaticAberration);
    m_PostShader.SetFloat("uVignetteIntensity", pp.vignetteIntensity);
    m_PostShader.SetFloat("uFisheyeStrength", pp.fisheyeStrength);
    m_PostShader.SetBool("uEdgeDetection", pp.edgeDetection);
    m_PostShader.SetVec3("uColorTint", pp.colorTint);

    glBindVertexArray(m_QuadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    m_PostShader.Unbind();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Renderer::Shutdown() 
{
    DestroyScreenQuad();
    m_SceneShader.Destroy();
    m_PostShader.Destroy();
    m_SceneFBO.Destroy();
    m_Initialized = false;
}