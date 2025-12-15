#pragma once

#include <cstdint>

namespace Engine {

class Window;

struct Color {
    float r = 0.0f, g = 0.0f, b = 0.0f, a = 1.0f;
    
    static Color Black() { return {0.0f, 0.0f, 0.0f, 1.0f}; }
    static Color White() { return {1.0f, 1.0f, 1.0f, 1.0f}; }
    static Color Red() { return {1.0f, 0.0f, 0.0f, 1.0f}; }
    static Color Green() { return {0.0f, 1.0f, 0.0f, 1.0f}; }
    static Color Blue() { return {0.0f, 0.0f, 1.0f, 1.0f}; }
    static Color CornflowerBlue() { return {0.392f, 0.584f, 0.929f, 1.0f}; }
};

class Renderer {
public:
    Renderer(Window& window);
    ~Renderer();

    // Non-copyable
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void BeginFrame();
    void EndFrame();

    void SetClearColor(const Color& color);
    void SetViewport(int x, int y, int width, int height);

    void OnResize(int width, int height);

    // Stats
    uint32_t GetDrawCalls() const { return m_DrawCalls; }
    uint32_t GetTriangles() const { return m_Triangles; }

private:
    void InitBgfx(Window& window);
    void ShutdownBgfx();

private:
    uint32_t m_Width = 0;
    uint32_t m_Height = 0;
    Color m_ClearColor = Color::CornflowerBlue();

    uint32_t m_DrawCalls = 0;
    uint32_t m_Triangles = 0;

    bool m_Initialized = false;
};

} // namespace Engine
