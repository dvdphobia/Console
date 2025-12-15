#pragma once

#include "framework/physics/Collider.h"
#include "framework/Entity.h"

namespace Framework {

class CollisionSystem2D; // forward declaration
class BoxCollider2D;     // forward declaration
class CircleCollider2D;  // forward declaration

class Collider2D : public Collider {
public:
    Collider2D() = default;
    virtual ~Collider2D() = default;

    void SetOffset(float x, float y) { m_OffsetX = x; m_OffsetY = y; }
    float GetOffsetX() const { return m_OffsetX; }
    float GetOffsetY() const { return m_OffsetY; }

    float GetWorldX() const {
        return GetEntity()->GetTransform().x + m_OffsetX;
    }

    float GetWorldY() const {
        return GetEntity()->GetTransform().y + m_OffsetY;
    }

    // Collision API
    virtual bool Intersects(const Collider2D* other) const = 0;
    virtual bool IntersectsBox(const BoxCollider2D* box) const = 0;
    virtual bool IntersectsCircle(const CircleCollider2D* circle) const = 0;

    // Registration helpers (Option 1: manual wiring)
    void SetCollisionSystem(CollisionSystem2D* system);
    void OnAttach() override;
    void OnDetach() override;

protected:
    float m_OffsetX = 0.0f;
    float m_OffsetY = 0.0f;
    CollisionSystem2D* m_CollisionSystem = nullptr;
};

} // namespace Framework
