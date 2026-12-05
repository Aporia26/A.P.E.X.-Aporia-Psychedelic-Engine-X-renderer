#include "renderer/Framebuffer.h"
#include <glad/glad.h>
#include "app/Log.h"

Framebuffer::~Framebuffer()
{
    Destroy();
}

bool Framebuffer::Create(int width, int height)
{
    if(width <= 0 || height <= 0)
    {
        APEX_WARN("[Framebuffer] Invalid dimensions: {}x{}", width, height);
        return false;
    }

    Destroy();
    m_Width = width;
    m_Height = height;

    glGenFramebuffers(1, &m_FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_FBO);

    //HDR floatnig point color attachment
    glGenTextures(1, &m_ColorTex);
    glBindTexture(GL_TEXTURE_2D, m_ColorTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_Width, m_Height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ColorTex, 0);

    // Depth + stencil renderbuffer for 3D depth testing
    glGenRenderbuffers(1, &m_DepthRBO);
    glBindRenderbuffer(GL_RENDERBUFFER, m_DepthRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_Width, m_Height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_DepthRBO);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        APEX_ERROR("[Framebuffer] Framebuffer is not complete ({}x{})!", m_Width, m_Height);
        Destroy();
        return false;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return true;

}

void Framebuffer::Resize(int width, int height)
{
    if(width <= 0 || height <= 0) return;
    if(width == m_Width && height == m_Height && IsValid()) return;
    Create(width, height);
}

void Framebuffer::Bind() const
{
    if(m_FBO != 0)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_FBO);
        glViewport(0, 0, m_Width, m_Height);
    }
}

void Framebuffer::Unbind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Framebuffer::Destroy() {
    if (m_DepthRBO != 0) {
        glDeleteRenderbuffers(1, &m_DepthRBO);
        m_DepthRBO = 0;
    }
    if (m_ColorTex != 0) {
        glDeleteTextures(1, &m_ColorTex);
        m_ColorTex = 0;
    }
    if (m_FBO != 0) {
        glDeleteFramebuffers(1, &m_FBO);
        m_FBO = 0;
    }
    m_Width = 0;
    m_Height = 0;
}