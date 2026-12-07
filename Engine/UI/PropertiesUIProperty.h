#pragma once
#include <map>
#include <string>
#include <glm/gtc/type_ptr.hpp>

#include "imgui.h"
#include "../AssetManager.h"
#include "../Shader.h"
#include "../Transform.h"
#include "../Objects/Mesh.h"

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


class StaticMeshProperty : public PropertiesUIProperty
{
public:
    Mesh* m_mesh_reference;
    StaticMesh* m_static_mesh;
    int m_index;
    
    StaticMeshProperty(Mesh* mesh, StaticMesh*& static_mesh, const int index)
    {
        m_mesh_reference = mesh;
        m_static_mesh = static_mesh;
        m_index = index;
    }

    void Render() override
    {
        if (ImGui::Button(("Static Mesh##" + std::to_string(m_index)).c_str())) { ImGui::OpenPopup(("static_mesh_popup##" + std::to_string(m_index)).c_str()); }
        ImGui::SameLine();
        ImGui::TextUnformatted(m_static_mesh ? m_static_mesh->GetName().c_str() : "<None>");
        
        if (ImGui::BeginPopup(("static_mesh_popup##" + std::to_string(m_index)).c_str()))
        {
            ImGui::SeparatorText("Static Meshes");

            for (const auto& [path, static_mesh] : AssetManager::GetInstance()->GetAllStaticMeshes())
                if (ImGui::Selectable((static_mesh->GetName() + " [" + path + "]").c_str()))
                    m_mesh_reference->m_static_meshes[m_index] = static_mesh;
            
            ImGui::EndPopup();
        }

        if (m_static_mesh)
        {
            if (ImGui::Button(("Shader##" + std::to_string(m_index)).c_str())) { ImGui::OpenPopup(("shader_popup##" + std::to_string(m_index)).c_str()); }
            ImGui::SameLine();
            ImGui::TextUnformatted(m_static_mesh->GetShader() ? m_static_mesh->GetShader()->GetName().c_str() : "<None>");
            
            if (ImGui::BeginPopup(("shader_popup##" + std::to_string(m_index)).c_str()))
            {
                ImGui::SeparatorText("Shaders");

                for (const auto& [path, shader] : AssetManager::GetInstance()->GetAllShaders())
                    if (ImGui::Selectable((shader->GetName() + " [" + path + "]").c_str()))
                        m_static_mesh->SetShader(shader);
            
                ImGui::EndPopup();
            }
            
            if (ImGui::Button(("Texture##" + std::to_string(m_index)).c_str())) { ImGui::OpenPopup(("texture_popup##" + std::to_string(m_index)).c_str()); }
            ImGui::SameLine();
            ImGui::TextUnformatted(m_static_mesh->GetTexture() ? m_static_mesh->GetTexture()->GetName().c_str() : "<None>");
            
            if (ImGui::BeginPopup(("texture_popup##" + std::to_string(m_index)).c_str()))
            {
                ImGui::SeparatorText("Textures");

                for (const auto& [path, texture] : AssetManager::GetInstance()->GetAllTextures())
                    if (ImGui::Selectable((texture->GetName() + " [" + path + "]").c_str()))
                        m_static_mesh->SetTexture(texture);
            
                ImGui::EndPopup();
            }
        }
    }
};


class StaticMeshesProperty : public PropertiesUIProperty
{
public:
    Mesh* m_mesh;
    
    StaticMeshesProperty(Mesh* mesh)
    {
        m_mesh = mesh;
        SetName("Static Meshes");
    }
    
    void Render() override
    {
        if (ImGui::CollapsingHeader(GetName().c_str(), ImGuiTreeNodeFlags_None))
        {
            for (int i = 0; i < m_mesh->m_static_meshes.size(); ++i)
            {
                auto smp = StaticMeshProperty(m_mesh, m_mesh->m_static_meshes[i], i);
                smp.Render();
            }
            
            if (ImGui::Button("+"))
                m_mesh->m_static_meshes.emplace_back(nullptr);
        }
    }
};
