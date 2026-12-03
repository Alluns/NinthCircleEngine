#pragma once
#include <string>
#include <fstream>
#include <map>

#include "Objects/Object.h"

class SceneParser
{
    static inline SceneParser* m_singleton;
    
    std::ofstream m_output;
    std::ifstream m_input;
    
private:
    SceneParser() = default;

    std::string GetTypeSpecificString(Object* const& object);
    void SaveObjects(Object* object, std::string current_path = ".");
    void LoadObject(std::map<std::string, Object*>& objects_list, std::stringstream& ss);
    
public:
    ~SceneParser();
    
    SceneParser(SceneParser &other) = delete;
    void operator=(const SceneParser&) = delete;
    static SceneParser* GetInstance() { return !m_singleton ? m_singleton = new SceneParser : m_singleton; }
    
    void SaveScene(const std::string& path);
    void LoadScene(const std::string& path);
};
