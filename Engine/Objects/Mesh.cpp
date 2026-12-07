#include "Mesh.h"

#include <map>
#include <sstream>

#include "../AssetManager.h"


Mesh::Mesh(const Transform& transform, const std::vector<StaticMesh*>& static_meshes, Shader* shader)
{
    SetTransform(transform);
    m_static_meshes = static_meshes;
    m_shader = shader;
}

Mesh::Mesh(const Transform& transform, StaticMesh* static_mesh, Shader* shader)
{
    SetTransform(transform);
    m_static_meshes = {static_mesh};
    m_shader = shader;
}

void Mesh::Draw()
{
    m_transMat = GetTransform().Get4xMatrix();
    
    for (StaticMesh*& static_mesh : m_static_meshes)
    {
        static_mesh->Draw(m_shader, m_transMat);
    }
}

std::string Mesh::GetSaveData()
{   
    std::string data;
    const std::map<std::string, Shader*> loaded_shaders = AssetManager::GetInstance()->GetAllShaders();
    const std::map<std::string, StaticMesh*> loaded_static_meshes = AssetManager::GetInstance()->GetAllStaticMeshes();
    const std::map<std::string, Texture*> loaded_textures = AssetManager::GetInstance()->GetAllTextures();
    
    for (const std::pair<const std::string, Shader*>& shader : loaded_shaders)
        if (shader.second == m_shader)
        {
            data += " " + shader.first;
            break;
        }
    
    for (StaticMesh* const& static_mesh : m_static_meshes)
        for (const std::pair<const std::string, StaticMesh*>& loaded_static_mesh : loaded_static_meshes)
            if (static_mesh == loaded_static_mesh.second)
            {
                data += " " + loaded_static_mesh.first;

                for (const std::pair<const std::string, Texture*>& texture : loaded_textures)
                    if (static_mesh->GetTexture() == texture.second)
                    {
                        data += " " + texture.first;
                        break;
                    }
                break;
            }
    
    return Object::GetSaveData() + " " + data;
}

void Mesh::LoadData(std::stringstream& data_stream)
{
    std::string vertex_shader_path;
    std::string fragment_shader_path;
    data_stream >> vertex_shader_path >> fragment_shader_path;
    
    m_shader = AssetManager::GetInstance()->LoadShader(vertex_shader_path, fragment_shader_path);
    
    /* TODO: The way static meshes are currently loaded is unsustainable.
     * Since static meshes are saved in the AssetManager with both the .obj path AND their individual name
     * loading them from scratch doesn't work here.
    */ 
    std::map<std::string, StaticMesh*> loaded_static_meshes = AssetManager::GetInstance()->GetAllStaticMeshes();
    
    std::string static_mesh_path;
    while (data_stream >> static_mesh_path)
    {
        std::string texture_path;
        data_stream >> texture_path;
        
        StaticMesh* static_mesh = loaded_static_meshes[static_mesh_path];
        static_mesh->SetTexture(AssetManager::GetInstance()->LoadTexture(texture_path));
        
        m_static_meshes.emplace_back(static_mesh);
    }
}
