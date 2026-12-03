#include "HierarchyUI.h"

void HierarchyUI::Render()
{
    BaseUIElement::Render();
    
    ImGui::Begin("Hierarchy");
    
    static ImGuiTableFlags table_flags = ImGuiTableFlags_BordersV | ImGuiTableFlags_BordersOuterH | ImGuiTableFlags_Resizable | ImGuiTableFlags_RowBg | ImGuiTableFlags_NoBordersInBody;
    const float text_base_width = ImGui::CalcTextSize("A").x;
    
    if (ImGui::BeginTable("hierarchy", 2, table_flags))
    {
        ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_NoHide);
        ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, text_base_width * 12.0f);
        ImGui::TableHeadersRow();
        
        HierarchyNode::DisplayNode(m_nodes[0], m_nodes);

        ImGui::EndTable();
    }
    
    ImGui::End();
}

void HierarchyUI::Populate(Object* const& root)
{
    
}
