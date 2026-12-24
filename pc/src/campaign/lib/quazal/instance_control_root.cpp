// instance_control_root.cpp -- how singletons enter and leave the table, and the contexts of the program
#include "last_error.h"
#include "instance_table.h"
#include "pseudo_global_variable.h"

namespace Quazal {

// InstanceControlRoot::InstanceControlRoot -- enters the table. The name is invented.
InstanceControlRoot::InstanceControlRoot(unsigned int index, unsigned int context)
{
    ScopedLock lock(s_lock);
    m_bAdded = false;
    if (!InstanceTable::s_table.Add(this, index, context)) {
        return;
    }
    m_context = context;
    m_index = index;
    m_pInstance = 0;
    m_bAdded = true;
}

// InstanceControlRoot::~InstanceControlRoot -- leaves the table. The name is invented.
InstanceControlRoot::~InstanceControlRoot()
{
    ScopedLock lock(s_lock);
    if (m_bAdded) {
        InstanceTable::s_table.Remove(this, m_index, m_context);
    }
}

// InstanceControlRoot::SetInstance -- says which object the entry stands for. The name is invented.
void InstanceControlRoot::SetInstance(void *instance)
{
    ScopedLock lock(s_lock);
    m_pInstance = instance;
}

// Context::Create -- makes a context with the first values of all variables. The name is invented.
unsigned int Context::Create()
{
    ScopedLock lock(InstanceControlRoot::s_lock);
    unsigned int context = InstanceTable::s_table.CreateContext();
    PseudoGlobalVariableRoot::ResetAll(context);
    return context;
}

// Context::Delete -- gives a context back. The name is invented.
bool Context::Delete(unsigned int context)
{
    ScopedLock lock(InstanceControlRoot::s_lock);
    if (!InstanceTable::s_table.DeleteContext(context)) {
        return false;
    }
    return true;
}

// Context::Allocate -- makes room for contexts. The name is invented.
void Context::Allocate(unsigned int count)
{
    ScopedLock lock(InstanceControlRoot::s_lock);
    InstanceTable::s_table.AllocateContexts(count);
}

// Context::Free -- gives all contexts but the first back. The name is invented.
void Context::Free()
{
    ScopedLock lock(InstanceControlRoot::s_lock);
    InstanceTable::s_table.FreeContexts();
}

// Context::GetHighest -- the highest number of a context. The name is invented.
unsigned int Context::GetHighest()
{
    ScopedLock lock(InstanceControlRoot::s_lock);
    return InstanceTable::s_table.GetHighestContext();
}

// InstanceControlRoot::FindContext -- the context in which a singleton lives. The name is invented.
unsigned int InstanceControlRoot::FindContext(InstanceControlRoot *control, unsigned int index)
{
    ScopedLock lock(s_lock);
    return InstanceTable::s_table.FindContext(control, index);
}

// Context::IsValid -- whether a context exists. The name is invented.
bool Context::IsValid(unsigned int context)
{
    ScopedLock lock(InstanceControlRoot::s_lock);
    return InstanceTable::s_table.HasContext(context);
}

// Context::Switch -- guess: refuses to change the context when there is only one. The name is invented.
bool Context::Switch(unsigned int context)
{
    if (!InstanceTable::s_table.m_bSeveral) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    return true;
}

// InstanceControl::~InstanceControl -- leaves the table. The name is invented.
InstanceControl::~InstanceControl()
{
}

} // namespace Quazal
