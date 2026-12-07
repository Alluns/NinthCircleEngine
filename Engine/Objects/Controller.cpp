#include "Controller.h"

#include <algorithm>
#include <glm/trigonometric.hpp>
#include <sstream>

#include "../InputManager.h"
#include "../NEngine.h"

Controller::Controller(Object* parent)
{
    SetParent(parent);
}

Controller::Controller(Object* parent, Object* target)
{
    SetParent(parent);
    SetTarget(target);
}

void Controller::Update(const float delta_time)
{
    Object::Update(delta_time);
    
    if (!InputManager::GetInstance()->IsFocused()) { return; }

    if (m_target)
    {
        // ROTATION
        glm::dvec2 delta = InputManager::GetInstance()->GetMouseDelta();
    
        delta *= m_mouse_sensitivity;
    
        m_yaw   += static_cast<float>(delta.x);
        m_pitch -= static_cast<float>(delta.y);
    
        m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
    
        glm::vec3 mouse_direction;
        mouse_direction.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
        mouse_direction.y = sin(glm::radians(m_pitch));
        mouse_direction.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    
        m_target->SetForward(glm::normalize(mouse_direction));
        m_target->SetRight(glm::normalize(glm::cross(m_target->Forward(), m_target->Up())));
    
    
        // POSITION
        glm::vec3 input_direction = {
            InputManager::GetInstance()->IsKeyPressed(GLFW_KEY_W) - InputManager::GetInstance()->IsKeyPressed(GLFW_KEY_S),
            InputManager::GetInstance()->IsKeyPressed(GLFW_KEY_SPACE) - InputManager::GetInstance()->IsKeyPressed(GLFW_KEY_LEFT_CONTROL),
            InputManager::GetInstance()->IsKeyPressed(GLFW_KEY_D) - InputManager::GetInstance()->IsKeyPressed(GLFW_KEY_A)
        };

        if (length(input_direction) > 0.01f)
        {
            glm::vec3 direction = normalize(input_direction);
        
            glm::vec3 offset = (direction.x * m_target->Forward() + direction.y * m_target->Up() + direction.z * m_target->Right()) * m_speed * delta_time;
        
            m_target->SetPosition(m_target->GetPosition() + offset);
        }
    }
}

std::string Controller::GetSaveData()
{
    std::string data;
    
    data += " " + (GetTarget() ? GetTarget()->GetPath() : "NONE");
    data += " " + std::to_string(m_pitch);
    data += " " + std::to_string(m_yaw);
    
    return Object::GetSaveData() + " " + data;
}

void Controller::LoadData(std::stringstream& data_stream)
{
    std::string target_path;
    data_stream >> target_path;

    if (target_path != "NONE" && NEngine::GetWorld()->GetRoot())
        m_target = NEngine::GetWorld()->GetRoot()->GetObjectFromPath(target_path);
    
    data_stream >> m_pitch >> m_yaw;
}
