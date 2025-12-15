#pragma once

#include <string>
#include <vector>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include "framework/Component.h"

namespace Framework {

class Collider2D; // forward declaration

class Entity {
public:
    Entity(const std::string& name = "Entity");
    virtual ~Entity();

    // Lifecycle
    virtual void OnCreate() {}
    virtual void OnDestroy() {}
    virtual void OnUpdate(float deltaTime);
    virtual void OnRender();

    // Component management
    template<typename T, typename... Args>
    T* AddComponent(Args&&... args)
    {
        static_assert(std::is_base_of_v<Component, T>, "T must derive from Component");
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        T* ptr = component.get();
        component->m_Entity = this;
        m_Components[std::type_index(typeid(T))] = std::move(component);
        ptr->OnAttach();
        return ptr;
    }

    template<typename T>
    T* GetComponent()
    {
        auto it = m_Components.find(std::type_index(typeid(T)));
        return (it != m_Components.end()) ? static_cast<T*>(it->second.get()) : nullptr;
    }

    template<typename T>
    bool HasComponent() const
    {
        return m_Components.find(std::type_index(typeid(T))) != m_Components.end();
    }

    template<typename T>
    void RemoveComponent()
    {
        auto it = m_Components.find(std::type_index(typeid(T)));
        if (it != m_Components.end()) {
            it->second->OnDetach();
            m_Components.erase(it);
        }
    }


    // Properties
    const std::string& GetName() const { return m_Name; }
    void SetName(const std::string& name) { m_Name = name; }

    bool IsActive() const { return m_Active; }
    void SetActive(bool active) { m_Active = active; }

    // Transform (basic)
    struct Transform {
        float x = 0.0f, y = 0.0f, z = 0.0f;
        float rotationX = 0.0f, rotationY = 0.0f, rotationZ = 0.0f;
        float scaleX = 1.0f, scaleY = 1.0f, scaleZ = 1.0f;
    };

    Transform& GetTransform() { return m_Transform; }
    const Transform& GetTransform() const { return m_Transform; }

    // Collision callbacks (2D)
    virtual void OnCollisionEnter2D(Collider2D* other);
    virtual void OnCollisionStay2D(Collider2D* other);
    virtual void OnCollisionExit2D(Collider2D* other);
    virtual void OnCollisionHit2D(Collider2D* other, float nx, float ny, float depth);

    // Trigger callbacks (2D)
    virtual void OnTriggerEnter2D(Collider2D* other);
    virtual void OnTriggerStay2D(Collider2D* other);
    virtual void OnTriggerExit2D(Collider2D* other);

protected:
    std::string m_Name;
    bool m_Active = true;
    Transform m_Transform;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> m_Components;
};

} // namespace Framework
