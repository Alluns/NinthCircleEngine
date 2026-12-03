#pragma once
#include "BaseUIElement.h"
#include "imgui.h"
#include "../Objects/Object.h"

struct HierarchyNode
{
    const char*         Name;
    const char*         Type;
    std::vector<int>    ChildIndices = {};
    
    static void DisplayNode(const HierarchyNode node, const std::vector<HierarchyNode> all_nodes)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        constexpr ImGuiTreeNodeFlags node_base_flags = ImGuiTreeNodeFlags_SpanAllColumns | ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_DrawLinesFull;
        ImGuiTreeNodeFlags node_flags = node_base_flags  | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_OpenOnArrow;
        ImGuiTreeNodeFlags node_leaf_flags = node_base_flags | ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        if (!node.ChildIndices.empty())
        {
            if (ImGui::TreeNodeEx(node.Name, node_flags))
            {
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(node.Type);

                for (const int& child_index : node.ChildIndices)
                    DisplayNode(all_nodes[child_index], all_nodes);
                
                ImGui::TreePop();
            }
        }
        else if (ImGui::TreeNodeEx(node.Name, node_leaf_flags))
        {
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(node.Type);
        }
    }
};

class HierarchyUI: public BaseUIElement
{
    std::vector<HierarchyNode> m_nodes = {
        { "root", "Object", {1, 3}},
        { "Camera", "Camera", {2}},
        { "Controller", "Controller"},
        { "Soule","Mesh"},
    };
    
public:
    void Render() override;
    
    void Populate(Object* const& root);
};