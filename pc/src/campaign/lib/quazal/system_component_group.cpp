// system_component_group.cpp -- a part of the library that is made of other parts
#include <algorithm>

#include "list.h"
#include "log.h"
#include "system_component.h"

namespace Quazal {

// Starts and stops several components together. The names are invented.
class SystemComponentGroup : public SystemComponent {
public:
    SystemComponentGroup(const String &name);                                           // 0x4c3120
    virtual ~SystemComponentGroup();                                                    // slot 0
    virtual void TraceStatus(int kind);                                                 // slot 6: 0x4c2bc0
    virtual void DoWork();                                                              // slot 17: 0x4c2e00

    SystemComponent *Find(State state);                                                 // 0x4c2ea0
    SystemComponent *Find(const String &name);                                          // 0x4c2ed0
    bool Remove(SystemComponent *component);                                            // 0x4c2f80
    bool Add(SystemComponent *component);                                               // 0x4c3280

private:
    State TestComponents();                                                             // 0x4c2c30

    // EraseComponent -- takes an entry out of the list unless it is the end. The name is invented.
    void EraseComponent(List<SystemComponent *>::iterator i)
    {
        if (i != m_components.end()) {
            m_components.erase(i);
        }
    }

    List<SystemComponent *> m_components;       // +0x18
};

// VIEW: what the group reads in SystemComponent, to be joined with system_component.h
class ComponentParts : public ReferenceCounted {
public:
    const String &GetName() const { return m_name; }
    unsigned int GetUseCount() const { return m_useCount; }

private:
    String m_name;                  // +0x08
    SystemComponent::State m_state; // +0x0c
    unsigned int m_useCount;        // +0x10
};

// CombineStates -- the state of a group whose components have these states. The name is invented.
SystemComponent::State CombineStates(unsigned int states);                              // 0x4c2780

// GetStateInUse -- the state of a component that somebody uses. The name is invented.
SystemComponent::State GetStateInUse(SystemComponent::State state)
{
    if (state == SystemComponent::Ready || state == SystemComponent::ReadyInUse) {
        return SystemComponent::ReadyInUse;
    }
    if (state == SystemComponent::Terminating || state == SystemComponent::TerminatingInUse) {
        return SystemComponent::TerminatingInUse;
    }
    return SystemComponent::Unknown;
}

// SystemComponentGroup::TraceStatus -- logs the states of the components. The name is from the base class.
void SystemComponentGroup::TraceStatus(int kind)
{
    TraceIndent indent(2);
    for (List<SystemComponent *>::iterator i = m_components.begin(); i != m_components.end(); ++i) {
        (*i)->LogStatus(kind);
    }
}

// SystemComponentGroup::DoWork -- goes on with the start or the end of the components. The name is from the base class.
void SystemComponentGroup::DoWork()
{
    if (GetState() == Terminating) {
        if (TestComponents() == Terminated || m_components.size() == 0) {
            SetState(Terminated, false);
        } else {
            for (List<SystemComponent *>::iterator i = m_components.begin(); i != m_components.end(); ++i) {
                if ((*i)->GetState() != Terminated) {
                    (*i)->Terminate();
                }
            }
        }
    }
    if (GetState() == Initializing) {
        if (TestComponents() == Ready || m_components.size() == 0) {
            SetState(Ready, false);
        } else {
            for (List<SystemComponent *>::iterator i = m_components.begin(); i != m_components.end(); ++i) {
                if ((*i)->GetState() != Ready) {
                    (*i)->Initialize();
                }
            }
        }
    }
}

// SystemComponentGroup::TestComponents -- the state of all components together. The name is invented.
SystemComponent::State SystemComponentGroup::TestComponents()
{
    unsigned int states = 0;
    for (List<SystemComponent *>::iterator i = m_components.begin(); i != m_components.end(); ++i) {
        states |= (*i)->TestState();
    }
    if (((ComponentParts *)this)->GetUseCount() > 0) {
        return GetStateInUse(CombineStates(states));
    }
    return CombineStates(states);
}

// SystemComponentGroup::Find -- a component with this state, or 0. The name is invented.
SystemComponent *SystemComponentGroup::Find(State state)
{
    for (List<SystemComponent *>::iterator i = m_components.begin(); i != m_components.end(); ++i) {
        if ((*i)->GetState() == state) {
            return *i;
        }
    }
    return 0;
}

// SystemComponentGroup::Find -- the component with this name, or 0. The name is invented.
SystemComponent *SystemComponentGroup::Find(const String &name)
{
    for (List<SystemComponent *>::iterator i = m_components.begin(); i != m_components.end(); ++i) {
        if (((ComponentParts *)*i)->GetName() == name) {
            return *i;
        }
    }
    return 0;
}

// SystemComponentGroup::Remove -- forgets a component. The name is invented.
bool SystemComponentGroup::Remove(SystemComponent *component)
{
    List<SystemComponent *>::iterator i = std::find(m_components.begin(), m_components.end(), component);
    if (i != m_components.end()) {
        EraseComponent(i);
        component->ReleaseReference();
        return true;
    }
    return false;
}

// SystemComponentGroup::SystemComponentGroup -- has no components yet. The name is invented.
SystemComponentGroup::SystemComponentGroup(const String &name) : SystemComponent(name)
{
}

// SystemComponentGroup::Add -- takes one more component. The name is invented.
bool SystemComponentGroup::Add(SystemComponent *component)
{
    m_components.push_back(component);
    component->SetParent(this);
    TestState();
    return true;
}

} // namespace Quazal
