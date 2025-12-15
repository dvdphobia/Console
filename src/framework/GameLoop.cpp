#include "framework/GameLoop.h"
#include "framework/Scene.h"

namespace Framework {

void GameLoop::PushScene(std::shared_ptr<Scene> scene)
{
    // Deactivate current scene if any
    if (!m_SceneStack.empty()) {
        m_SceneStack.top()->SetActive(false);
    }

    m_SceneStack.push(scene);
    scene->OnCreate();
    scene->SetActive(true);
}

void GameLoop::PopScene()
{
    if (!m_SceneStack.empty()) {
        m_SceneStack.top()->OnDestroy();
        m_SceneStack.pop();

        // Reactivate the previous scene
        if (!m_SceneStack.empty()) {
            m_SceneStack.top()->SetActive(true);
        }
    }
}

void GameLoop::SwitchScene(std::shared_ptr<Scene> scene)
{
    // Pop all scenes
    while (!m_SceneStack.empty()) {
        m_SceneStack.top()->OnDestroy();
        m_SceneStack.pop();
    }

    // Push new scene
    PushScene(scene);
}

Scene* GameLoop::GetCurrentScene()
{
    return m_SceneStack.empty() ? nullptr : m_SceneStack.top().get();
}

void GameLoop::Update(float deltaTime)
{
    if (!m_SceneStack.empty() && m_SceneStack.top()->IsActive()) {
        m_SceneStack.top()->OnUpdate(deltaTime);
    }
}

void GameLoop::Render()
{
    if (!m_SceneStack.empty() && m_SceneStack.top()->IsActive()) {
        m_SceneStack.top()->OnRender();
    }
}

void GameLoop::ImGui()
{
    if (!m_SceneStack.empty() && m_SceneStack.top()->IsActive()) {
        m_SceneStack.top()->OnImGui();
    }
}

} // namespace Framework
