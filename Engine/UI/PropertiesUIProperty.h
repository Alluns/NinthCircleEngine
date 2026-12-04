#pragma once
#include <string>
#include <glm/gtc/type_ptr.hpp>

#include "imgui.h"
#include "../Transform.h"
#include "../Objects/Object.h"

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
