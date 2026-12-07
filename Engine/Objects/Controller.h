#pragma once
#include "Object.h"

class Controller : public Object
{
protected:
    float m_speed = 8.0f;
    float m_mouse_sensitivity = 0.1f;
    
    float m_pitch = 0.0f;
    float m_yaw = -90.0f;
    
    Object* m_target = nullptr;
    
public:
    Controller() = default;
    Controller(Object* parent);
    Controller(Object* parent, Object* target);
    
    void Update(float delta_time) override;

    void SetTarget(Object* object) { m_target = object; }
    Object* GetTarget() const { return m_target; }

protected:
    std::string GetSaveData() override;

public:
    void LoadData(std::stringstream& data_stream) override;
};
