#pragma once

#include "Renderer.h"
#include <bgfx/bgfx.h>
#include <vector>

namespace Engine {

// Simple 2D vertex with position and color
struct Vertex2D {
    float x, y;
    uint32_t abgr;

    static void Init();
    static bgfx::VertexLayout Layout;
};

class ShapeRenderer {
public:
    ShapeRenderer();
    ~ShapeRenderer();

    // Non-copyable
    ShapeRenderer(const ShapeRenderer&) = delete;
    ShapeRenderer& operator=(const ShapeRenderer&) = delete;

    // Call once after bgfx is initialized
    void Init(uint32_t screenWidth, uint32_t screenHeight);
    void Shutdown();

    // Call when window resizes
    void OnResize(uint32_t width, uint32_t height);

    // Begin/end batch rendering
    void Begin();
    void End();

    // Draw a filled rectangle
    void DrawRect(float x, float y, float width, float height, const Color& color);
    
    // Draw a filled rectangle with rotation (angle in radians)
    void DrawRect(float x, float y, float width, float height, const Color& color, float rotation);

    // Draw rectangle outline
    void DrawRectOutline(float x, float y, float width, float height, const Color& color, float thickness = 1.0f);

    // Draw a line
    void DrawLine(float x1, float y1, float x2, float y2, const Color& color, float thickness = 1.0f);

private:
    void Flush();
    uint32_t ColorToABGR(const Color& color);

private:
    static constexpr size_t MAX_VERTICES = 4096;
    static constexpr size_t MAX_INDICES = 6144;

    std::vector<Vertex2D> m_Vertices;
    std::vector<uint16_t> m_Indices;

    bgfx::ProgramHandle m_Program = BGFX_INVALID_HANDLE;
    bgfx::DynamicVertexBufferHandle m_VB = BGFX_INVALID_HANDLE;
    bgfx::DynamicIndexBufferHandle m_IB = BGFX_INVALID_HANDLE;

    uint32_t m_ScreenWidth = 0;
    uint32_t m_ScreenHeight = 0;
    bool m_Initialized = false;
    bgfx::ViewId m_ViewId = 1;  // Use view 1 for 2D shapes
};

} // namespace Engine
