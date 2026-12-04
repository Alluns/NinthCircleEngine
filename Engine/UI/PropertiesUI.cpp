#include "PropertiesUI.h"

void PropertiesUI::Render()
{
    BaseUIElement::Render();
    
    ImGui::Begin("Properties");

    for (PropertiesUIProperty* property : m_properties)
        property->Render();
    
    ImGui::End();
}

void PropertiesUI::Populate(Object* object)
{
    for (PropertiesUIProperty*& property : m_properties)
        delete property;
    
    m_properties.clear();
    
    m_properties.emplace_back(new TransformProperty(object->GetTransformRef()));
}
