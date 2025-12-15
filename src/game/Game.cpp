#include "Game.h"
#include "engine/core/Logger.h"
#include "engine/core/Window.h"
#include "engine/input/InputManager.h"
#include "engine/graphics/ShapeRenderer.h"
#include "framework/Scene.h"
#include "framework/Entity.h"
#include "framework/physics/collision2d/BoxCollider2D.h"

#include <imgui.h>

// Example scene
class MainScene : public Framework::Scene {
public:
    MainScene() : Scene("Main Scene") {}

    void OnCreate() override
    {
        LOG_INFO("MainScene created!");
        
        // Initialize the shape renderer
        auto& app = Engine::Application::Get();
        m_ShapeRenderer.Init(app.GetWindow().GetWidth(), app.GetWindow().GetHeight());
        
        // Create Player entity
        auto player = CreateEntity("Player");
        // Start overlapping with the wall for immediate collision logs
        player->GetTransform().x = 150.0f;
        player->GetTransform().y = 200.0f;

        // Attach a BoxCollider2D to Player
        {
            auto* playerCol = player->AddComponent<Framework::BoxCollider2D>();
            playerCol->SetSize(50.0f, 50.0f);
            playerCol->SetLayer(1);
            playerCol->SetMask(0xFFFFFFFFu);
            playerCol->SetTrigger(false);
            playerCol->SetCollisionSystem(&GetCollisionSystem());
        }

        // Create Wall entity (static box at 200,200 size 100x100)
        auto wall = CreateEntity("Wall");
        wall->GetTransform().x = 200.0f;
        wall->GetTransform().y = 200.0f;
        {
            auto* wallCol = wall->AddComponent<Framework::BoxCollider2D>();
            wallCol->SetSize(100.0f, 100.0f);
            wallCol->SetLayer(2); // different layer to show mask works; player mask allows all
            wallCol->SetMask(0xFFFFFFFFu);
            wallCol->SetStatic(true);
            wallCol->SetTrigger(false);
            wallCol->SetCollisionSystem(&GetCollisionSystem());
        }
    }

    void OnUpdate(float deltaTime) override
    {
        Scene::OnUpdate(deltaTime);

        // Example: Move player with WASD
        auto player = FindEntity("Player");
        if (player) {
            auto& input = Engine::Application::Get().GetInput();
            float speed = 200.0f * deltaTime;

            if (input.IsKeyDown(Engine::KeyCode::W)) player->GetTransform().y -= speed;
            if (input.IsKeyDown(Engine::KeyCode::Up)) player->GetTransform().y -= speed;
            if (input.IsKeyDown(Engine::KeyCode::S)) player->GetTransform().y += speed;
            if (input.IsKeyDown(Engine::KeyCode::A)) player->GetTransform().x -= speed;
            if (input.IsKeyDown(Engine::KeyCode::D)) player->GetTransform().x += speed;
        }
    }

    void OnRender() override
    {
        // Render Player and Wall squares to match colliders
        auto player = FindEntity("Player");
        auto wall = FindEntity("Wall");
        if (player) {
            m_ShapeRenderer.Begin();
            
            // Draw a red square centered at player's collider center
            m_ShapeRenderer.DrawRect(
                player->GetTransform().x - 25.0f,
                player->GetTransform().y - 25.0f,
                50.0f,
                50.0f,
                Engine::Color::Red()
            );
            
            // Draw the wall as a green filled square to match collider
            if (wall) {
                m_ShapeRenderer.DrawRect(
                    wall->GetTransform().x - 50.0f,
                    wall->GetTransform().y - 50.0f,
                    100.0f, 100.0f,
                    Engine::Color::Green()
                );
            }
            
            // Draw a blue square with rotation
            static float rotation = 0.0f;
            rotation += 0.01f;
            m_ShapeRenderer.DrawRect(
                400.0f, 300.0f,
                80.0f, 80.0f,
                Engine::Color::Blue(),
                rotation
            );
            
            m_ShapeRenderer.End();
        }
    }

    void OnImGui() override
    {
        auto player = FindEntity("Player");
        if (player) {
            ImGui::Begin("Player Debug");
            ImGui::Text("Position: (%.1f, %.1f)", 
                player->GetTransform().x, 
                player->GetTransform().y);
            ImGui::SliderFloat("X", &player->GetTransform().x, 0.0f, 1280.0f);
            ImGui::SliderFloat("Y", &player->GetTransform().y, 0.0f, 720.0f);
            ImGui::Text("Move with WASD/Arrows to hit the wall.");
            ImGui::End();
        }
    }

    void OnDestroy() override
    {
        LOG_INFO("MainScene destroyed!");
        m_ShapeRenderer.Shutdown();
    }

private:
    Engine::ShapeRenderer m_ShapeRenderer;
};

Game::Game()
    : Application({"Testing", 1280, 720, true, false})
{
}

void Game::OnInit()
{
    LOG_INFO("Game initialized!");
    
    // Push the main scene
    m_GameLoop.PushScene(std::make_shared<MainScene>());
}

void Game::OnUpdate(float deltaTime)
{
    // Update FPS counter
    m_FrameTime += deltaTime;
    m_FrameCount++;
    if (m_FrameTime >= 1.0f) {
        m_FPS = static_cast<float>(m_FrameCount) / m_FrameTime;
        m_FrameTime = 0.0f;
        m_FrameCount = 0;
    }

    // Escape to quit
    if (GetInput().IsKeyPressed(Engine::KeyCode::Escape)) {
        Quit();
    }

    // Update game loop
    m_GameLoop.Update(deltaTime);
}

void Game::OnRender()
{
    m_GameLoop.Render();
}

void Game::OnImGui()
{
    // Engine debug window
    ImGui::Begin("Engine Stats");
    ImGui::Text("FPS: %.1f", m_FPS);
    ImGui::Text("Frame Time: %.3f ms", 1000.0f / m_FPS);
    ImGui::Separator();
    
    if (auto* scene = m_GameLoop.GetCurrentScene()) {
        ImGui::Text("Current Scene: %s", scene->GetName().c_str());
    }
    
    ImGui::End();

    // Let the current scene render its ImGui
    m_GameLoop.ImGui();
}

void Game::OnShutdown()
{
    LOG_INFO("Game shutting down...");
    
    // Pop all scenes
    while (m_GameLoop.HasScenes()) {
        m_GameLoop.PopScene();
    }
}
