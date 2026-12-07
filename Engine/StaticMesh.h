#pragma once
#include <vector>
#include <glm/ext/matrix_float4x4.hpp>

#include "Shader.h"
#include "Texture.h"
#include "Transform.h"

struct Vertex
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

class StaticMesh
{
    unsigned int m_VBO = 0;
    unsigned int m_VAO = 0;
    unsigned int m_EBO = 0;
    
    int m_indexCount = 0;
    
    std::string m_name = "None";
    
    Shader* m_shader = nullptr;
    Texture* m_texture = nullptr;
    
public:
    ~StaticMesh();
    
    void InitializeMesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    void Draw(Shader* shader, glm::mat4 transform_matrix);
    
    std::string GetName() { return m_name; }
    void SetName(const std::string& name) { m_name = name; }

    Texture* GetTexture() const { return m_texture; }
    void SetTexture(Texture* texture) { m_texture = texture; }
    
    Shader* GetShader() const { return m_shader; }
    void SetShader(Shader* shader) { m_shader = shader; }
    
};
