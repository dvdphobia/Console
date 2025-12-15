#include "framework/physics/collision2d/CircleCollider2D.h"
#include "framework/physics/collision2d/BoxCollider2D.h"

namespace Framework {

bool CircleCollider2D::IntersectsCircle(const CircleCollider2D* other) const
{
    float dx = other->GetWorldX() - GetWorldX();
    float dy = other->GetWorldY() - GetWorldY();
    float dist2 = dx * dx + dy * dy;
    float rs = m_Radius + other->GetRadius();
    return dist2 < (rs * rs);
}

bool CircleCollider2D::IntersectsBox(const BoxCollider2D* box) const
{
    float closestX = std::clamp(GetWorldX(), box->GetLeft(), box->GetRight());
    float closestY = std::clamp(GetWorldY(), box->GetTop(), box->GetBottom());
    float dx = GetWorldX() - closestX;
    float dy = GetWorldY() - closestY;
    float dist2 = dx * dx + dy * dy;
    return dist2 < (m_Radius * m_Radius);
}

} // namespace Framework
