#include "HierarchyUI.h"

#include "EngineUI.h"
#include "PropertiesUI.h"
#include "../NEngine.h"

void HierarchyNode::OnClick(::Object* object)
{
    for (BaseUIElement* const& element : EngineUI::GetInstance()->GetUIElements())
    {
        if (typeid(*element) == typeid(PropertiesUI))
            dynamic_cast<PropertiesUI*>(element)->Populate(object);
    }
}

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

        if (!m_nodes.empty())
        {
            HierarchyNode::DisplayNode(m_nodes[0], m_nodes);
        }
        else
        {
            // TODO: This should only be run when the hierarchy changes in 'NEngine'
            PopulateTree(NEngine::GetWorld()->GetRoot());
        }
        
        ImGui::EndTable();
    }
    
    ImGui::End();
}

void HierarchyUI::PopulateTree(Object* const& root)
{
    m_nodes.clear();
    
    AddNodes(root);
}

void HierarchyUI::AddNodes(Object* object)
{
    m_nodes.emplace_back(object);
    
    if (std::vector<Object*> children = object->GetAllChildren(); !children.empty())
    {
        const size_t my_index = m_nodes.size() - 1;
        std::vector<int> child_indices = {};
        
        for (Object* const& child : children)
        {
            child_indices.emplace_back(m_nodes.size());
            AddNodes(child);
        }
    
        m_nodes[my_index].ChildIndices = std::move(child_indices);
    }
}
