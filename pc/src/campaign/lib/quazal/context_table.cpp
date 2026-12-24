// context_table.cpp -- the singletons of all contexts, from InstanceTable.cpp
#include "last_error.h"
#include "instance_table.h"

namespace Quazal {

// InstanceTable::GetHighestContext -- the highest number of a context. The name is invented.
unsigned int InstanceTable::GetHighestContext()
{
    if (m_pContexts == 0) {
        return 0;
    }
    return m_pContexts->size() - 1;
}

// InstanceTable::CreateContext -- makes a context at the first free place. The name is invented.
unsigned int InstanceTable::CreateContext()
{
    unsigned int count = m_pContexts->size();
    for (unsigned int i = 1; i < count; i++) {
        if ((*m_pContexts)[i] == 0) {
            (*m_pContexts)[i] = new (L"InstanceTable.cpp", 0x44) InstanceContext;
            if ((*m_pContexts)[i]->IsReady()) {
                return i;
            }
            return NO_CONTEXT;
        }
    }
    return NO_CONTEXT;
}

// InstanceTable::DeleteContext -- gives a context back. The name is invented.
bool InstanceTable::DeleteContext(unsigned int context)
{
    if (context < m_pContexts->size()) {
        delete (*m_pContexts)[context];
        (*m_pContexts)[context] = 0;
        return true;
    }
    SignalError(0, 0, 0xe0000003, 0);
    return false;
}

// InstanceTable::AddTo -- notes a singleton of a context that is not the first. The name is invented.
bool InstanceTable::AddTo(InstanceControlRoot *control, unsigned int index, unsigned int context)
{
    if (context < m_pContexts->size()) {
        if ((*m_pContexts)[context] != 0) {
            if ((*m_pContexts)[context]->Add(control, index) == true) {
                return true;
            }
        } else {
            SignalError(0, 0, 0xe0000008, 0);
            return false;
        }
    }
    SignalError(0, 0, 0xe0000003, 0);
    return false;
}

// InstanceTable::RemoveFrom -- forgets a singleton of a context that is not the first. The name is invented.
bool InstanceTable::RemoveFrom(InstanceControlRoot *control, unsigned int index, unsigned int context)
{
    return (*m_pContexts)[context]->Remove(control, index) ? true : false;
}

// InstanceTable::FindContext -- the context in which a singleton lives. The name is invented.
unsigned int InstanceTable::FindContext(InstanceControlRoot *control, unsigned int index)
{
    if (InstanceContext::Get(index) == control) {
        return 0;
    }
    unsigned int count = m_pContexts->size();
    for (unsigned int i = 0; i < count; i++) {
        if ((*m_pContexts)[i] != 0 && (*m_pContexts)[i]->Get(index) == control) {
            return i;
        }
    }
    SignalError(0, 0, 0xa0000006, 0);
    return NO_CONTEXT;
}

// InstanceTable::Add -- notes a singleton of a context. The name is invented.
bool InstanceTable::Add(InstanceControlRoot *control, unsigned int index, unsigned int context)
{
    if (context == 0) {
        if (!InstanceContext::Add(control, index)) {
            return false;
        }
    } else {
        if (!AddTo(control, index, context)) {
            return false;
        }
    }
    return true;
}

// InstanceTable::Remove -- forgets a singleton of a context. The name is invented.
void InstanceTable::Remove(InstanceControlRoot *control, unsigned int index, unsigned int context)
{
    if (context == 0) {
        InstanceContext::Remove(control, index);
    } else {
        RemoveFrom(control, index, context);
    }
}

// InstanceTable::FreeContexts -- gives the room of all contexts back. The name is invented.
void InstanceTable::FreeContexts()
{
    m_pContexts->clear();
    delete m_pContexts;
    m_pContexts = 0;
}

// InstanceTable::AllocateContexts -- makes room for contexts. The name is invented.
void InstanceTable::AllocateContexts(unsigned int count)
{
    m_pContexts = new (L"InstanceTable.cpp", 0x20) Vector<InstanceContext *>(count);
    for (unsigned int i = 0; i < count; i++) {
        (*m_pContexts)[i] = 0;
    }
}

} // namespace Quazal
