#pragma once
#include <string>
#include <fstream>

#include "Object.h"

class SceneParser
{
    static inline SceneParser* m_singleton;
    
    std::ofstream m_file;
    
private:
    SceneParser() = default;
    
    void SaveObjects(Object* object, std::string current_path = "");
    
public:
    ~SceneParser();
    
    SceneParser(SceneParser &other) = delete;
    void operator=(const SceneParser&) = delete;
    static SceneParser* GetInstance() { return !m_singleton ? m_singleton = new SceneParser : m_singleton; }
    
    // void LoadScene(std::string path);
    void SaveScene();
};
