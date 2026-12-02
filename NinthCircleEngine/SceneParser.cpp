#include "SceneParser.h"

#include <iostream>
#include <map>
#include <set>

#include "AssetManager.h"
#include "Camera.h"
#include "Controller.h"
#include "Mesh.h"
#include "NinthCircleEngineContext.h"

std::string SceneParser::GetTypeSpecificString(Object* const& object)
{
    std::string output;
    
    if (typeid(*object) == typeid(Mesh))
    {
        Shader* shader_pointer = dynamic_cast<Mesh*>(object)->m_shader;
        for (const auto& [string, shader_ptr] : AssetManager::GetInstance()->GetAllShaders())
            if (shader_ptr == shader_pointer)
            {
                output += string + " | ";
                break;
            }
        
        std::set<std::string> obj_paths;
        std::set<std::string> tex_paths;
        
        std::vector<StaticMesh*> static_mesh_ptr = dynamic_cast<Mesh*>(object)->m_static_meshes;
        std::string static_mesh_string;
        for (const auto & mesh_ptr1 : static_mesh_ptr)
        {
            for (auto & [string, mesh_ptr2] : AssetManager::GetInstance()->GetAllStaticMeshes())
                if (mesh_ptr1 == mesh_ptr2)
                {
                    obj_paths.insert(string.substr(0, string.find_last_of('/')));
                    break;
                }
            
            for (auto & [string, tex_ptr] : AssetManager::GetInstance()->GetAllTextures())
                if (tex_ptr == mesh_ptr1->m_texture)
                {
                    tex_paths.insert(string);
                }
                
        }
        

        for (const std::string& obj_path : obj_paths)
            output += obj_path + " ";
        
        output += "| ";
        
        for (const std::string& tex_path : tex_paths)
            output += tex_path + " ";
    }
    
    return output;
}

void SceneParser::SaveObjects(Object* object, std::string current_path)
{
    // object type
    std::stringstream raw_type(typeid(*object).name());
    std::string type;
    std::string trash;
    
    raw_type >> trash;
    raw_type >> type;
    
    // object transform
    std::string transform;
    
    Transform t = object->GetLocalTransform();
    glm::vec3 p = t.m_position;
    glm::vec3 r = t.m_rotation;
    glm::vec3 s = t.m_scale;

    std::stringstream ss;
    
    ss << "p: " << p.x << " " << p.y << " " << p.z <<
         " r: " << r.x << " " << r.y << " " << r.z <<
         " s: " << s.x << " " << s.y << " " << s.z;
    
    transform = ss.str();
    
    // type specific data. !! REMEMBER TO MIRROR ANY CHANGES TO THIS IN THE 'SceneLoad' FUNCTION !!
    
    std::string type_specific = GetTypeSpecificString(object);
    
    
    
    m_output << "object: " << current_path << " | " << object->GetName() << " | " << type << " | " << transform << " | " << type_specific << '\n';
    
    // recursion
    for (Object* const& child : object->GetAllChildren())
        SaveObjects(child, current_path + "/" + object->GetName());
}

void SceneParser::LoadObject(std::map<std::string, Object*>& objects_list, std::stringstream& ss)
{
    std::string trash;
    
    // Path
    std::string path;
    std::string name;
    std::string type;
    
    ss >> path >> trash >> name >> trash >> type >> trash;
    
    // Transform
    glm::vec3 pos;
    ss >> trash >> pos.x >> pos.y >> pos.z;
    
    glm::vec3 rot;
    ss >> trash >> rot.x >> rot.y >> rot.z;
    
    glm::vec3 sca;
    ss >> trash >> sca.x >> sca.y >> sca.z >> trash;
    
    
    Object* object;
         if (type == "Object")          { object = new Object; }
    else if (type == "Mesh")            { object = new Mesh; }
    else if (type == "Camera")          { object = new Camera; }
    else if (type == "Controller")      { object = new Controller; }
    else                                { return; }
    
    object->SetName(name);
    object->SetTransform({pos, rot, sca});

    if (typeid(*object) == typeid(Mesh))
    {
        Mesh* mesh = dynamic_cast<Mesh*>(object);
        
        std::string vert_path;
        std::string frag_path;
        
        ss >> vert_path >> frag_path >> trash;
        
        mesh->m_shader = AssetManager::GetInstance()->LoadShader(vert_path, frag_path);
        
        std::string static_mesh_path;
        ss >> static_mesh_path >> trash;
        std::vector<StaticMesh*> static_meshes = AssetManager::GetInstance()->LoadStaticMeshes(static_mesh_path);

        for (StaticMesh* const& static_mesh : static_meshes)
            mesh->m_static_meshes.emplace_back(static_mesh);

        std::vector<std::string> tex_paths;
        std::string tex_path;
        while (ss >> tex_path){ tex_paths.emplace_back(tex_path); }

        for (int i = 0; i < tex_paths.size(); ++i)
            mesh->m_static_meshes[i]->m_texture = AssetManager::GetInstance()->LoadTexture(tex_paths[i]);
    }
    
    // Parenting stuff
    objects_list.insert({path + "/" + name, object});
    if (objects_list.contains(path)) { object->SetParent(objects_list[path]); }
}

void SceneParser::SaveScene(const std::string& path)
{
    m_output.open(path);
    
    SaveObjects(NinthCircleEngineContext::Engine()->GetRoot());
    
    m_output.close();
    
    std::cout << "FINISHED SAVING SCENE.\n";
}

void SceneParser::LoadScene(const std::string& path)
{
    std::map<std::string, Object*> objects_list;
    
    m_input.open(path);
    
    if (!m_input.is_open())
    {
        std::cout << "Failed to open file: " << path << "\n";
        return;
    }
    
    std::string line;
    while (std::getline(m_input, line))
    {
        std::stringstream ss(line);
        std::string prefix;
        ss >> prefix;

        if (prefix == "object:")
        {
            LoadObject(objects_list, ss);
        }
    }
    
    std::cout << "Finished loading file: " << path << "\n";
    
    delete NinthCircleEngineContext::Engine()->GetRoot();
    NinthCircleEngineContext::Engine()->SetRoot(objects_list["./root"]);
    
    std::cout << "Finished replacing objects. \n";
    
    m_input.close();
}
