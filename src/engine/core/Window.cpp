#include "engine/core/Window.h"
#include "engine/core/Logger.h"

#include <SDL3/SDL.h>

namespace Engine {

Window::Window(const std::string& title, int width, int height)
    : m_Title(title), m_Width(width), m_Height(height)
{
    Uint32 flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;

    m_Window = SDL_CreateWindow(
        title.c_str(),
        width,
        height,
        flags
    );

    if (!m_Window) {
        LOG_ERROR("Failed to create window: {}", SDL_GetError());
        return;
    }

    LOG_INFO("Window created: {} ({}x{})", title, width, height);
}

Window::~Window()
{
    if (m_Window) {
        SDL_DestroyWindow(m_Window);
        m_Window = nullptr;
    }
}

void Window::SetTitle(const std::string& title)
{
    m_Title = title;
    SDL_SetWindowTitle(m_Window, title.c_str());
}

void Window::SetSize(int width, int height)
{
    m_Width = width;
    m_Height = height;
}

void Window::Resize(int width, int height)
{
    m_Width = width;
    m_Height = height;
    SDL_SetWindowSize(m_Window, width, height);
}

void* Window::GetNativeWindowHandle() const
{
#ifdef _WIN32
    SDL_PropertiesID props = SDL_GetWindowProperties(m_Window);
    return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
#else
    return nullptr;
#endif
}

} // namespace Engine
