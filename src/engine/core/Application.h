#pragma once

#include <string>
#include <memory>

namespace Engine {

struct ApplicationConfig {
    std::string title = "Console Engine";
    int width = 1280;
    int height = 720;
    bool vsync = true;
    bool fullscreen = false;
};

class Window;
class InputManager;
class Renderer;

class Application {
public:
    Application(const ApplicationConfig& config = {});
    virtual ~Application();

    // Non-copyable
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // Run the application main loop
    void Run();

    // Called to request application shutdown
    void Quit();

    // Getters
    Window& GetWindow() { return *m_Window; }
    InputManager& GetInput() { return *m_Input; }
    Renderer& GetRenderer() { return *m_Renderer; }

    bool IsRunning() const { return m_Running; }

    static Application& Get() { return *s_Instance; }

protected:
    // Override these in your game
    virtual void OnInit() {}
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}
    virtual void OnImGui() {}
    virtual void OnShutdown() {}

private:
    void Initialize();
    void Shutdown();
    void ProcessEvents();

private:
    ApplicationConfig m_Config;
    bool m_Running = false;
    bool m_Minimized = false;

    std::unique_ptr<Window> m_Window;
    std::unique_ptr<InputManager> m_Input;
    std::unique_ptr<Renderer> m_Renderer;

    static Application* s_Instance;
};

} // namespace Engine
