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
    
    void SetPlaying(bool playing) { m_IsPlaying = playing; }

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

        // Only allow player controls in Play mode
        if (m_IsPlaying) {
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
    }

    void OnRender() override
    {
        m_ShapeRenderer.Begin();
        
        // Render all entities with colliders
        auto& entities = GetEntities();
        for (const auto& entity : entities) {
            if (!entity->IsActive()) continue;
            
            // Render BoxCollider2D entities
            if (auto* boxCollider = entity->GetComponent<Framework::BoxCollider2D>()) {
                float halfWidth = boxCollider->GetWidth() / 2.0f;
                float halfHeight = boxCollider->GetHeight() / 2.0f;
                
                // Different colors based on entity name/type
                Engine::Color color = Engine::Color::White();
                if (entity->GetName() == "Player") {
                    color = Engine::Color::Red();
                } else if (entity->GetName() == "Wall") {
                    color = Engine::Color::Green();
                } else {
                    color = Engine::Color::Blue();
                }
                
                m_ShapeRenderer.DrawRect(
                    entity->GetTransform().x - halfWidth,
                    entity->GetTransform().y - halfHeight,
                    boxCollider->GetWidth(),
                    boxCollider->GetHeight(),
                    color
                );
            }
            
            // Render CircleCollider2D entities (as circles)
            if (auto* circleCollider = entity->GetComponent<Framework::CircleCollider2D>()) {
                // For now, draw as a square since we don't have circle drawing
                float radius = circleCollider->GetRadius();
                Engine::Color color = {1.0f, 1.0f, 0.0f, 1.0f}; // Yellow
                
                m_ShapeRenderer.DrawRect(
                    entity->GetTransform().x - radius,
                    entity->GetTransform().y - radius,
                    radius * 2.0f,
                    radius * 2.0f,
                    color
                );
            }
        }
        
        m_ShapeRenderer.End();
    }

    void OnImGui() override
    {
        auto player = FindEntity("Player");
        if (player) {
            ImGui::Begin("Player Debug");
            ImGui::Text("Position: (%.1f, %.1f)", 
                player->GetTransform().x, 
                player->GetTransform().y);
                ImGui::DragFloat("X", &player->GetTransform().x, 0.0f, 1280.0f);
                ImGui::DragFloat("Y", &player->GetTransform().y, 0.0f, 720.0f);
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
    bool m_IsPlaying = false;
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
#ifdef ENABLE_EDITOR
    // Render editor UI
    m_EditorUI.Render(&m_GameLoop, m_FPS);
    
    // Update scene's play state
    if (auto* scene = m_GameLoop.GetCurrentScene()) {
        if (auto* mainScene = dynamic_cast<MainScene*>(scene)) {
            mainScene->SetPlaying(m_EditorUI.IsPlaying());
        }
    }

    // Let the current scene render its ImGui only in Edit mode
    if (!m_EditorUI.IsPlaying()) {
        m_GameLoop.ImGui();
    }
#else
    // In exported builds, always enable play mode and no editor UI
    if (auto* scene = m_GameLoop.GetCurrentScene()) {
        if (auto* mainScene = dynamic_cast<MainScene*>(scene)) {
            mainScene->SetPlaying(true);
        }
    }
#endif
}

void Game::OnShutdown()
{
    LOG_INFO("Game shutting down...");
    
    // Pop all scenes
    while (m_GameLoop.HasScenes()) {
        m_GameLoop.PopScene();
    }
}
