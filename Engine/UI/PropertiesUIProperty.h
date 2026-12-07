#pragma once
#include <map>
#include <string>
#include <glm/gtc/type_ptr.hpp>

#include "imgui.h"
#include "../AssetManager.h"
#include "../Shader.h"
#include "../Transform.h"

class PropertiesUIProperty
{
    std::string m_name;
    
public:
    virtual ~PropertiesUIProperty() = default;
    
    virtual void Render() {}
    
    void SetName(const std::string& name) { m_name = name; }
    std::string GetName() { return m_name; }
};


class Vec3Property : public PropertiesUIProperty
{
    glm::vec3* m_value;

public:
    Vec3Property(glm::vec3& value, const std::string& name = "")
    {
        m_value = &value;
        SetName(name);
    }

    void Render() override
    {
        ImGui::DragFloat3(GetName().c_str(), glm::value_ptr(*m_value));
    }
};


class TransformProperty : public PropertiesUIProperty
{
    std::vector<Vec3Property> m_child_properties;
    
public:
    TransformProperty(Transform& transform)
    {
        SetName("Transform");
        
        m_child_properties =
        {
            Vec3Property(transform.GetPositionRef(), "Position"),
            Vec3Property(transform.GetRotationRef(), "Rotation"),
            Vec3Property(transform.GetScaleRef(), "Scale")
        };
    }

    void Render() override
    {
        if (ImGui::CollapsingHeader(GetName().c_str(), ImGuiTreeNodeFlags_None))
            for (Vec3Property property : m_child_properties)
                property.Render();
    }
};


class StaticMeshProperty : public PropertiesUIProperty
{
    std::vector<StaticMesh*>* m_active_static_meshes;
    
public:
    StaticMeshProperty(std::vector<StaticMesh*>& active_static_meshes)
    {
        SetName("Static Meshes");
        m_active_static_meshes = &active_static_meshes;
    }
    
    void Render() override
    {
        std::map<std::string, StaticMesh*> static_meshes = AssetManager::GetInstance()->GetAllStaticMeshes();
        
        if (ImGui::CollapsingHeader(GetName().c_str(), ImGuiTreeNodeFlags_None))
            if (ImGui::BeginCombo("loaded", "static meshes", ImGuiComboFlags_None))
            {
                for (auto& [path, static_mesh_ptr] : static_meshes)
                {
                    bool is_selected = std::count(m_active_static_meshes->begin(), m_active_static_meshes->end(), static_mesh_ptr) > 0;
                    
                    if (ImGui::Selectable(path.c_str(), is_selected))
                    {
                        if (is_selected)
                            m_active_static_meshes->erase(remove(m_active_static_meshes->begin(), m_active_static_meshes->end(), static_mesh_ptr), m_active_static_meshes->end());
                        else
                            m_active_static_meshes->emplace_back(static_mesh_ptr);
                    }
                        
                }
                ImGui::EndCombo();
            }
    }
};


class ShaderProperty : public PropertiesUIProperty
{
    Shader* m_selected_shader = nullptr;
    std::vector<Shader*> m_shaders;
    
public:
    ShaderProperty(const std::vector<Shader*>& shaders, Shader* selected_shader)
    {
        SetName("Shader");
        m_selected_shader = selected_shader;
        m_shaders = shaders;
    }

    void Render() override
    {
        int index = std::ranges::find(m_shaders, m_selected_shader) - m_shaders.begin();
        
        const char* combo_preview_value = !m_selected_shader ? "NONE" : "value";
        
        if (ImGui::BeginCombo(GetName().c_str(), combo_preview_value, ImGuiComboFlags_WidthFitPreview))
        {
            for (Shader* const& shader : m_shaders)
            {
                if (ImGui::Selectable(std::to_string(index).c_str()))
                    m_selected_shader = shader;
            }
            
            ImGui::EndCombo();
        }
    }
};

