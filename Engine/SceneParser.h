#pragma once
#include <string>
#include <fstream>
#include <map>

#include "Objects/Object.h"

class SceneParser
{
    static inline SceneParser* m_singleton;
    
private:
    SceneParser() = default;
    
public:
    ~SceneParser();
    
    SceneParser(SceneParser &other) = delete;
    void operator=(const SceneParser&) = delete;
    static SceneParser* GetInstance() { return !m_singleton ? m_singleton = new SceneParser : m_singleton; }
    
    void SaveScene(const std::string& path);
    void LoadScene(const std::string& path);
};
