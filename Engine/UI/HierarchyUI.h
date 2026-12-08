#pragma once
#include "BaseUIElement.h"
#include "imgui.h"
#include "../Objects/Object.h"

struct HierarchyNode
{
    Object*             Object;
    std::vector<int>    ChildIndices = {};
    
    static void OnClick(class Object* object);
    
    static void DisplayNode(const HierarchyNode node, const std::vector<HierarchyNode>& all_nodes)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        constexpr ImGuiTreeNodeFlags node_base_flags = ImGuiTreeNodeFlags_SpanAllColumns | ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_DrawLinesFull;
        constexpr ImGuiTreeNodeFlags node_flags = node_base_flags  | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_OpenOnArrow;
        constexpr ImGuiTreeNodeFlags node_leaf_flags = node_base_flags | ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        std::string name = node.Object->GetName();
        std::string type_name = typeid(*node.Object).name();
        type_name.erase(0, type_name.find_first_of(' ') + 1);
        
        if (!node.ChildIndices.empty())
        {
            if (ImGui::TreeNodeEx(name.c_str(), node_flags))
            {
                // if (ImGui::BeginPopupContextItem())
                // {
                //     ImGui::Text(("Do you want to delete '" + name + "'?").c_str());
                //     if (ImGui::Button("DELETE."))
                //     {
                //         delete node.Object;
                //         ImGui::CloseCurrentPopup();
                //     }
                //     ImGui::EndPopup();
                // }
                
                if (ImGui::IsItemClicked()) { OnClick(node.Object); }
                
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(type_name.c_str());

                for (const int& child_index : node.ChildIndices)
                    DisplayNode(all_nodes[child_index], all_nodes);
                
                ImGui::TreePop();
            }
        }
        else if (ImGui::TreeNodeEx(name.c_str(), node_leaf_flags))
        {
            if (ImGui::IsItemClicked()) { OnClick(node.Object); }
            
            if (node.Object->GetParent() && ImGui::BeginPopupContextItem())
            {
                ImGui::Text(("Do you want to delete '" + name + "'?").c_str());
                if (ImGui::Button("DELETE."))
                {
                    delete node.Object;
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }
            
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(type_name.c_str());
        }
    }
};

class HierarchyUI: public BaseUIElement
{
    std::vector<HierarchyNode> m_nodes;

private:
    void AddNodes(Object* object);
    
public:
    void Render() override;

    void PopulateTree(Object* const& root);
};