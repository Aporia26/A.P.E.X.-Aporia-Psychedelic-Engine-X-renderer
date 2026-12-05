#include "renderer/Shader.h"

#include <fstream>
#include <sstream>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include "app/Log.h"

Shader::~Shader() {
    Destroy();
}

static bool ReadTextFile(const std::string& path, std::string& outText) {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        APEX_ERROR("[Shader] Failed to open file: {}", path);
        return false;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    outText = ss.str();
    return true;
}

unsigned int Shader::CompileStage(unsigned int type, const std::string& source, const std::string& label) {
    unsigned int shader = glCreateShader(type);
    const char* srcPtr = source.c_str();
    glShaderSource(shader, 1, &srcPtr, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
        APEX_ERROR("[Shader] {} compile error:\n{}", label, infoLog);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertCode, fragCode;
    if (!ReadTextFile(vertexPath, vertCode) || !ReadTextFile(fragmentPath, fragCode)) {
        return false;
    }

    unsigned int vert = CompileStage(GL_VERTEX_SHADER, vertCode, vertexPath);
    if (!vert) return false;

    unsigned int frag = CompileStage(GL_FRAGMENT_SHADER, fragCode, fragmentPath);
    if (!frag) {
        glDeleteShader(vert);
        return false;
    }

    unsigned int program = glCreateProgram();
    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glLinkProgram(program);

    int linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char infoLog[1024];
        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
        APEX_ERROR("[Shader] Link error ({} + {}):\n{}", vertexPath, fragmentPath, infoLog);
        glDeleteShader(vert);
        glDeleteShader(frag);
        glDeleteProgram(program);
        return false;
    }

    glDeleteShader(vert);
    glDeleteShader(frag);

    Destroy();
    m_ProgramID = program;
    APEX_INFO("[Shader] Loaded program: {} + {}", vertexPath, fragmentPath);
    return true;
}

void Shader::Bind() const {
    if (m_ProgramID != 0) {
        glUseProgram(m_ProgramID);
    }
}

void Shader::Unbind() const {
    glUseProgram(0);
}

void Shader::Destroy() {
    if (m_ProgramID != 0) {
        glDeleteProgram(m_ProgramID);
        m_ProgramID = 0;
    }
}

void Shader::SetInt(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(m_ProgramID, name.c_str()), value);
}

void Shader::SetFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(m_ProgramID, name.c_str()), value);
}

void Shader::SetBool(const std::string& name, bool value) const
{
    glUniform1i(glGetUniformLocation(m_ProgramID, name.c_str()), value ? 1 : 0);
}

void Shader::SetVec2(const std::string& name, const glm::vec2& value) const
{
    glUniform2fv(glGetUniformLocation(m_ProgramID, name.c_str()), 1, glm::value_ptr(value));
}


void Shader::SetVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(m_ProgramID, name.c_str()), 1, glm::value_ptr(value));
}

void Shader::SetVec4(const std::string& name, const glm::vec4& value) const {
    glUniform4fv(glGetUniformLocation(m_ProgramID, name.c_str()), 1, glm::value_ptr(value));
}

void Shader::SetMat4(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(m_ProgramID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}