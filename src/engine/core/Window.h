#pragma once

#include <string>

struct SDL_Window;

namespace Engine {

class Window {
public:
    Window(const std::string& title, int width, int height);
    ~Window();

    // Non-copyable
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }
    float GetAspectRatio() const { return static_cast<float>(m_Width) / static_cast<float>(m_Height); }

    bool IsMinimized() const { return m_Minimized; }
    bool IsFocused() const { return m_Focused; }

    void SetTitle(const std::string& title);
    void SetSize(int width, int height);  // Update internal size (e.g., after resize event)
    void Resize(int width, int height);   // Actually resize the window

    SDL_Window* GetNativeHandle() const { return m_Window; }
    void* GetNativeWindowHandle() const;

private:
    SDL_Window* m_Window = nullptr;
    std::string m_Title;
    int m_Width = 0;
    int m_Height = 0;
    bool m_Minimized = false;
    bool m_Focused = true;
};

} // namespace Engine
