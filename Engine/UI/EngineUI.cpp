#include "EngineUI.h"

#include "HierarchyUI.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "PropertiesUI.h"

EngineUI::~EngineUI()
{
    for (BaseUIElement*& element : m_elements)
        delete element;
}

void EngineUI::Render()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    for (BaseUIElement* const& element : m_elements)
        element->Render();
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    
    ImGui::UpdatePlatformWindows();
    ImGui::RenderPlatformWindowsDefault();
}

void EngineUI::LoadDefaultLayout()
{
    for (BaseUIElement*& element : m_elements)
        delete element;
    
    m_elements.emplace_back(new HierarchyUI);
    m_elements.emplace_back(new PropertiesUI);
}
