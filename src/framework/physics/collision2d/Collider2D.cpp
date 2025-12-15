#include "framework/physics/collision2d/Collider2D.h"
#include "framework/physics/collision2d/CollisionSystem2D.h"

namespace Framework {

void Collider2D::OnAttach()
{
    if (m_CollisionSystem) {
        m_CollisionSystem->RegisterCollider(this);
    }
}

void Collider2D::OnDetach()
{
    if (m_CollisionSystem) {
        m_CollisionSystem->UnregisterCollider(this);
    }
}

void Collider2D::SetCollisionSystem(CollisionSystem2D* system)
{
    // If already registered with a previous system, unregister first
    if (m_CollisionSystem && m_CollisionSystem != system) {
        m_CollisionSystem->UnregisterCollider(this);
    }

    m_CollisionSystem = system;

    // If we're already attached to an entity, register now
    if (m_CollisionSystem && GetEntity() != nullptr) {
        m_CollisionSystem->RegisterCollider(this);
    }
}

} // namespace Framework
