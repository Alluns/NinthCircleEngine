#pragma once
#include <vector>

#include "BaseUIElement.h"

class EngineUI
{
    static inline EngineUI* m_singleton;
    
    std::vector<BaseUIElement*> m_elements;
    
private:
    EngineUI() = default;
    
public:
    ~EngineUI();
    
    EngineUI(EngineUI &other) = delete;
    void operator=(const EngineUI&) = delete;
    static EngineUI* GetInstance() { return !m_singleton ? m_singleton = new EngineUI : m_singleton; }
    
    std::vector<BaseUIElement*> GetUIElements() { return m_elements; }
    
    void Render();
    
    void LoadDefaultLayout();
};
