#pragma once

#include "framework/physics/collision2d/Collider2D.h"

namespace Framework {

class CircleCollider2D; // forward declaration

class BoxCollider2D : public Collider2D {
public:
    BoxCollider2D() = default;
    explicit BoxCollider2D(float width, float height)
        : m_Width(width), m_Height(height) {}

    void SetSize(float width, float height) { m_Width = width; m_Height = height; }
    float GetWidth() const { return m_Width; }
    float GetHeight() const { return m_Height; }

    float GetLeft() const   { return GetWorldX() - m_Width * 0.5f; }
    float GetRight() const  { return GetWorldX() + m_Width * 0.5f; }
    float GetTop() const    { return GetWorldY() - m_Height * 0.5f; }
    float GetBottom() const { return GetWorldY() + m_Height * 0.5f; }

    bool Intersects(const Collider2D* other) const override {
        return other->IntersectsBox(this);
    }

    bool IntersectsBox(const BoxCollider2D* other) const override {
        return (GetLeft()   < other->GetRight() &&
                GetRight()  > other->GetLeft()  &&
                GetTop()    < other->GetBottom()&&
                GetBottom() > other->GetTop());
    }

    bool IntersectsCircle(const CircleCollider2D* circle) const override;

private:
    float m_Width = 1.0f;
    float m_Height = 1.0f;
};

} // namespace Framework
