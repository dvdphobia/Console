#include "framework/Entity.h"
#include "framework/Component.h"
#include "framework/physics/collision2d/Collider2D.h"
#include "engine/core/Logger.h"

namespace Framework {

Entity::Entity(const std::string& name)
    : m_Name(name)
{
}

Entity::~Entity()
{
    // Components are automatically destroyed via unique_ptr
    m_Components.clear();
}

void Entity::OnUpdate(float deltaTime)
{
    for (auto& [type, component] : m_Components) {
        if (component->IsEnabled()) {
            component->OnUpdate(deltaTime);
        }
    }
}

void Entity::OnRender()
{
    for (auto& [type, component] : m_Components) {
        if (component->IsEnabled()) {
            component->OnRender();
        }
    }
}

// Default collision logging for quick testing
void Entity::OnCollisionEnter2D(Collider2D* other)
{
    const char* otherName = (other && other->GetEntity()) ? other->GetEntity()->GetName().c_str() : "Unknown";
    LOG_INFO("[CollisionEnter2D] {} <-> {}", m_Name, otherName);
}

void Entity::OnCollisionStay2D(Collider2D* other)
{
    const char* otherName = (other && other->GetEntity()) ? other->GetEntity()->GetName().c_str() : "Unknown";
    LOG_INFO("[CollisionStay2D] {} <-> {}", m_Name, otherName);
}

void Entity::OnCollisionExit2D(Collider2D* other)
{
    const char* otherName = (other && other->GetEntity()) ? other->GetEntity()->GetName().c_str() : "Unknown";
    LOG_INFO("[CollisionExit2D] {} <-> {}", m_Name, otherName);
}

void Entity::OnCollisionHit2D(Collider2D* other, float nx, float ny, float depth)
{
    const char* otherName = (other && other->GetEntity()) ? other->GetEntity()->GetName().c_str() : "Unknown";
    LOG_INFO("[CollisionHit2D] {} <-> {} n=({:.2f},{:.2f}) d={:.3f}", m_Name, otherName, nx, ny, depth);
}

void Entity::OnTriggerEnter2D(Collider2D* other)
{
    const char* otherName = (other && other->GetEntity()) ? other->GetEntity()->GetName().c_str() : "Unknown";
    LOG_INFO("[TriggerEnter2D] {} -> {}", m_Name, otherName);
}

void Entity::OnTriggerStay2D(Collider2D* other)
{
    const char* otherName = (other && other->GetEntity()) ? other->GetEntity()->GetName().c_str() : "Unknown";
    LOG_INFO("[TriggerStay2D] {} -> {}", m_Name, otherName);
}

void Entity::OnTriggerExit2D(Collider2D* other)
{
    const char* otherName = (other && other->GetEntity()) ? other->GetEntity()->GetName().c_str() : "Unknown";
    LOG_INFO("[TriggerExit2D] {} -> {}", m_Name, otherName);
}

} // namespace Framework
