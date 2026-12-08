#include "Object.h"

#include <sstream>

#include "../NEngine.h"


std::string Object::GetObjectSaveData()
{
    std::string data;
    
    std::stringstream raw_type(typeid(*this).name());
    std::string trash;
    
    raw_type >> trash >> data;
    
    data += " " + GetPath();
    data += " " + GetName();
    data += " " + GetTransform().str();
    
    return data;
}

void Object::LoadObjectData(std::stringstream& data_stream)
{
    data_stream >> m_name;
    
    glm::vec3 pos;
    data_stream >> pos.x >> pos.y >> pos.z;
    
    glm::vec3 rot;
    data_stream >> rot.x >> rot.y >> rot.z;
    
    glm::vec3 sca;
    data_stream >> sca.x >> sca.y >> sca.z;
    
    SetTransform({pos, rot, sca});
}

Object::~Object()
{
    if (m_parent)
        m_parent->RemoveChild(this);
    
    for (Object* const& child : m_children)
        delete child;
}

Object::Object(const std::string& name)
{
    m_name = name;
}

void Object::Update(const float delta_time)
{
    for (Object*& child : m_children)
        child->Update(delta_time);
}

void Object::Draw()
{
    for (Object*& child : m_children)
        child->Draw();
}

std::string Object::GetSaveDataRecursive()
{
    std::string data = GetSaveData() + "\n";
    
    for (Object*& child : m_children)
        data += child->GetSaveDataRecursive();
    
    return data;
}

std::string Object::GetPath()
{
    return m_parent ? m_parent->GetPath() + "/" + m_name : m_name;
}

Object* Object::GetObjectFromPath(const std::string& path)
{
    std::string my_path = GetPath();
    
    if (my_path == path) { return this; }

    for (Object* const& child : m_children)
        if (Object* object = child->GetObjectFromPath(path))
            return object;
    
    return nullptr;
}

Transform Object::GetTransform() const { return m_parent ? m_parent->GetTransform() + GetLocalTransform() : GetLocalTransform(); }
glm::vec3 Object::GetPosition()  const { return m_parent ? m_parent->GetPosition()  + GetLocalPosition()  : GetLocalPosition(); }
glm::vec3 Object::GetRotation()  const { return m_parent ? m_parent->GetRotation()  + GetLocalRotation()  : GetLocalRotation(); }
glm::vec3 Object::GetScale()     const { return m_parent ? m_parent->GetScale()     + GetLocalScale()     : GetLocalScale(); }


Object* Object::GetRootParent() { return m_parent ? m_parent->GetRootParent() : this; }


void Object::SetParent(Object* object)
{
    if (m_parent) { m_parent->RemoveChild(this); }
    
    object->AddChild(this);
    m_parent = object;
}

void Object::AddChild(Object* object)
{
    m_children.emplace_back(object);
}

void Object::RemoveChild(const Object* object)
{
    for (size_t i = 0; i < m_children.size(); ++i)
    {
        if (m_children[i] == object)
        {
            // m_children[i]->SetParent(nullptr);
            m_children.erase(m_children.begin() + i);
            return;
        }
    }
}