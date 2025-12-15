#include "ShapeRenderer.h"
#include "engine/core/Logger.h"

#include <bgfx/bgfx.h>
#include <bx/math.h>
#include <cmath>

namespace Engine {

// Vertex layout
bgfx::VertexLayout Vertex2D::Layout;

void Vertex2D::Init()
{
    Layout
        .begin()
        .add(bgfx::Attrib::Position, 2, bgfx::AttribType::Float)
        .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
        .end();
}

ShapeRenderer::ShapeRenderer()
{
    m_Vertices.reserve(MAX_VERTICES);
    m_Indices.reserve(MAX_INDICES);
}

ShapeRenderer::~ShapeRenderer()
{
    Shutdown();
}

void ShapeRenderer::Init(uint32_t screenWidth, uint32_t screenHeight)
{
    if (m_Initialized) return;

    m_ScreenWidth = screenWidth;
    m_ScreenHeight = screenHeight;

    // Initialize 2D vertex layout (position + color)
    Vertex2D::Layout
        .begin()
        .add(bgfx::Attrib::Position, 2, bgfx::AttribType::Float)
        .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
        .end();

    m_Initialized = true;
    LOG_INFO("ShapeRenderer initialized ({}x{})", screenWidth, screenHeight);
}

void ShapeRenderer::Shutdown()
{
    if (!m_Initialized) return;

    if (bgfx::isValid(m_VB)) {
        bgfx::destroy(m_VB);
        m_VB = BGFX_INVALID_HANDLE;
    }
    if (bgfx::isValid(m_IB)) {
        bgfx::destroy(m_IB);
        m_IB = BGFX_INVALID_HANDLE;
    }
    if (bgfx::isValid(m_Program)) {
        bgfx::destroy(m_Program);
        m_Program = BGFX_INVALID_HANDLE;
    }

    m_Initialized = false;
}

void ShapeRenderer::OnResize(uint32_t width, uint32_t height)
{
    m_ScreenWidth = width;
    m_ScreenHeight = height;
}

void ShapeRenderer::Begin()
{
    m_Vertices.clear();
    m_Indices.clear();
}

void ShapeRenderer::End()
{
    Flush();
}

void ShapeRenderer::Flush()
{
    if (m_Vertices.empty()) return;

    // For now, use bgfx's debug text to draw colored blocks
    // Each character in debug text is 8x16 pixels
    // This is a simple visualization - for production, use proper shaders
    
    for (size_t i = 0; i + 5 < m_Indices.size(); i += 6) {
        // Get the first vertex of the quad (top-left)
        const auto& v = m_Vertices[m_Indices[i]];
        
        // Extract color components from ABGR
        uint8_t r = (v.abgr >> 0) & 0xFF;
        uint8_t g = (v.abgr >> 8) & 0xFF;
        uint8_t b = (v.abgr >> 16) & 0xFF;
        
        // Find the dimensions
        const auto& v2 = m_Vertices[m_Indices[i + 2]];  // bottom-right
        float width = v2.x - v.x;
        float height = v2.y - v.y;
        
        // Convert to character cells (debug text is 8x16)
        int cellX = int(v.x) / 8;
        int cellY = int(v.y) / 16;
        int cellW = int(width) / 8;
        int cellH = int(height) / 16;
        
        if (cellW < 1) cellW = 1;
        if (cellH < 1) cellH = 1;
        
        // Create color attribute (foreground and background)
        // Format: 0xBF where B = background, F = foreground
        // We'll use the color to pick an attribute
        uint8_t attr;
        if (r > 128 && g < 128 && b < 128) {
            attr = 0x4F;  // Red background
        } else if (g > 128 && r < 128 && b < 128) {
            attr = 0x2F;  // Green background
        } else if (b > 128 && r < 128 && g < 128) {
            attr = 0x1F;  // Blue background
        } else if (r > 128 && g > 128 && b < 128) {
            attr = 0x6F;  // Yellow background
        } else if (r > 128 && g < 128 && b > 128) {
            attr = 0x5F;  // Magenta background
        } else if (r < 128 && g > 128 && b > 128) {
            attr = 0x3F;  // Cyan background
        } else if (r > 128 && g > 128 && b > 128) {
            attr = 0x7F;  // White background
        } else {
            attr = 0x0F;  // Black background, white foreground
        }
        
        // Draw filled rectangle using solid block characters
        for (int cy = 0; cy < cellH && (cellY + cy) < 45; cy++) {
            for (int cx = 0; cx < cellW && (cellX + cx) < 160; cx++) {
                bgfx::dbgTextPrintf(cellX + cx, cellY + cy, attr, " ");
            }
        }
    }

    m_Vertices.clear();
    m_Indices.clear();
}

uint32_t ShapeRenderer::ColorToABGR(const Color& color)
{
    return (uint32_t(color.a * 255) << 24) |
           (uint32_t(color.b * 255) << 16) |
           (uint32_t(color.g * 255) << 8) |
           (uint32_t(color.r * 255));
}

void ShapeRenderer::DrawRect(float x, float y, float width, float height, const Color& color)
{
    if (m_Vertices.size() + 4 > MAX_VERTICES || m_Indices.size() + 6 > MAX_INDICES) {
        Flush();
    }

    uint32_t abgr = ColorToABGR(color);
    uint16_t baseIndex = static_cast<uint16_t>(m_Vertices.size());

    // Add vertices (top-left, top-right, bottom-right, bottom-left)
    m_Vertices.push_back({x, y, abgr});
    m_Vertices.push_back({x + width, y, abgr});
    m_Vertices.push_back({x + width, y + height, abgr});
    m_Vertices.push_back({x, y + height, abgr});

    // Add indices (two triangles)
    m_Indices.push_back(baseIndex + 0);
    m_Indices.push_back(baseIndex + 1);
    m_Indices.push_back(baseIndex + 2);
    m_Indices.push_back(baseIndex + 0);
    m_Indices.push_back(baseIndex + 2);
    m_Indices.push_back(baseIndex + 3);
}

void ShapeRenderer::DrawRect(float x, float y, float width, float height, const Color& color, float rotation)
{
    if (m_Vertices.size() + 4 > MAX_VERTICES || m_Indices.size() + 6 > MAX_INDICES) {
        Flush();
    }

    uint32_t abgr = ColorToABGR(color);
    uint16_t baseIndex = static_cast<uint16_t>(m_Vertices.size());

    // Center of rotation
    float cx = x + width * 0.5f;
    float cy = y + height * 0.5f;

    float cosR = std::cos(rotation);
    float sinR = std::sin(rotation);

    auto rotatePoint = [&](float px, float py) -> std::pair<float, float> {
        float dx = px - cx;
        float dy = py - cy;
        return {
            cx + dx * cosR - dy * sinR,
            cy + dx * sinR + dy * cosR
        };
    };

    auto [x0, y0] = rotatePoint(x, y);
    auto [x1, y1] = rotatePoint(x + width, y);
    auto [x2, y2] = rotatePoint(x + width, y + height);
    auto [x3, y3] = rotatePoint(x, y + height);

    m_Vertices.push_back({x0, y0, abgr});
    m_Vertices.push_back({x1, y1, abgr});
    m_Vertices.push_back({x2, y2, abgr});
    m_Vertices.push_back({x3, y3, abgr});

    m_Indices.push_back(baseIndex + 0);
    m_Indices.push_back(baseIndex + 1);
    m_Indices.push_back(baseIndex + 2);
    m_Indices.push_back(baseIndex + 0);
    m_Indices.push_back(baseIndex + 2);
    m_Indices.push_back(baseIndex + 3);
}

void ShapeRenderer::DrawRectOutline(float x, float y, float width, float height, const Color& color, float thickness)
{
    // Top edge
    DrawRect(x, y, width, thickness, color);
    // Bottom edge
    DrawRect(x, y + height - thickness, width, thickness, color);
    // Left edge
    DrawRect(x, y + thickness, thickness, height - 2 * thickness, color);
    // Right edge
    DrawRect(x + width - thickness, y + thickness, thickness, height - 2 * thickness, color);
}

void ShapeRenderer::DrawLine(float x1, float y1, float x2, float y2, const Color& color, float thickness)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = std::sqrt(dx * dx + dy * dy);
    
    if (length < 0.001f) return;
    
    float nx = -dy / length * thickness * 0.5f;
    float ny = dx / length * thickness * 0.5f;

    if (m_Vertices.size() + 4 > MAX_VERTICES || m_Indices.size() + 6 > MAX_INDICES) {
        Flush();
    }

    uint32_t abgr = ColorToABGR(color);
    uint16_t baseIndex = static_cast<uint16_t>(m_Vertices.size());

    m_Vertices.push_back({x1 + nx, y1 + ny, abgr});
    m_Vertices.push_back({x1 - nx, y1 - ny, abgr});
    m_Vertices.push_back({x2 - nx, y2 - ny, abgr});
    m_Vertices.push_back({x2 + nx, y2 + ny, abgr});

    m_Indices.push_back(baseIndex + 0);
    m_Indices.push_back(baseIndex + 1);
    m_Indices.push_back(baseIndex + 2);
    m_Indices.push_back(baseIndex + 0);
    m_Indices.push_back(baseIndex + 2);
    m_Indices.push_back(baseIndex + 3);
}

} // namespace Engine
