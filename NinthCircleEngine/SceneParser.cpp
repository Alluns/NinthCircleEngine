#include "SceneParser.h"

#include <iostream>
#include <map>

#include "Camera.h"
#include "Controller.h"
#include "Mesh.h"
#include "NinthCircleEngineContext.h"

void SceneParser::SaveObjects(Object* object, std::string current_path)
{
    // path to current object
    std::string path = current_path + "/" + object->GetName();
    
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
    
    std::string type_specific;
    
    // if (typeid(object) == typeid(Controller))
    // {
    //     add something specific to type_specific
    // }
    
    m_file << "object: " << path << " | " << type << " | " << transform << " | " << type_specific << '\n';
    
    // recursion
    for (Object* const& child : object->GetAllChildren())
        SaveObjects(child, path);
}

void SceneParser::LoadObject(std::map<std::string, Object*>& objects_list, std::stringstream& ss)
{
    char trash;
    
    // Path
    std::string path;
    ss >> path;
    
    // Object
    std::string type;
    ss >> type;
    
    Object* object;
         if (type == "Mesh")            { object = new Mesh; }
    else if (type == "Camera")          { object = new Camera; }
    else if (type == "Controller")      { object = new Controller; }
    else                                { object = new Object; }
    
    // Transform
    glm::vec3 pos;
    ss >> trash >> pos.x >> pos.y >> pos.z;
    
    glm::vec3 rot;
    ss >> trash >> rot.x >> rot.y >> rot.z;
    
    glm::vec3 sca;
    ss >> trash >> sca.x >> sca.y >> sca.z;
    
    object->SetTransform({pos, rot, sca});
}

void SceneParser::SaveScene()
{
    m_file = std::fstream("my_custom_save_file.txt");
    
    SaveObjects(NinthCircleEngineContext::Engine()->GetRoot());
    
    m_file.close();
    
    std::cout << "FINISHED SAVING SCENE.\n";
}

void SceneParser::LoadScene(const std::string& path)
{
    std::map<std::string, Object*> objects_list;
    
    m_file = std::fstream(path);
    
    if (!m_file.is_open())
    {
        std::cout << "Failed to open file: " << path << "\n";
        return;
    }
    
    std::string line;
    while (std::getline(m_file, line))
    {
        std::stringstream ss(line);
        std::string prefix;
        ss >> prefix;

        if (prefix == "object:")
        {
            LoadObject(objects_list, ss);
        }
        
    }
    
    m_file.close();
}
