#pragma once

class BaseUIElement
{
protected:
    // 'is_locked' determines whether the UI element can be dragged around.
    bool m_is_locked = false;
    
    // 'is_collapsible' determines whether the UI element should expand or shrink depending on if the cursor is hovering it.
    bool m_is_collapsible = false;
    
public:
    virtual ~BaseUIElement() = default;
    
    void SetIsLocked(const bool value) { m_is_locked = value; }
    bool GetIsLocked() const { return m_is_locked; }
    
    void SetIsCollapsible(const bool value) { m_is_collapsible = value; }
    bool IsCollapsible() const { return m_is_collapsible; }
    
    virtual void Render() {}
};
