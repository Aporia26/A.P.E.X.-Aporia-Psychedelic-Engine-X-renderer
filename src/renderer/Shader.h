#pragma once

#include <string>
#include <glm/glm.hpp>

class Shader {
public:
    Shader() = default;
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    bool LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);
    void Bind() const;
    void Unbind() const;
    void Destroy();

    unsigned int GetID() const { return m_ProgramID; }
    bool IsValid() const { return m_ProgramID != 0; }

    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetBool(const std::string& name, bool value) const;
    void SetVec2(const std::string& name, const glm::vec2& value) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetVec4(const std::string& name, const glm::vec4& value) const;
    void SetMat4(const std::string& name, const glm::mat4& value) const;

private:
    unsigned int CompileStage(unsigned int type, const std::string& source, const std::string& label);
    unsigned int m_ProgramID = 0;
};