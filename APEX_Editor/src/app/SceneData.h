#pragma once

#include <string>
#include <vector>
#include <filesystem>
#include <glm/glm.hpp>

enum class EngineMode
{
    EDIT,
    PLAY
};

// viewport buffer inspection
enum class ViewportDebugMode {
    LIT = 0,
    ALBEDO_ONLY = 1,
    NORMALS_ONLY = 2,
    ROUGHNESS_ONLY = 3,
    METALLIC_ONLY = 4
};

struct Mesh
{
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;
    int indexCount = 0;
};

struct Transform
{
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);
};

enum class TransformTool {
    SELECT = 0,
    TRANSLATE = 1,
    ROTATE = 2,
    SCALE = 3
};

struct PhysicsBody
{
    bool enabled = false;
    bool isStatic = true;
    float mass = 1.0f;
    glm::vec3 velocity =glm::vec3(0.0f);
    glm::vec3 acceleration =glm::vec3(0.0f);
    glm::vec3 aabbHalfExtends =glm::vec3(0.5f);
};

struct PostProcessSettings
{
    float exposure = 1.0f;
    float contrast = 1.05f;
    float saturation = 1.0f;
    float chromaticAberration = 0.002f;
    float vignetteIntensity = 0.35f;
    float fisheyeStrength = 0.0f;
    bool edgeDetection = false;
    glm::vec3 colorTint = glm::vec3(1.0f);
};

struct MaterialData {
    // Texture paths (empty = use scalar fallback)
    std::filesystem::path albedoPath;
    std::filesystem::path normalPath;
    std::filesystem::path roughnessPath;
    std::filesystem::path metallicPath;
    std::filesystem::path aoPath;

    // Scalar parameters / multipliers
    glm::vec3 baseColor = glm::vec3(0.85f);
    float normalStrength = 1.0f;
    float roughness      = 0.5f;
    float metallic       = 0.0f;
    float ao             = 1.0f;
};

struct DirectionalLight {
    glm::vec3 direction = glm::normalize(glm::vec3(-0.4f, -0.8f, -0.3f)); // Direction light travels
    glm::vec3 color     = glm::vec3(1.0f, 0.96f, 0.90f);
    float intensity     = 2.5f;
};

struct Prop
{
    std::string name;
    std::filesystem::path meshPath; // Full path used as key in AssetCache
    Transform transform;
    PhysicsBody physics;
    MaterialData material;
};

struct Scene 
{
    EngineMode mode = EngineMode::EDIT;
    ViewportDebugMode debugView = ViewportDebugMode::LIT;
    TransformTool activeTool = TransformTool::TRANSLATE;
    int selectedPropIndex = -1; //-1 means nothing selected

    //Built in editor asset vs external user project workspace assets
    std::filesystem::path engineAssetDir = "assets";
    std::filesystem::path workspaceRoot;
    std::filesystem::path contentDir;
    std::filesystem::path currentBrowserDir;

    std::vector<Prop> props;
    DirectionalLight sun;
    PostProcessSettings postProcess;

    //global world forces
    glm::vec3 gravity = glm::vec3(0.0f, -9.81f, 0.0f);
    glm::vec3 windForce = glm::vec3(0.0f, 0.0f, 0.0f);
};