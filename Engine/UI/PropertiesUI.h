#pragma once
#include "BaseUIElement.h"
#include "PropertiesUIProperty.h"
#include "../Objects/Object.h"

class PropertiesUI : public BaseUIElement
{
private:
    std::vector<PropertiesUIProperty*> m_properties;
    
public:
    void Render() override;
    
    void Populate(Object* object);
};
