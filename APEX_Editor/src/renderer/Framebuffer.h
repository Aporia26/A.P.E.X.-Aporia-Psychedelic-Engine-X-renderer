#pragma once

class Framebuffer
{
 public:
    Framebuffer() = default;
    ~Framebuffer();

    Framebuffer(const Framebuffer&) = delete;
    Framebuffer& operator=(const Framebuffer&) = delete;

    bool Create(int width, int height);
    void Resize(int width, int height);
    void Bind() const;
    void Unbind() const;
    void Destroy();

    unsigned int GetColorTexture() const { return m_ColorTex; }
    unsigned int GetFBO() const { return m_FBO; }
    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }
    bool IsValid() const { return m_FBO != 0 && m_ColorTex != 0; }
 private:
    unsigned int m_FBO = 0;
    unsigned int m_ColorTex = 0;
    unsigned int m_DepthRBO = 0;  // Depth + Stencil is RenderBuffer
    int m_Width = 0;
    int m_Height = 0;

};