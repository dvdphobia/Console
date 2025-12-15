#pragma once

#include "framework/Component.h"
#include <cstdint>

namespace Framework {

class Collider : public Component {
public:
    Collider() = default;
    virtual ~Collider() = default;

    void SetTrigger(bool trigger) { m_IsTrigger = trigger; }
    bool IsTrigger() const { return m_IsTrigger; }

    void SetStatic(bool isStatic) { m_IsStatic = isStatic; }
    bool IsStatic() const { return m_IsStatic; }

    void SetLayer(uint32_t layer) { m_Layer = layer; }
    uint32_t GetLayer() const { return m_Layer; }

    void SetMask(uint32_t mask) { m_Mask = mask; }
    uint32_t GetMask() const { return m_Mask; }

protected:
    bool m_IsTrigger = false;
    bool m_IsStatic = false;
    uint32_t m_Layer = 1;
    uint32_t m_Mask = 0xFFFFFFFFu;
};

} // namespace Framework
