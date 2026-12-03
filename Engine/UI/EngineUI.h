#pragma once
#include <vector>

#include "BaseUIElement.h"

class EngineUI
{
    std::vector<BaseUIElement*> m_elements;
    
public:
    EngineUI() = default;
    virtual ~EngineUI();
    
    void Render();
    
    void LoadDefaultLayout();
};
