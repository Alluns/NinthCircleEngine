#pragma once

#include <filesystem>

#include "Objects/Object.h"
#include "UI/EngineUI.h"

class NEngine
{
    static inline NEngine* m_singleton;
    
    bool m_is_running = true;
    float m_delta_time = 0.0f;
    float m_last_frame = 0.0f;
    double m_engine_time_milliseconds = 0.0f; 
    
    std::string m_project_path;
    
    Object* m_root = new Object("root");
    
    EngineUI* m_engine_ui = new EngineUI;
    
private:
    NEngine() = default;
    
    // bool LoadConfig();
    bool InitializeGLFW();
    bool InitializeGLAD();
    bool InitializeImGui();
    bool InitializeEngine();
    
    void Update();
    void Logic();
    void Render();
    
    void SetRoot(Object* object) { m_root = object; }
    void SetProjectPath(const std::string& path) { m_project_path = path; }
    
public:
    NEngine(NEngine &other) = delete;
    void operator=(const NEngine&) = delete;
    static NEngine* GetWorld() { return !m_singleton ? m_singleton = new NEngine : m_singleton; }
    
    void Start();
    void Exit();
    
    /**
     * @return The scene's root object, or 'nullptr' if the scene doesn't have any objects.
     */
    Object* GetRoot() const { return m_root; }
    
    float DeltaTime() const { return m_delta_time; }
    double GetTime() const { return m_engine_time_milliseconds; }
    int GetTimeSeconds() const { return static_cast<int>(floor(m_engine_time_milliseconds / 1000)); }
    
    std::string GetProjectPath() { return m_project_path; }
};
