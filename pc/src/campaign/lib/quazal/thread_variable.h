// thread_variable.h -- variables of the Quazal Net-Z library that have one value for each thread
#ifndef CAMPAIGN_QUAZAL_THREAD_VARIABLE_H
#define CAMPAIGN_QUAZAL_THREAD_VARIABLE_H

#include <list>
#include <map>

#include "critical_section.h"
#include "mem_allocator.h"

namespace Quazal {

unsigned int GetCurrentThreadNumber();      // 0x4bfa10: passes the Win32 thread id on. The name is invented.

// What every thread variable shares: its place in the registry. The names are invented.
class ThreadVariableRoot : public RootObject {
public:
    ThreadVariableRoot();                   // 0x4c7320
    virtual ~ThreadVariableRoot();          // 0x4c70e0

    virtual void ForgetAll();               // 0x4c7130
    virtual void ForgetCurrentThread();     // 0x4c7140
};

// Knows every thread variable of the program. The names are invented.
class ThreadVariableRegistry {
public:
    ThreadVariableRegistry() {}
    ~ThreadVariableRegistry() { ForgetAll(); }

    static ThreadVariableRegistry *GetInstance();   // 0x4c7080

    void ForgetAll();                               // 0x4c6e30
    void ForgetCurrentThread();                     // 0x4c6e80
    void Remove(ThreadVariableRoot *variable);      // 0x4c6fe0
    void Add(ThreadVariableRoot *variable);         // 0x4c72c0

private:
    std::list<ThreadVariableRoot *, MemAllocator<ThreadVariableRoot *> > m_variables;   // +0x00
    unsigned int unk_c;                                                                 // +0x0c
    CriticalSection m_lock;                                                             // +0x10
};

// A variable with one value for each thread. A thread that has none yet gets the default. The names are invented.
template<class T> class ThreadVariable : public ThreadVariableRoot {
public:
    ThreadVariable(T defaultValue) : m_default(defaultValue)
    {
        m_values[GetCurrentThreadNumber()] = defaultValue;
    }

    virtual ~ThreadVariable() { ForgetAll(); }

    // Drops the values of all threads. The name is invented.
    virtual void ForgetAll()
    {
        ScopedLock lock(m_lock);
        while (m_values.size() != 0) {
            m_values.erase(m_values.begin());
        }
    }

    // Drops the value of the calling thread. The name is invented.
    virtual void ForgetCurrentThread()
    {
        ScopedLock lock(m_lock);
        typename Values::iterator value;
        value = m_values.find(GetCurrentThreadNumber());
        if (value != m_values.end()) {
            m_values.erase(value);
        }
    }

    // Sets the value of the calling thread. The name of the class is invented.
    ThreadVariable<T> &operator=(const T &value)
    {
        ScopedLock lock(m_lock);
        m_values[GetCurrentThreadNumber()] = value;
        return *this;
    }

    // The value of the calling thread. The name of the class is invented.
    operator T &()
    {
        ScopedLock lock(m_lock);
        typename Values::iterator value = m_values.find(GetCurrentThreadNumber());
        if (value == m_values.end()) {
            m_values[GetCurrentThreadNumber()] = m_default;
            return m_values[GetCurrentThreadNumber()];
        }
        return (*value).second;
    }

private:
    typedef std::map<unsigned int, T, std::less<unsigned int>, MemAllocator<std::pair<const unsigned int, T> > >
        Values;

    T m_default;                // +0x04
    CriticalSection m_lock;     // behind the default
    Values m_values;            // behind the lock
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_THREAD_VARIABLE_H
