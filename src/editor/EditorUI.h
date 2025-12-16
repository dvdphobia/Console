#pragma once

#include <string>
#include <memory>
#include <vector>

namespace Framework {
    class GameLoop;
    class Scene;
    class Entity;
}

namespace Editor {

class EditorUI {
public:
    EditorUI() = default;
    ~EditorUI() = default;

    void Render(Framework::GameLoop* gameLoop, float fps);
    
    bool IsPlaying() const { return m_IsPlaying; }

private:
    void RenderToolbar(Framework::GameLoop* gameLoop);
    void RenderHierarchyPanel(Framework::Scene* scene);
    void RenderInspectorPanel(Framework::Scene* scene);
    void RenderConsolePanel(float fps);
    void RenderEngineStatsPanel(Framework::Scene* scene, float fps);
    
    void SaveSceneSnapshot(Framework::Scene* scene);
    void RestoreSceneSnapshot(Framework::Scene* scene);
    
    std::string m_SelectedEntityName;
    bool m_IsPlaying = false;
    
    // Scene snapshot for Play mode
    struct EntitySnapshot {
        std::string name;
        bool active;
        float x, y, z;
        float rotX, rotY, rotZ;
        float scaleX, scaleY, scaleZ;
    };
    std::vector<EntitySnapshot> m_SceneSnapshot;
};

} // namespace Editor
