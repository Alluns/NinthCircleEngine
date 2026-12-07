#pragma once
#include <string>
#include <vector>

#include "../Transform.h"

class Object
{
    Transform m_transform = Transform::zero();
    std::string m_name = "Object";
    
    glm::vec3 m_forward  = {0, 0, -1.0f};
    glm::vec3 m_up       = {0, 1.0f, 0};
    glm::vec3 m_right    = {1.0f, 0, 0};
    
    Object* m_parent = nullptr;
    std::vector<Object*> m_children = {};
    
    std::string GetObjectSaveData();
    
protected:
    virtual std::string GetSaveData() { return GetObjectSaveData(); }
    
public:
    virtual ~Object();
    explicit Object() = default;
    explicit Object(const std::string& name);
    
    virtual void Update(float delta_time);
    virtual void Draw();
    
    std::string GetSaveDataRecursive();
    
    void LoadObjectData(std::stringstream& data_stream);
    virtual void LoadData(std::stringstream& data_stream) {}
    
    std::string GetPath();
    Object* GetObjectFromPath(const std::string& path);
    
    std::string GetName() { return m_name; }
    void SetName(const std::string& value) { m_name = value; }
    
    glm::vec3 Forward() const { return m_forward; }
    glm::vec3 Right()   const { return m_right; }
    glm::vec3 Up()      const { return m_up; }
    
    void SetForward(glm::vec3 direction) { m_forward = direction; }
    void SetRight(glm::vec3 direction)   { m_right = direction; }
    void SetUp(glm::vec3 direction)      { m_up = direction; }
    
    
    Transform& GetTransformRef() { return m_transform; }
    Transform GetTransform() const;
    Transform GetLocalTransform() const { return m_transform; }
    void SetTransform(const Transform& transform) { m_transform = transform; }
    
    glm::vec3 GetPosition() const;
    glm::vec3 GetLocalPosition() const { return m_transform.GetPosition(); }
    void SetPosition(const glm::vec3 position) { m_transform.SetPosition(position); }
    
    glm::vec3 GetRotation() const;
    glm::vec3 GetLocalRotation() const { return m_transform.GetRotation(); }
    void SetRotation(const glm::vec3 rotation) { m_transform.SetRotation(rotation); }
    
    glm::vec3 GetScale() const;
    glm::vec3 GetLocalScale() const { return m_transform.GetScale(); }
    void SetScale(const glm::vec3 scale) { m_transform.SetScale(scale); }
    
    
    Object* GetParent() const { return m_parent; }
    Object* GetRootParent(); 
    void SetParent(Object* object);
    
    std::vector<Object*> GetAllChildren() { return m_children; }
    void RemoveChild(const Object* object);

    /**
     * 
     * @tparam T
     * @return Returns the first object attached to, and including, this object of type 'T'. Otherwise, returns 'nullptr'.
     */
    template <typename T>
    T* GetFirstOfType();
    
private:
    void AddChild(Object* object);
};

template <typename T>
T* Object::GetFirstOfType()
{
    if (typeid(*this) == typeid(T)) { return static_cast<T*>(this); }

    if (m_children.empty()) { return nullptr; }

    for (Object* child : GetAllChildren())
        if (typeid(*child) == typeid(T))
            return static_cast<T*>(child);
        
    for (Object* child : GetAllChildren())
        if (T* object = child->GetFirstOfType<T>())
            return object;

    return nullptr;
}
