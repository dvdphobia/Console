#pragma once

#include <vector>
#include <set>
#include <utility>
#include <algorithm>
#include "framework/Entity.h"
#include "framework/physics/collision2d/Collider2D.h"
#include "framework/physics/collision2d/BoxCollider2D.h"
#include "framework/physics/collision2d/CircleCollider2D.h"
#include <cmath>

namespace Framework {

class CollisionSystem2D {
public:
    void RegisterCollider(Collider2D* collider) {
        m_Colliders.push_back(collider);
    }

    void UnregisterCollider(Collider2D* collider) {
        auto it = std::find(m_Colliders.begin(), m_Colliders.end(), collider);
        if (it != m_Colliders.end()) {
            m_Colliders.erase(it);
        }
        // Remove any active pairs containing this collider
        for (auto itp = m_ActiveCollisions.begin(); itp != m_ActiveCollisions.end(); ) {
            if (itp->first == collider || itp->second == collider) {
                itp = m_ActiveCollisions.erase(itp);
            } else {
                ++itp;
            }
        }
    }

    void Clear() {
        m_Colliders.clear();
        m_ActiveCollisions.clear();
    }

    void Update() {
        // Track per-frame contact pairs for throttled hit logging
        m_ThisFrameContacts.clear();
        std::set<std::pair<Collider2D*, Collider2D*>> currentFrameCollisions;

        for (size_t i = 0; i < m_Colliders.size(); ++i) {
            for (size_t j = i + 1; j < m_Colliders.size(); ++j) {
                Collider2D* a = m_Colliders[i];
                Collider2D* b = m_Colliders[j];

                if (!a->IsEnabled() || !b->IsEnabled())
                    continue;

                if (((a->GetLayer() & b->GetMask()) == 0) &&
                    ((b->GetLayer() & a->GetMask()) == 0))
                    continue;

                if (a->Intersects(b)) {
                    bool isTriggerPair = a->IsTrigger() || b->IsTrigger();
                    if (!isTriggerPair) {
                        ResolveCollision(a, b);
                    }

                    // Re-evaluate after resolution to decide notifications
                    if (a->Intersects(b)) {
                        auto pair = std::make_pair(a, b);
                        currentFrameCollisions.insert(pair);

                        if (m_ActiveCollisions.find(pair) == m_ActiveCollisions.end()) {
                            NotifyEnter(a, b);
                        } else {
                            NotifyStay(a, b);
                        }
                    }
                }
            }
        }

        for (const auto& pair : m_ActiveCollisions) {
            if (currentFrameCollisions.find(pair) == currentFrameCollisions.end()) {
                NotifyExit(pair.first, pair.second);
            }
        }

        m_ActiveCollisions = std::move(currentFrameCollisions);
        // Persist contacts to throttle hit logs to first frame per continuous contact
        m_ContactPairs = std::move(m_ThisFrameContacts);
    }

private:
    void NotifyEnter(Collider2D* a, Collider2D* b) {
        if (a->IsTrigger() || b->IsTrigger()) {
            a->GetEntity()->OnTriggerEnter2D(b);
            b->GetEntity()->OnTriggerEnter2D(a);
        } else {
            a->GetEntity()->OnCollisionEnter2D(b);
            b->GetEntity()->OnCollisionEnter2D(a);
        }
    }

    void NotifyStay(Collider2D* a, Collider2D* b) {
        if (a->IsTrigger() || b->IsTrigger()) {
            a->GetEntity()->OnTriggerStay2D(b);
            b->GetEntity()->OnTriggerStay2D(a);
        } else {
            a->GetEntity()->OnCollisionStay2D(b);
            b->GetEntity()->OnCollisionStay2D(a);
        }
    }

    void NotifyExit(Collider2D* a, Collider2D* b) {
        if (a->IsTrigger() || b->IsTrigger()) {
            a->GetEntity()->OnTriggerExit2D(b);
            b->GetEntity()->OnTriggerExit2D(a);
        } else {
            a->GetEntity()->OnCollisionExit2D(b);
            b->GetEntity()->OnCollisionExit2D(a);
        }
    }

private:
    std::vector<Collider2D*> m_Colliders;
    std::set<std::pair<Collider2D*, Collider2D*>> m_ActiveCollisions;
    // Throttling for OnCollisionHit2D logs
    std::set<std::pair<Collider2D*, Collider2D*>> m_ContactPairs;
    std::set<std::pair<Collider2D*, Collider2D*>> m_ThisFrameContacts;

private:
    // ------------------------
    // Collision Resolution
    // ------------------------
    void ResolveCollision(Collider2D* a, Collider2D* b) {
        // Try all shape combos with dynamic_cast
        if (auto* ab = dynamic_cast<BoxCollider2D*>(a)) {
            if (auto* bb = dynamic_cast<BoxCollider2D*>(b)) {
                ResolveBoxBox(ab, bb);
                return;
            }
            if (auto* bc = dynamic_cast<CircleCollider2D*>(b)) {
                // Circle vs Box handler moves circles out primarily
                ResolveCircleBox(bc, ab);
                return;
            }
        }
        if (auto* ac = dynamic_cast<CircleCollider2D*>(a)) {
            if (auto* bc = dynamic_cast<CircleCollider2D*>(b)) {
                ResolveCircleCircle(ac, bc);
                return;
            }
            if (auto* bb = dynamic_cast<BoxCollider2D*>(b)) {
                ResolveCircleBox(ac, bb);
                return;
            }
        }
    }

    static std::pair<Collider2D*, Collider2D*> MakeOrderedPair(Collider2D* a, Collider2D* b) {
        return (a < b) ? std::make_pair(a, b) : std::make_pair(b, a);
    }

    void NotifyHit(Collider2D* a, Collider2D* b, float nx, float ny, float depth) {
        if (depth <= 0.0f) return;
        auto key = MakeOrderedPair(a, b);
        bool firstThisContact = (m_ContactPairs.find(key) == m_ContactPairs.end());
        m_ThisFrameContacts.insert(key);

        if (firstThisContact) {
            // a receives normal pointing away from b (negative of MTV dir)
            a->GetEntity()->OnCollisionHit2D(b, -nx, -ny, depth);
            // b receives normal pointing away from a (MTV dir)
            b->GetEntity()->OnCollisionHit2D(a, nx, ny, depth);
        }
    }

    static void ApplyMTV(Collider2D* a, Collider2D* b, float mtvX, float mtvY) {
        bool aStatic = a->IsStatic();
        bool bStatic = b->IsStatic();
        if (aStatic && bStatic) return; // nothing to move

        if (aStatic && !bStatic) {
            b->GetEntity()->GetTransform().x += mtvX;
            b->GetEntity()->GetTransform().y += mtvY;
            return;
        }
        if (!aStatic && bStatic) {
            a->GetEntity()->GetTransform().x -= mtvX;
            a->GetEntity()->GetTransform().y -= mtvY;
            return;
        }
        // both dynamic: split
        a->GetEntity()->GetTransform().x -= mtvX * 0.5f;
        a->GetEntity()->GetTransform().y -= mtvY * 0.5f;
        b->GetEntity()->GetTransform().x += mtvX * 0.5f;
        b->GetEntity()->GetTransform().y += mtvY * 0.5f;
    }

    void ResolveBoxBox(BoxCollider2D* a, BoxCollider2D* b) {
        float ax = a->GetWorldX();
        float ay = a->GetWorldY();
        float bx = b->GetWorldX();
        float by = b->GetWorldY();
        float dx = bx - ax;
        float dy = by - ay;
        float px = (a->GetWidth() * 0.5f + b->GetWidth() * 0.5f) - std::fabs(dx);
        float py = (a->GetHeight() * 0.5f + b->GetHeight() * 0.5f) - std::fabs(dy);
        if (px <= 0.0f || py <= 0.0f) return;

        if (px < py) {
            float mtvX = (dx < 0.0f) ? -px : px;
            float depth = std::fabs(mtvX);
            float nx = (mtvX > 0.0f) ? 1.0f : -1.0f;
            NotifyHit(a, b, nx, 0.0f, depth);
            ApplyMTV(a, b, mtvX, 0.0f);
        } else {
            float mtvY = (dy < 0.0f) ? -py : py;
            float depth = std::fabs(mtvY);
            float ny = (mtvY > 0.0f) ? 1.0f : -1.0f;
            NotifyHit(a, b, 0.0f, ny, depth);
            ApplyMTV(a, b, 0.0f, mtvY);
        }
    }

    void ResolveCircleCircle(CircleCollider2D* a, CircleCollider2D* b) {
        float dx = b->GetWorldX() - a->GetWorldX();
        float dy = b->GetWorldY() - a->GetWorldY();
        float dist2 = dx*dx + dy*dy;
        float rsum = a->GetRadius() + b->GetRadius();
        if (dist2 <= 0.0f) {
            // Same position: nudge arbitrarily along x
            NotifyHit(a, b, 1.0f, 0.0f, rsum);
            ApplyMTV(a, b, rsum, 0.0f);
            return;
        }
        float dist = std::sqrt(dist2);
        float penetration = rsum - dist;
        if (penetration <= 0.0f) return;
        float nx = dx / dist;
        float ny = dy / dist;
        NotifyHit(a, b, nx, ny, penetration);
        ApplyMTV(a, b, nx * penetration, ny * penetration);
    }

    void ResolveCircleBox(CircleCollider2D* c, BoxCollider2D* b) {
        float closestX = std::clamp(c->GetWorldX(), b->GetLeft(), b->GetRight());
        float closestY = std::clamp(c->GetWorldY(), b->GetTop(), b->GetBottom());
        float dx = c->GetWorldX() - closestX;
        float dy = c->GetWorldY() - closestY;
        float dist2 = dx*dx + dy*dy;
        if (dist2 <= 0.0f) {
            // Circle center inside box or exactly on corner/edge
            // Choose minimal push out axis based on distances to edges
            float leftPen   = c->GetWorldX() - b->GetLeft();
            float rightPen  = b->GetRight() - c->GetWorldX();
            float topPen    = c->GetWorldY() - b->GetTop();
            float bottomPen = b->GetBottom() - c->GetWorldY();
            float minX = std::min(leftPen, rightPen);
            float minY = std::min(topPen, bottomPen);
            if (minX < minY) {
                float mtvX = (leftPen < rightPen) ? -(c->GetRadius() - leftPen) : (c->GetRadius() - rightPen);
                float depth = std::fabs(mtvX);
                float nx = (mtvX > 0.0f) ? 1.0f : -1.0f;
                NotifyHit(c, b, nx, 0.0f, depth);
                ApplyMTV(c, b, mtvX, 0.0f);
            } else {
                float mtvY = (topPen < bottomPen) ? -(c->GetRadius() - topPen) : (c->GetRadius() - bottomPen);
                float depth = std::fabs(mtvY);
                float ny = (mtvY > 0.0f) ? 1.0f : -1.0f;
                NotifyHit(c, b, 0.0f, ny, depth);
                ApplyMTV(c, b, 0.0f, mtvY);
            }
            return;
        }
        float dist = std::sqrt(dist2);
        float penetration = c->GetRadius() - dist;
        if (penetration <= 0.0f) return;
        float nx = dx / dist;
        float ny = dy / dist;
        NotifyHit(c, b, nx, ny, penetration);
        ApplyMTV(c, b, nx * penetration, ny * penetration);
    }
};

} // namespace Framework
