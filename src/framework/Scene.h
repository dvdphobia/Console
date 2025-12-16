#pragma once

#include <string>
#include <memory>
#include <vector>
#include "framework/physics/collision2d/CollisionSystem2D.h"

namespace Framework {

class Entity;

class Scene {
public:
    Scene(const std::string& name = "Untitled");
    virtual ~Scene();

    // Lifecycle
    virtual void OnCreate() {}
    virtual void OnDestroy() {}
    virtual void OnUpdate(float deltaTime);
    virtual void OnRender();
    virtual void OnImGui() {}

    // Entity management
    Entity* CreateEntity(const std::string& name = "Entity");
    void DestroyEntity(Entity* entity);
    Entity* FindEntity(const std::string& name);

    const std::string& GetName() const { return m_Name; }
    void SetName(const std::string& name) { m_Name = name; }

    bool IsActive() const { return m_Active; }
    void SetActive(bool active) { m_Active = active; }

    CollisionSystem2D& GetCollisionSystem() { return m_CollisionSystem; }
    
    const std::vector<std::unique_ptr<Entity>>& GetEntities() const { return m_Entities; }

protected:
    std::string m_Name;
    bool m_Active = true;
    std::vector<std::unique_ptr<Entity>> m_Entities;
    CollisionSystem2D m_CollisionSystem;
};

} // namespace Framework
