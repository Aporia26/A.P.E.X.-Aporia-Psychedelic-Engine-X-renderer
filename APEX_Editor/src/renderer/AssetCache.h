#pragma once

#include <string>
#include <unordered_map>
#include <filesystem>
#include "app/SceneData.h"

class AssetCache
{
 public:
    ~AssetCache();

    const Mesh* GetOrLoadMesh(const std::filesystem::path& path);
    const Mesh* GetOrCreateCubeMesh();

    unsigned int GetOrLoadTexture(const std::filesystem::path& path, bool srgb = true);

    void Clear();

    //fallback
    unsigned int GetWhiteTexture();
    unsigned int GetFlatNormalTexture();


 private:
    Mesh UploadMeshToGPU(const float* vertices, size_t floatCount, const unsigned int* indices, size_t indexCount);

    std::unordered_map<std::string, Mesh> m_Meshes;
    std::unordered_map<std::string, unsigned int> m_Textures;

    unsigned int m_WhiteTex = 0; 
    unsigned int m_FlatNormalTex = 0;
};