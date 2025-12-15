#include "framework/Scene.h"
#include "framework/Entity.h"
#include <algorithm>

namespace Framework {

Scene::Scene(const std::string& name)
    : m_Name(name)
{
}

Scene::~Scene()
{
    m_Entities.clear();
}

void Scene::OnUpdate(float deltaTime)
{
    for (auto& entity : m_Entities) {
        if (entity->IsActive()) {
            entity->OnUpdate(deltaTime);
        }
    }

    // After entities have updated positions, process collisions
    m_CollisionSystem.Update();
}

void Scene::OnRender()
{
    for (auto& entity : m_Entities) {
        if (entity->IsActive()) {
            entity->OnRender();
        }
    }
}

Entity* Scene::CreateEntity(const std::string& name)
{
    auto entity = std::make_unique<Entity>(name);
    Entity* ptr = entity.get();
    m_Entities.push_back(std::move(entity));
    ptr->OnCreate();
    return ptr;
}

void Scene::DestroyEntity(Entity* entity)
{
    auto it = std::find_if(m_Entities.begin(), m_Entities.end(),
        [entity](const std::unique_ptr<Entity>& e) {
            return e.get() == entity;
        });

    if (it != m_Entities.end()) {
        (*it)->OnDestroy();
        m_Entities.erase(it);
    }
}

Entity* Scene::FindEntity(const std::string& name)
{
    auto it = std::find_if(m_Entities.begin(), m_Entities.end(),
        [&name](const std::unique_ptr<Entity>& e) {
            return e->GetName() == name;
        });

    return (it != m_Entities.end()) ? it->get() : nullptr;
}

} // namespace Framework
