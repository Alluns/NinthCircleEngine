#pragma once
#include <string>
#include <fstream>
#include <map>

#include "Object.h"

class SceneParser
{
    static inline SceneParser* m_singleton;
    
    std::fstream m_file;
    
private:
    SceneParser() = default;
    
    void SaveObjects(Object* object, std::string current_path = "");
    void LoadObject(std::map<std::string, Object*>& objects_list, std::stringstream& ss);
    
public:
    ~SceneParser();
    
    SceneParser(SceneParser &other) = delete;
    void operator=(const SceneParser&) = delete;
    static SceneParser* GetInstance() { return !m_singleton ? m_singleton = new SceneParser : m_singleton; }
    
    void SaveScene();
    void LoadScene(const std::string& path);
};
