// instance_context.cpp -- the singletons of one context
#include "last_error.h"
#include "instance_table.h"

namespace Quazal {

// InstanceContext::Clear -- forgets all singletons. The name is invented.
void InstanceContext::Clear()
{
    for (unsigned int i = 0; i < INSTANCE_COUNT; i++) {
        m_controls[i] = 0;
    }
}

// InstanceContext::~InstanceContext -- forgets all singletons. The name is invented.
InstanceContext::~InstanceContext()
{
    for (unsigned int i = 0; i < INSTANCE_COUNT; i++) {
        m_controls[i] = 0;
    }
}

// InstanceContext::Add -- notes a singleton at a free place. The name is invented.
bool InstanceContext::Add(InstanceControlRoot *control, unsigned int index)
{
    if (index >= INSTANCE_COUNT) {
        SignalError(0, 0, 0xe0000003, 0);
        return false;
    }
    if (m_controls[index] != 0) {
        SignalError(0, 0, 0xe000000f, 0);
        return false;
    }
    m_controls[index] = control;
    return true;
}

// InstanceContext::Remove -- frees the place of a singleton. The name is invented.
bool InstanceContext::Remove(InstanceControlRoot *control, unsigned int index)
{
    if (index >= INSTANCE_COUNT) {
        SignalError(0, 0, 0xe0000003, 0);
        return false;
    }
    m_controls[index] = 0;
    return true;
}

// InstanceContext::Get -- the singleton at a place, or 0. The name is invented.
InstanceControlRoot *InstanceContext::Get(unsigned int index)
{
    if (index >= INSTANCE_COUNT) {
        SignalError(0, 0, 0xe0000003, 0);
        return (InstanceControlRoot *)-1;
    }
    return m_controls[index];
}

// InstanceContext::InstanceContext -- makes a context without singletons. The name is invented.
InstanceContext::InstanceContext()
{
    for (unsigned int i = 0; i < INSTANCE_COUNT; i++) {
        m_controls[i] = 0;
    }
    m_bReady = true;
}

// InstanceContext::InstanceContext -- makes a context with one singleton. The name is invented.
InstanceContext::InstanceContext(InstanceControlRoot *control, unsigned int index) : m_bReady(false)
{
    for (unsigned int i = 0; i < INSTANCE_COUNT; i++) {
        m_controls[i] = 0;
    }
    if (Add(control, index)) {
        m_bReady = true;
    }
}

} // namespace Quazal
