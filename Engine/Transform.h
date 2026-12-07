#pragma once
#include <string>
#include <glm/vec3.hpp>
#include <glm/ext/matrix_float4x4.hpp>

class Transform
{
    glm::vec3 m_position;
    glm::vec3 m_rotation;
    glm::vec3 m_scale;
    
public:
    Transform();
    Transform(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);
    
    Transform operator+(const Transform& other) const;

    static Transform zero() { return {{0, 0, 0}, {0, 0, 0}, {1, 1, 1}}; }
    
    std::string str() const;
    
    glm::vec3& GetPositionRef() { return m_position; }
    glm::vec3 GetPosition() const { return m_position; }
    void SetPosition(const glm::vec3 position)  { m_position = position; }
    
    glm::vec3& GetRotationRef() { return m_rotation; }
    glm::vec3 GetRotation() const { return m_rotation; }
    void SetRotation(const glm::vec3 rotation)  { m_rotation = rotation; }
    
    glm::vec3& GetScaleRef() { return m_scale; }
    glm::vec3 GetScale() const { return m_scale; }
    void SetScale(const glm::vec3 scale)  { m_scale = scale; }
    
    glm::mat4 Get4xMatrix();
};
