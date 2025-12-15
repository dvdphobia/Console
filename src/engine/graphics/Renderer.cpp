#include "engine/graphics/Renderer.h"
#include "engine/core/Window.h"
#include "engine/core/Logger.h"

#include <bgfx/bgfx.h>
#include <bgfx/platform.h>

namespace Engine {

Renderer::Renderer(Window& window)
    : m_Width(window.GetWidth())
    , m_Height(window.GetHeight())
{
    InitBgfx(window);
}

Renderer::~Renderer()
{
    ShutdownBgfx();
}

void Renderer::InitBgfx(Window& window)
{
    // Call bgfx::renderFrame before bgfx::init to signal to bgfx not to create a render thread.
    // This is required for single-threaded configurations.
    bgfx::renderFrame();
    
    bgfx::Init init;
    
    // Auto-detect the best renderer
    init.type = bgfx::RendererType::Count;
    
    // Set platform data
    init.platformData.nwh = window.GetNativeWindowHandle();
    
    init.resolution.width = m_Width;
    init.resolution.height = m_Height;
    init.resolution.reset = BGFX_RESET_VSYNC;

    if (!bgfx::init(init)) {
        LOG_ERROR("Failed to initialize bgfx!");
        return;
    }

    // Enable debug text (disable stats to not interfere with ImGui)
    bgfx::setDebug(BGFX_DEBUG_TEXT);

    // Set view 0 clear state
    bgfx::setViewClear(0, 
        BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 
        0x6495EDFF,  // Cornflower blue
        1.0f, 
        0);

    bgfx::setViewRect(0, 0, 0, uint16_t(m_Width), uint16_t(m_Height));

    m_Initialized = true;
    
    const bgfx::Caps* caps = bgfx::getCaps();
    LOG_INFO("bgfx initialized with renderer: {}", bgfx::getRendererName(caps->rendererType));
}

void Renderer::ShutdownBgfx()
{
    if (m_Initialized) {
        bgfx::shutdown();
        m_Initialized = false;
    }
}

void Renderer::BeginFrame()
{
    m_DrawCalls = 0;
    m_Triangles = 0;

    // Clear debug text buffer - this must be called each frame to prevent flickering
    bgfx::dbgTextClear();

    // Touch view 0 to make sure it renders even if empty
    bgfx::touch(0);
}

void Renderer::EndFrame()
{
    // Submit frame to bgfx
    bgfx::frame();
}

void Renderer::SetClearColor(const Color& color)
{
    m_ClearColor = color;
    
    uint32_t rgba = 
        (uint32_t(color.r * 255) << 24) |
        (uint32_t(color.g * 255) << 16) |
        (uint32_t(color.b * 255) << 8) |
        (uint32_t(color.a * 255));

    bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, rgba, 1.0f, 0);
}

void Renderer::SetViewport(int x, int y, int width, int height)
{
    bgfx::setViewRect(0, uint16_t(x), uint16_t(y), uint16_t(width), uint16_t(height));
}

void Renderer::OnResize(int width, int height)
{
    if (width == 0 || height == 0) return;

    m_Width = width;
    m_Height = height;

    bgfx::reset(m_Width, m_Height, BGFX_RESET_VSYNC);
    bgfx::setViewRect(0, 0, 0, uint16_t(m_Width), uint16_t(m_Height));
}

} // namespace Engine
