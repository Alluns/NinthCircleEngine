#include "SceneParser.h"

#include <iostream>
#include <map>
#include <set>

#include "AssetManager.h"
#include "Objects/Camera.h"
#include "Objects/Controller.h"
#include "Objects/Mesh.h"
#include "NEngine.h"

void SceneParser::SaveScene(const std::string& path)
{
    std::ofstream file;
    
    file.open(path);
    
    file << NEngine::GetWorld()->GetRoot()->GetSaveDataRecursive();
    
    file.close();
    
    std::cout << "FINISHED SAVING SCENE.\n";
}

void SceneParser::LoadScene(const std::string& path)
{
    std::map<std::string, Object*> objects_list;
    std::vector<std::stringstream> excess_data;
    std::ifstream file;
    
    file.open(path);
    
    if (!file.is_open())
    {
        std::cout << "Failed to open file: " << path << "\n";
        return;
    }
    
    delete NEngine::GetWorld()->GetRoot();
    
    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty()) { continue; }
        
        std::stringstream ss(line);
        std::string prefix;
        ss >> prefix;
        
        Object* object = nullptr;

             if (prefix == "Object")            { object = new Object(); }
        else if (prefix == "Mesh")              { object = new Mesh(); }
        else if (prefix == "Camera")            { object = new Camera(); }
        else if (prefix == "Controller")        { object = new Controller(); }

        if (!object)
        {
            std::cout << "Failed to create object from line: " << line << "\n";
            continue;
        }
        
        std::string object_path;
        ss >> object_path;
        
        objects_list.insert({object_path, object});
        
        object->LoadObjectData(ss);
        
        // Parenting
        std::string parent_path = object_path;
        const int start = std::max(static_cast<int>(parent_path.length() - object->GetName().length() - 1), 0);
        const int count = static_cast<int>(std::min(object->GetName().length() + 1, parent_path.length()));
    
        parent_path.erase(start, count);
    
        if (parent_path.empty())
        {
            NEngine::GetWorld()->SetRoot(object);
        }
        else if (objects_list.contains(parent_path))
        {
            object->SetParent(objects_list[parent_path]);
        }
        
        object->LoadData(ss);
    }
    
    std::cout << "Finished loading " << objects_list.size() << " objects.\n";
    
    file.close();
}
