#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "renderer/AssetCache.h"

#include <vector>
#include <glad/glad.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "app/Log.h"

struct VertexPNUT {          // 0=pos, 1=normal, 2=uv, 3=tangent
    float px, py, pz;
    float nx, ny, nz;
    float u, v;
    float tx, ty, tz;
};

static std::string NormalizeKey(const std::filesystem::path& p) 
{
    std::error_code ec;
    auto absPath = std::filesystem::weakly_canonical(p, ec);
    return (ec ? p.lexically_normal() : absPath).generic_string();
}

AssetCache::~AssetCache() 
{
    Clear();
}

Mesh AssetCache::UploadMeshToGPU(const float* vertices, size_t floatCount, const unsigned int* indices, size_t indexCount) 
{
    Mesh mesh{};
    mesh.indexCount = static_cast<int>(indexCount);

    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);
    glGenBuffers(1, &mesh.EBO);

    glBindVertexArray(mesh.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(floatCount * sizeof(float)), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(indexCount * sizeof(unsigned int)), indices, GL_STATIC_DRAW);

    constexpr GLsizei stride = sizeof(VertexPNUT);
    // location 0: position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(0));
    // location 1: normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(3 * sizeof(float)));
    // location 2: uv
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(6 * sizeof(float)));
    // location 3: tangent
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(8 * sizeof(float)));

    glBindVertexArray(0);
    return mesh;
}

const Mesh* AssetCache::GetOrCreateCubeMesh() {
    constexpr const char* kCubeKey = "__builtin_cube__";
    auto it = m_Meshes.find(kCubeKey);
    if (it != m_Meshes.end()) {
        return &it->second;
    }

    // Unit cube (-0.5 to +0.5) with normals, UVs, and tangents
    const std::vector<VertexPNUT> verts = {
        // Front (+Z)
        {-0.5f,-0.5f, 0.5f,  0,0,1, 0,0, 1,0,0}, { 0.5f,-0.5f, 0.5f,  0,0,1, 1,0, 1,0,0},
        { 0.5f, 0.5f, 0.5f,  0,0,1, 1,1, 1,0,0}, {-0.5f, 0.5f, 0.5f,  0,0,1, 0,1, 1,0,0},
        // Back (-Z)
        { 0.5f,-0.5f,-0.5f,  0,0,-1, 0,0, -1,0,0}, {-0.5f,-0.5f,-0.5f,  0,0,-1, 1,0, -1,0,0},
        {-0.5f, 0.5f,-0.5f,  0,0,-1, 1,1, -1,0,0}, { 0.5f, 0.5f,-0.5f,  0,0,-1, 0,1, -1,0,0},
        // Left (-X)
        {-0.5f,-0.5f,-0.5f, -1,0,0, 0,0, 0,0,1}, {-0.5f,-0.5f, 0.5f, -1,0,0, 1,0, 0,0,1},
        {-0.5f, 0.5f, 0.5f, -1,0,0, 1,1, 0,0,1}, {-0.5f, 0.5f,-0.5f, -1,0,0, 0,1, 0,0,1},
        // Right (+X)
        { 0.5f,-0.5f, 0.5f,  1,0,0, 0,0, 0,0,-1}, { 0.5f,-0.5f,-0.5f,  1,0,0, 1,0, 0,0,-1},
        { 0.5f, 0.5f,-0.5f,  1,0,0, 1,1, 0,0,-1}, { 0.5f, 0.5f, 0.5f,  1,0,0, 0,1, 0,0,-1},
        // Top (+Y)
        {-0.5f, 0.5f, 0.5f,  0,1,0, 0,0, 1,0,0}, { 0.5f, 0.5f, 0.5f,  0,1,0, 1,0, 1,0,0},
        { 0.5f, 0.5f,-0.5f,  0,1,0, 1,1, 1,0,0}, {-0.5f, 0.5f,-0.5f,  0,1,0, 0,1, 1,0,0},
        // Bottom (-Y)
        {-0.5f,-0.5f,-0.5f,  0,-1,0, 0,0, 1,0,0}, { 0.5f,-0.5f,-0.5f,  0,-1,0, 1,0, 1,0,0},
        { 0.5f,-0.5f, 0.5f,  0,-1,0, 1,1, 1,0,0}, {-0.5f,-0.5f, 0.5f,  0,-1,0, 0,1, 1,0,0},
    };

    std::vector<unsigned int> indices;
    indices.reserve(36);
    for (unsigned int face = 0; face < 6; ++face) {
        unsigned int base = face * 4;
        indices.push_back(base + 0);
        indices.push_back(base + 1);
        indices.push_back(base + 2);
        indices.push_back(base + 2);
        indices.push_back(base + 3);
        indices.push_back(base + 0);
    }

    Mesh cube = UploadMeshToGPU(
        reinterpret_cast<const float*>(verts.data()),
        verts.size() * (sizeof(VertexPNUT) / sizeof(float)),
        indices.data(),
        indices.size()
    );

    auto [inserted, _] = m_Meshes.emplace(kCubeKey, cube);
    return &inserted->second;
}

const Mesh* AssetCache::GetOrLoadMesh(const std::filesystem::path& path) {
    if (path.empty()) return nullptr;

    std::string key = NormalizeKey(path);
    auto existing = m_Meshes.find(key);
    if (existing != m_Meshes.end()) {
        return &existing->second;
    }

    Assimp::Importer importer;
    const aiScene* ai = importer.ReadFile(
        key,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_CalcTangentSpace |
        aiProcess_FlipUVs
    );

    if (!ai || (ai->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !ai->mRootNode || ai->mNumMeshes == 0) {
        APEX_ERROR("[AssetCache] Assimp failed to load mesh '{}': {}", key, importer.GetErrorString());
        return nullptr;
    }

    std::vector<VertexPNUT> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int m = 0; m < ai->mNumMeshes; ++m) {
        const aiMesh* sub = ai->mMeshes[m];
        unsigned int vertexOffset = static_cast<unsigned int>(vertices.size());

        for (unsigned int v = 0; v < sub->mNumVertices; ++v) {
            VertexPNUT vert{};
            vert.px = sub->mVertices[v].x;
            vert.py = sub->mVertices[v].y;
            vert.pz = sub->mVertices[v].z;

            if (sub->HasNormals()) {
                vert.nx = sub->mNormals[v].x;
                vert.ny = sub->mNormals[v].y;
                vert.nz = sub->mNormals[v].z;
            }
            if (sub->HasTextureCoords(0)) {
                vert.u = sub->mTextureCoords[0][v].x;
                vert.v = sub->mTextureCoords[0][v].y;
            }
            if (sub->HasTangentsAndBitangents()) {
                vert.tx = sub->mTangents[v].x;
                vert.ty = sub->mTangents[v].y;
                vert.tz = sub->mTangents[v].z;
            }
            vertices.push_back(vert);
        }

        for (unsigned int f = 0; f < sub->mNumFaces; ++f) {
            const aiFace& face = sub->mFaces[f];
            for (unsigned int i = 0; i < face.mNumIndices; ++i) {
                indices.push_back(vertexOffset + face.mIndices[i]);
            }
        }
    }

    if (vertices.empty() || indices.empty()) {
        APEX_WARN("[AssetCache] Mesh '{}' had no geometry data", key);
        return nullptr;
    }

    Mesh uploaded = UploadMeshToGPU(
        reinterpret_cast<const float*>(vertices.data()),
        vertices.size() * (sizeof(VertexPNUT) / sizeof(float)),
        indices.data(),
        indices.size()
    );

    auto [inserted, _] = m_Meshes.emplace(key, uploaded);
    APEX_INFO("[AssetCache] Loaded mesh '{}' ({} indices)", key, inserted->second.indexCount);
    return &inserted->second;
}

unsigned int AssetCache::GetOrLoadTexture(const std::filesystem::path& path, bool srgb) {
    if (path.empty()) return 0;

    std::string key = NormalizeKey(path);
    auto existing = m_Textures.find(key);
    if (existing != m_Textures.end()) {
        return existing->second;
    }

    stbi_set_flip_vertically_on_load(1);

    int width = 0, height = 0, channels = 0;
    unsigned char* data = stbi_load(key.c_str(), &width, &height, &channels, 0);
    if (!data) {
        APEX_ERROR("[AssetCache] Failed to load texture '{}': {}", key, stbi_failure_reason());
        return 0;
    }

    GLenum internalFormat = GL_RGB;
    GLenum dataFormat = GL_RGB;
    if (channels == 1) {
        internalFormat = GL_RED;
        dataFormat = GL_RED;
    } else if (channels == 3) {
        internalFormat = srgb ? GL_SRGB : GL_RGB;
        dataFormat = GL_RGB;
    } else if (channels == 4) {
        internalFormat = srgb ? GL_SRGB_ALPHA : GL_RGBA;
        dataFormat = GL_RGBA;
    }

    unsigned int texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);

    m_Textures.emplace(key, texID);
    APEX_INFO("[AssetCache] Loaded texture '{}' ({}x{}, ch={})", key, width, height, channels);
    return texID;
}

static unsigned int Create1x1Texture(unsigned char r, unsigned char g, unsigned char b) {
    unsigned int id = 0;
    unsigned char data[4] = { r, g, b, 255 };
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    return id;
}

unsigned int AssetCache::GetWhiteTexture() {
    if (m_WhiteTex == 0) m_WhiteTex = Create1x1Texture(255, 255, 255);
    return m_WhiteTex;
}

unsigned int AssetCache::GetFlatNormalTexture() {
    if (m_FlatNormalTex == 0) m_FlatNormalTex = Create1x1Texture(128, 128, 255);
    return m_FlatNormalTex;
}


void AssetCache::Clear() {
    for (auto& [key, texID] : m_Textures) {
        if (texID != 0) {
            glDeleteTextures(1, &texID);
        }
    }
    m_Textures.clear();

    for (auto& [key, mesh] : m_Meshes) {
        if (mesh.EBO != 0) glDeleteBuffers(1, &mesh.EBO);
        if (mesh.VBO != 0) glDeleteBuffers(1, &mesh.VBO);
        if (mesh.VAO != 0) glDeleteVertexArrays(1, &mesh.VAO);
    }
    m_Meshes.clear();
}