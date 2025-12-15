#pragma once

#include <memory>
#include <vector>
#include <stack>

namespace Framework {

class Scene;

class GameLoop {
public:
    GameLoop() = default;
    ~GameLoop() = default;

    // Scene management
    void PushScene(std::shared_ptr<Scene> scene);
    void PopScene();
    void SwitchScene(std::shared_ptr<Scene> scene);
    
    Scene* GetCurrentScene();
    
    // Update all active scenes
    void Update(float deltaTime);
    void Render();
    void ImGui();

    // Check if there are any scenes
    bool HasScenes() const { return !m_SceneStack.empty(); }

private:
    std::stack<std::shared_ptr<Scene>> m_SceneStack;
    std::shared_ptr<Scene> m_PendingScene;
    bool m_PopPending = false;
};

} // namespace Framework
