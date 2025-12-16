#pragma once

#include "engine/core/Application.h"
#include "framework/GameLoop.h"

#ifdef ENABLE_EDITOR
#include "editor/EditorUI.h"
#endif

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
#ifdef ENABLE_EDITOR
    Editor::EditorUI m_EditorUI;
#endif
    float m_FrameTime = 0.0f;
    int m_FrameCount = 0;
    float m_FPS = 0.0f;
};
