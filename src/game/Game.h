#pragma once

#include "engine/core/Application.h"
#include "framework/GameLoop.h"
#include <memory>

class Game : public Engine::Application {
public:
    Game();
    ~Game() override = default;

protected:
    void OnInit() override;
    void OnUpdate(float deltaTime) override;
    void OnRender() override;
    void OnImGui() override;
    void OnShutdown() override;

private:
    Framework::GameLoop m_GameLoop;
    float m_FrameTime = 0.0f;
    int m_FrameCount = 0;
    float m_FPS = 0.0f;
};
