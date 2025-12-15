#include "engine/core/Application.h"
#include "engine/core/Window.h"
#include "engine/core/Timer.h"
#include "engine/core/Logger.h"
#include "engine/input/InputManager.h"
#include "engine/graphics/Renderer.h"
#include "engine/graphics/ImGuiBgfx.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>

namespace Engine {

Application* Application::s_Instance = nullptr;

Application::Application(const ApplicationConfig& config)
    : m_Config(config)
{
    ENGINE_ASSERT(!s_Instance, "Application already exists!");
    s_Instance = this;
}

Application::~Application()
{
    s_Instance = nullptr;
}

void Application::Initialize()
{
    Logger::Init();
    LOG_INFO("Initializing Console Engine...");

    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD)) {
        LOG_ERROR("Failed to initialize SDL: {}", SDL_GetError());
        return;
    }

    // Create window
    m_Window = std::make_unique<Window>(m_Config.title, m_Config.width, m_Config.height);
    
    // Create input manager
    m_Input = std::make_unique<InputManager>();

    // Create renderer
    m_Renderer = std::make_unique<Renderer>(*m_Window);

    // Setup ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    
    ImGui::StyleColorsDark();
    ImGui_ImplSDL3_InitForOther(m_Window->GetNativeHandle());

    // Initialize ImGui bgfx backend (this also builds the font atlas)
    ImGuiBgfx::Init();

    m_Running = true;
    OnInit();

    LOG_INFO("Engine initialized successfully!");
}

void Application::Shutdown()
{
    LOG_INFO("Shutting down Console Engine...");
    
    OnShutdown();

    ImGuiBgfx::Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    m_Renderer.reset();
    m_Input.reset();
    m_Window.reset();

    SDL_Quit();
    
    LOG_INFO("Engine shutdown complete.");
}

void Application::Run()
{
    Initialize();

    Timer timer;
    float deltaTime = 0.0f;

    while (m_Running) {
        deltaTime = timer.Tick();

        // Update input state (save previous state before processing new events)
        m_Input->Update();

        ProcessEvents();
        
        // Skip rendering when minimized
        if (m_Minimized) {
            continue;
        }

        // Start ImGui frame
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // Update
        OnUpdate(deltaTime);

        // ImGui
        OnImGui();

        // Render
        ImGui::Render();
        m_Renderer->BeginFrame();
        OnRender();
        ImGuiBgfx::RenderDrawData(ImGui::GetDrawData());
        m_Renderer->EndFrame();
    }

    Shutdown();
}

void Application::Quit()
{
    m_Running = false;
}

void Application::ProcessEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);

        switch (event.type) {
            case SDL_EVENT_QUIT:
                Quit();
                break;
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                Quit();
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                m_Window->SetSize(event.window.data1, event.window.data2);
                m_Renderer->OnResize(event.window.data1, event.window.data2);
                break;
            case SDL_EVENT_WINDOW_MINIMIZED:
                m_Minimized = true;
                break;
            case SDL_EVENT_WINDOW_RESTORED:
                m_Minimized = false;
                break;
            default:
                m_Input->ProcessEvent(event);
                break;
        }
    }
}

} // namespace Engine
