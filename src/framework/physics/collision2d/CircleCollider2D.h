#pragma once

#include "framework/physics/collision2d/Collider2D.h"
#include <algorithm>

namespace Framework {

class BoxCollider2D; // forward declaration

class CircleCollider2D : public Collider2D {
public:
    CircleCollider2D() = default;
    explicit CircleCollider2D(float radius) : m_Radius(radius) {}

    void SetRadius(float r) { m_Radius = r; }
    float GetRadius() const { return m_Radius; }

    bool Intersects(const Collider2D* other) const override {
        return other->IntersectsCircle(this);
    }

    bool IntersectsCircle(const CircleCollider2D* other) const override;
    bool IntersectsBox(const BoxCollider2D* box) const override;

private:
    float m_Radius = 0.5f;
};

} // namespace Framework
