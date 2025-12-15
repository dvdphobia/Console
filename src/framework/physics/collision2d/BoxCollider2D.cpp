#include "framework/physics/collision2d/BoxCollider2D.h"
#include "framework/physics/collision2d/CircleCollider2D.h"

namespace Framework {

bool BoxCollider2D::IntersectsCircle(const CircleCollider2D* circle) const
{
    return circle->IntersectsBox(this);
}

} // namespace Framework
