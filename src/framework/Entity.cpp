#include "framework/Entity.h"
#include "framework/Component.h"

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

} // namespace Framework
