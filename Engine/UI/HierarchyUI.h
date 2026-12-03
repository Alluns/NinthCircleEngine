#pragma once
#include "BaseUIElement.h"
#include "imgui.h"
#include "../Objects/Object.h"

struct HierarchyNode
{
    const char*     Name;
    const char*     Type;
    int             ChildIdx;
    int             ChildCount;
    static void DisplayNode(const HierarchyNode node, const std::vector<HierarchyNode> all_nodes)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        const bool has_child = node.ChildCount > 0;

        constexpr ImGuiTreeNodeFlags node_base_flags = ImGuiTreeNodeFlags_SpanAllColumns | ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_DrawLinesFull;
        ImGuiTreeNodeFlags node_flags = node_base_flags  | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_OpenOnArrow;
        ImGuiTreeNodeFlags node_leaf_flags = node_base_flags | ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        if (has_child)
        {
            if (ImGui::TreeNodeEx(node.Name, node_flags))
            {
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(node.Type);
                
                for (int child_n = 0; child_n < node.ChildCount; child_n++)
                    DisplayNode(all_nodes[node.ChildIdx + child_n], all_nodes);
                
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
        { "root", "Object", 1, 2},
        { "Camera", "Camera", 3, 1},
        { "Soule","Mesh", -1,0},
        { "Controller", "Controller", -1, 0},
    };
    
public:
    void Render() override;
    
    void Populate(Object* const& root);
};