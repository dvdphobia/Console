#pragma once

namespace Framework {

class Entity;

class Component {
    friend class Entity;

public:
    Component() = default;
    virtual ~Component() = default;

    // Lifecycle callbacks
    virtual void OnAttach() {}
    virtual void OnDetach() {}
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}

    // Properties
    bool IsEnabled() const { return m_Enabled; }
    void SetEnabled(bool enabled) { m_Enabled = enabled; }

    Entity* GetEntity() { return m_Entity; }
    const Entity* GetEntity() const { return m_Entity; }

protected:
    Entity* m_Entity = nullptr;
    bool m_Enabled = true;
};

// Example components - you can expand these

class SpriteComponent : public Component {
public:
    void OnRender() override;

    void SetTexture(const char* path);
    void SetColor(float r, float g, float b, float a = 1.0f);

private:
    // Texture handle would go here
    float m_Color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
};

class ScriptComponent : public Component {
public:
    virtual void OnStart() {}
    virtual void OnTick(float deltaTime) {}

    void OnAttach() override { OnStart(); }
    void OnUpdate(float deltaTime) override { OnTick(deltaTime); }
};

} // namespace Framework
