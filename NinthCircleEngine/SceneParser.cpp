#include "SceneParser.h"

#include <iostream>

#include "Camera.h"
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

void SceneParser::SaveScene()
{
    m_file = std::ofstream("my_custom_save_file.txt");
    
    SaveObjects(NinthCircleEngineContext::Engine()->GetRoot());
    
    m_file.close();
    
    std::cout << "FINISHED SAVING SCENE.\n";
}
