#include "EditorUI.h"
#include "framework/GameLoop.h"
#include "framework/Scene.h"
#include "framework/Entity.h"
#include "framework/physics/collision2d/BoxCollider2D.h"
#include "framework/physics/collision2d/CircleCollider2D.h"

#include <imgui.h>

namespace Editor {

void EditorUI::Render(Framework::GameLoop* gameLoop, float fps)
{
    auto* scene = gameLoop->GetCurrentScene();
    
    RenderToolbar(gameLoop);
    
    // Only show editor panels in Edit mode
    if (!m_IsPlaying) {
        RenderHierarchyPanel(scene);
        RenderInspectorPanel(scene);
        RenderConsolePanel(fps);
        RenderEngineStatsPanel(scene, fps);
    }
}

void EditorUI::RenderToolbar(Framework::GameLoop* gameLoop)
{
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(1280, 20), ImGuiCond_Always);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4, 2));
    ImGui::Begin("Toolbar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);
    
    auto* scene = gameLoop->GetCurrentScene();
    
    if (!m_IsPlaying) {
        // Edit Mode - Show Play button
        if (ImGui::Button("▶ Play", ImVec2(80, 16))) {
            if (scene) {
                SaveSceneSnapshot(scene);
                m_IsPlaying = true;
            }
        }
    } else {
        // Play Mode - Show Stop button
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
        if (ImGui::Button("■ Stop", ImVec2(80, 16))) {
            if (scene) {
                RestoreSceneSnapshot(scene);
                m_IsPlaying = false;
                m_SelectedEntityName.clear();
            }
        }
        ImGui::PopStyleColor();
    }
    
    ImGui::SameLine();
    ImGui::Text("|  Mode: %s", m_IsPlaying ? "PLAY" : "EDIT");
    
    ImGui::End();
    ImGui::PopStyleVar();
}

void EditorUI::SaveSceneSnapshot(Framework::Scene* scene)
{
    m_SceneSnapshot.clear();
    
    auto& entities = scene->GetEntities();
    for (const auto& entity : entities) {
        EntitySnapshot snapshot;
        snapshot.name = entity->GetName();
        snapshot.active = entity->IsActive();
        
        auto& transform = entity->GetTransform();
        snapshot.x = transform.x;
        snapshot.y = transform.y;
        snapshot.z = transform.z;
        snapshot.rotX = transform.rotationX;
        snapshot.rotY = transform.rotationY;
        snapshot.rotZ = transform.rotationZ;
        snapshot.scaleX = transform.scaleX;
        snapshot.scaleY = transform.scaleY;
        snapshot.scaleZ = transform.scaleZ;
        
        m_SceneSnapshot.push_back(snapshot);
    }
}

void EditorUI::RestoreSceneSnapshot(Framework::Scene* scene)
{
    // Restore entity transforms from snapshot
    for (const auto& snapshot : m_SceneSnapshot) {
        auto* entity = scene->FindEntity(snapshot.name);
        if (entity) {
            entity->SetActive(snapshot.active);
            
            auto& transform = entity->GetTransform();
            transform.x = snapshot.x;
            transform.y = snapshot.y;
            transform.z = snapshot.z;
            transform.rotationX = snapshot.rotX;
            transform.rotationY = snapshot.rotY;
            transform.rotationZ = snapshot.rotZ;
            transform.scaleX = snapshot.scaleX;
            transform.scaleY = snapshot.scaleY;
            transform.scaleZ = snapshot.scaleZ;
        }
    }
}

void EditorUI::RenderHierarchyPanel(Framework::Scene* scene)
{
    ImGui::SetNextWindowPos(ImVec2(0, 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(250, 400), ImGuiCond_FirstUseEver);
    ImGui::Begin("Hierarchy");
    
    if (scene) {
        ImGui::Text("Scene: %s", scene->GetName().c_str());
        ImGui::Separator();
        
        // Create Entity button (disabled during Play mode)
        if (!m_IsPlaying) {
            if (ImGui::Button("+ Create Entity", ImVec2(-1, 0))) {
                static int entityCount = 0;
                scene->CreateEntity("Entity_" + std::to_string(entityCount++));
            }
        } else {
            ImGui::BeginDisabled();
            ImGui::Button("+ Create Entity", ImVec2(-1, 0));
            ImGui::EndDisabled();
        }
        
        ImGui::Separator();
        
        // List all entities in the scene
        auto& entities = scene->GetEntities();
        for (const auto& entity : entities) {
            bool isSelected = (m_SelectedEntityName == entity->GetName());
            if (ImGui::Selectable(entity->GetName().c_str(), isSelected)) {
                m_SelectedEntityName = entity->GetName();
            }
        }
    }
    
    ImGui::End();
}

void EditorUI::RenderInspectorPanel(Framework::Scene* scene)
{
    ImGui::SetNextWindowPos(ImVec2(1030, 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(250, 600), ImGuiCond_FirstUseEver);
    ImGui::Begin("Inspector");
    
    if (scene && !m_SelectedEntityName.empty()) {
        auto* selectedEntity = scene->FindEntity(m_SelectedEntityName);
        
        if (selectedEntity) {
            // Entity name
            ImGui::Text("Entity: %s", selectedEntity->GetName().c_str());
            
            // Delete button (disabled during Play mode)
            ImGui::SameLine();
            if (!m_IsPlaying) {
                if (ImGui::Button("Delete")) {
                    std::string nameToDelete = selectedEntity->GetName();
                    m_SelectedEntityName.clear();
                    scene->DestroyEntity(selectedEntity);
                    ImGui::End();
                    return;
                }
            } else {
                ImGui::BeginDisabled();
                ImGui::Button("Delete");
                ImGui::EndDisabled();
            }
            
            ImGui::Separator();
            
            // Active checkbox
            bool active = selectedEntity->IsActive();
            if (ImGui::Checkbox("Active", &active)) {
                selectedEntity->SetActive(active);
            }
            
            ImGui::Separator();
            
            // Transform component
            if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
                auto& transform = selectedEntity->GetTransform();
                
                ImGui::Text("Position");
                ImGui::DragFloat("X##pos", &transform.x, 1.0f);
                ImGui::DragFloat("Y##pos", &transform.y, 1.0f);
                ImGui::DragFloat("Z##pos", &transform.z, 1.0f);
                
                ImGui::Spacing();
                ImGui::Text("Rotation");
                ImGui::DragFloat("X##rot", &transform.rotationX, 1.0f, 0.0f, 360.0f);
                ImGui::DragFloat("Y##rot", &transform.rotationY, 1.0f, 0.0f, 360.0f);
                ImGui::DragFloat("Z##rot", &transform.rotationZ, 1.0f, 0.0f, 360.0f);
                
                ImGui::Spacing();
                ImGui::Text("Scale");
                ImGui::DragFloat("X##scale", &transform.scaleX, 0.01f, 0.01f, 10.0f);
                ImGui::DragFloat("Y##scale", &transform.scaleY, 0.01f, 0.01f, 10.0f);
                ImGui::DragFloat("Z##scale", &transform.scaleZ, 0.01f, 0.01f, 10.0f);
            }
            
            // BoxCollider2D component
            if (auto* boxCollider = selectedEntity->GetComponent<Framework::BoxCollider2D>()) {
                if (ImGui::CollapsingHeader("BoxCollider2D")) {
                    float width = boxCollider->GetWidth();
                    float height = boxCollider->GetHeight();
                    
                    if (ImGui::DragFloat("Width", &width, 1.0f, 1.0f, 1000.0f)) {
                        boxCollider->SetSize(width, height);
                    }
                    if (ImGui::DragFloat("Height", &height, 1.0f, 1.0f, 1000.0f)) {
                        boxCollider->SetSize(width, height);
                    }
                    
                    bool isTrigger = boxCollider->IsTrigger();
                    if (ImGui::Checkbox("Is Trigger", &isTrigger)) {
                        boxCollider->SetTrigger(isTrigger);
                    }
                    
                    bool isStatic = boxCollider->IsStatic();
                    if (ImGui::Checkbox("Is Static", &isStatic)) {
                        boxCollider->SetStatic(isStatic);
                    }
                    
                    int layer = boxCollider->GetLayer();
                    if (ImGui::DragInt("Layer", &layer, 1.0f, 0, 31)) {
                        boxCollider->SetLayer(layer);
                    }
                }
            }
            
            // CircleCollider2D component
            if (auto* circleCollider = selectedEntity->GetComponent<Framework::CircleCollider2D>()) {
                if (ImGui::CollapsingHeader("CircleCollider2D")) {
                    float radius = circleCollider->GetRadius();
                    if (ImGui::DragFloat("Radius", &radius, 1.0f, 1.0f, 1000.0f)) {
                        circleCollider->SetRadius(radius);
                    }
                    
                    bool isTrigger = circleCollider->IsTrigger();
                    if (ImGui::Checkbox("Is Trigger", &isTrigger)) {
                        circleCollider->SetTrigger(isTrigger);
                    }
                    
                    bool isStatic = circleCollider->IsStatic();
                    if (ImGui::Checkbox("Is Static", &isStatic)) {
                        circleCollider->SetStatic(isStatic);
                    }
                    
                    int layer = circleCollider->GetLayer();
                    if (ImGui::DragInt("Layer", &layer, 1.0f, 0, 31)) {
                        circleCollider->SetLayer(layer);
                    }
                }
            }
            
            ImGui::Separator();
            
            // Add Component menu (disabled during Play mode)
            if (!m_IsPlaying) {
                if (ImGui::Button("Add Component", ImVec2(-1, 0))) {
                    ImGui::OpenPopup("AddComponentPopup");
                }
            } else {
                ImGui::BeginDisabled();
                ImGui::Button("Add Component", ImVec2(-1, 0));
                ImGui::EndDisabled();
            }
            
            if (ImGui::BeginPopup("AddComponentPopup")) {
                if (!selectedEntity->HasComponent<Framework::BoxCollider2D>()) {
                    if (ImGui::MenuItem("BoxCollider2D")) {
                        auto* collider = selectedEntity->AddComponent<Framework::BoxCollider2D>();
                        collider->SetSize(50.0f, 50.0f);
                        collider->SetCollisionSystem(&scene->GetCollisionSystem());
                    }
                }
                if (!selectedEntity->HasComponent<Framework::CircleCollider2D>()) {
                    if (ImGui::MenuItem("CircleCollider2D")) {
                        auto* collider = selectedEntity->AddComponent<Framework::CircleCollider2D>();
                        collider->SetRadius(25.0f);
                        collider->SetCollisionSystem(&scene->GetCollisionSystem());
                    }
                }
                ImGui::EndPopup();
            }
        } else {
            // Entity was deleted or doesn't exist
            m_SelectedEntityName.clear();
        }
    } else {
        ImGui::TextWrapped("Select an entity from the Hierarchy to edit its properties.");
    }
    
    ImGui::End();
}

void EditorUI::RenderConsolePanel(float fps)
{
    ImGui::SetNextWindowPos(ImVec2(0, 630), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(1280, 90), ImGuiCond_FirstUseEver);
    ImGui::Begin("Console");
    
    ImGui::Text("FPS: %.1f | Frame Time: %.3f ms", fps, 1000.0f / fps);
    ImGui::Separator();
    ImGui::TextWrapped("Move with WASD/Arrows to hit the wall.");
    
    ImGui::End();
}

void EditorUI::RenderEngineStatsPanel(Framework::Scene* scene, float fps)
{
    ImGui::SetNextWindowPos(ImVec2(250, 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiCond_FirstUseEver);
    ImGui::Begin("Engine Stats");
    
    if (scene) {
        ImGui::Text("Scene: %s", scene->GetName().c_str());
    }
    ImGui::Text("FPS: %.1f", fps);
    
    ImGui::End();
}

} // namespace Editor
