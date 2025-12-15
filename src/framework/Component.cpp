#include "framework/Component.h"
#include "framework/Entity.h"

namespace Framework {

void SpriteComponent::OnRender()
{
    // TODO: Implement sprite rendering with bgfx
    // This would use the entity's transform and texture
}

void SpriteComponent::SetTexture(const char* path)
{
    // TODO: Load texture from path
}

void SpriteComponent::SetColor(float r, float g, float b, float a)
{
    m_Color[0] = r;
    m_Color[1] = g;
    m_Color[2] = b;
    m_Color[3] = a;
}

} // namespace Framework
