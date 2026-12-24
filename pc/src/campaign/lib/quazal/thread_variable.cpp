// thread_variable.cpp -- the registry of the thread variables of the Quazal Net-Z library
#include "thread_variable.h"

namespace Quazal {

// ThreadVariableRegistry::ForgetAll -- drops every value of every thread variable. The name is invented.
void ThreadVariableRegistry::ForgetAll()
{
    ScopedLock lock(m_lock);
    std::list<ThreadVariableRoot *, MemAllocator<ThreadVariableRoot *> >::iterator variable;
    for (variable = m_variables.begin(); variable != m_variables.end(); variable++) {
        (*variable)->ForgetAll();
    }
}

// ThreadVariableRegistry::ForgetCurrentThread -- drops the values of the calling thread. The name is invented.
void ThreadVariableRegistry::ForgetCurrentThread()
{
    ScopedLock lock(m_lock);
    std::list<ThreadVariableRoot *, MemAllocator<ThreadVariableRoot *> >::iterator variable;
    for (variable = m_variables.begin(); variable != m_variables.end(); variable++) {
        (*variable)->ForgetCurrentThread();
    }
}

// ThreadVariableRegistry::Remove -- takes a variable off the list. The name is invented.
void ThreadVariableRegistry::Remove(ThreadVariableRoot *variable)
{
    ScopedLock lock(m_lock);
    m_variables.remove(variable);
}

// ThreadVariableRegistry::Add -- puts a variable at the end of the list. The name is invented.
void ThreadVariableRegistry::Add(ThreadVariableRoot *variable)
{
    ScopedLock lock(m_lock);
    m_variables.push_back(variable);
}

// ThreadVariableRegistry::GetInstance -- the one registry, made at the first call. The name is invented.
ThreadVariableRegistry *ThreadVariableRegistry::GetInstance()
{
    static ThreadVariableRegistry s_registry;
    return &s_registry;
}

// ThreadVariableRoot::~ThreadVariableRoot -- takes the variable off the registry. The name is invented.
ThreadVariableRoot::~ThreadVariableRoot()
{
    ThreadVariableRegistry::GetInstance()->Remove(this);
}

// ThreadVariableRoot::ForgetAll -- nothing to drop here. The name is invented.
void ThreadVariableRoot::ForgetAll()
{
}

// ThreadVariableRoot::ForgetCurrentThread -- nothing to drop here. The name is invented.
void ThreadVariableRoot::ForgetCurrentThread()
{
}

// ThreadVariableRoot::ThreadVariableRoot -- enters the variable in the registry. The name is invented.
ThreadVariableRoot::ThreadVariableRoot()
{
    ThreadVariableRegistry::GetInstance()->Add(this);
}

} // namespace Quazal
