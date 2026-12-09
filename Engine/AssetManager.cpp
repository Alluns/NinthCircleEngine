#include "AssetManager.h"

#include <filesystem>
#include <ranges>

#include "OBJ-Loader/OBJ_Loader.h"

AssetManager::~AssetManager()
{
    for (const auto& static_mesh : m_static_meshes | std::views::values) { delete static_mesh; }
}

std::vector<StaticMesh*> AssetManager::LoadOBJFile(const std::string& path)
{
    std::vector<StaticMesh*> static_meshes;
        
    objl::Loader loader;
    
    loader.LoadFile(path);

    for (objl::Mesh loaded_mesh : loader.LoadedMeshes)
    {
        StaticMesh* static_mesh = new StaticMesh;
            
        static_mesh->SetName(loaded_mesh.MeshName);
        static_mesh->InitializeMesh(reinterpret_cast<std::vector<Vertex>&>(loaded_mesh.Vertices), loaded_mesh.Indices);
            
        static_meshes.emplace_back(static_mesh);
    }
        
    return static_meshes;
}

std::vector<StaticMesh*> AssetManager::LoadStaticMeshes(const std::string& path, Shader* shader)
{
    bool dupe = false;
    
    for (const auto& key : m_static_meshes | std::views::keys)
        if (key.starts_with(path))
        {
            dupe = true;
            break;
        }
    
    // If it already exists
    if (dupe)
    {
        std::vector<StaticMesh*> static_meshes;

        for (std::pair<std::string, StaticMesh*> static_mesh : m_static_meshes)
        {
            if (static_mesh.first.starts_with(path)) { static_meshes.emplace_back(static_mesh.second); }
        }
        
        return static_meshes;
    }
    
    // Otherwise load it from the path
    std::vector<StaticMesh*> static_meshes = LoadOBJFile(path);

    for (StaticMesh* static_mesh : static_meshes)
    {
        static_mesh->SetShader(shader);
        m_static_meshes.insert({path + "/" + static_mesh->GetName(), static_mesh});
    }
    
    return static_meshes;
}

Texture* AssetManager::LoadTexture(const std::string& path)
{
    if (m_textures.contains(path)) { return m_textures[path]; }
    
    std::filesystem::path p(path);
    
    Texture* texture = new Texture(path);
    texture->SetName(p.filename().string());
    m_textures.insert({path, texture});
    
    return texture;
}

Shader* AssetManager::LoadShader(const std::string& vertex_path, const std::string& fragment_path)
{
    std::string key = vertex_path + " " + fragment_path;
    
    if (m_shaders.contains(key)) { return m_shaders[key]; }
    
    Shader* shader = new Shader(vertex_path, fragment_path);
    m_shaders.insert({key, shader});
    
    shader->Use();
    
    return shader;
}
