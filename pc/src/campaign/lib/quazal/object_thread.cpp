// object_thread.cpp -- the threads of the Quazal Net-Z library, from ObjectThreadRoot.cpp
#include "last_error.h"
#include "object_thread.h"
#include "platform.h"

namespace Quazal {

template class ThreadVariable<ObjectThreadRoot *>;

// ObjectThreadRoot::GetDefaultPriority -- the priority of new threads. The name is invented.
int ObjectThreadRoot::GetDefaultPriority()
{
    return s_defaultPriority;
}

// ObjectThreadRoot::SetDefaultPriority -- sets the priority of new threads. The name is invented.
void ObjectThreadRoot::SetDefaultPriority(int priority)
{
    s_defaultPriority = priority;
}

// GetCurrentThreadNumber -- the number that Windows gives the calling thread. The name is invented.
unsigned int GetCurrentThreadNumber()
{
    return GetCurrentThreadId();
}

// ObjectThreadRoot::NoteStart -- keeps the id and counts the thread. The name is invented.
void ObjectThreadRoot::NoteStart(unsigned int id)
{
    m_id = id;
    s_threadCount++;
}

// ObjectThreadRoot::NoteEnd -- drops the thread variables of the calling thread. The name is invented.
void ObjectThreadRoot::NoteEnd()
{
    s_threadCount--;
    ThreadVariableRegistry::GetInstance()->ForgetCurrentThread();
}

// ObjectThreadRoot::WaitForEnd -- waits until the thread has ended. The name is invented.
bool ObjectThreadRoot::WaitForEnd(unsigned int milliseconds)
{
    if (m_pHandle->m_handle != INVALID_HANDLE_VALUE) {
        if (milliseconds == FOREVER) {
            milliseconds = 0xffffffff;
        }
        if (WaitForSingleObject(m_pHandle->m_handle, milliseconds) == 0) {
            m_pHandle->m_handle = INVALID_HANDLE_VALUE;
        } else {
            SignalError(0, 0, 0xe000000c, 0);
            return false;
        }
    }
    return true;
}

// ObjectThreadRoot::SetPriority -- changes the priority. The name is invented.
void ObjectThreadRoot::SetPriority(int priority)
{
    m_priority = priority;
    SetThreadPriority(m_pHandle->m_handle, priority);
}

// ObjectThreadRoot::SetStarted -- lets Launch return. The name is invented.
void ObjectThreadRoot::SetStarted()
{
    m_bStarted = true;
}

// ObjectThreadRoot::SetName -- changes the name. The name is invented.
void ObjectThreadRoot::SetName(const String &name)
{
    m_name = name;
}

// ObjectThreadRoot::GetCurrentId -- the number of the calling thread. The name is invented.
unsigned int ObjectThreadRoot::GetCurrentId()
{
    return GetCurrentThreadId();
}

// ObjectThreadRoot::GetThreadHandle -- the thread of Windows. The name is invented.
ThreadHandle *ObjectThreadRoot::GetThreadHandle() const
{
    return m_pHandle;
}

// ObjectThreadRoot::ObjectThreadRoot -- makes a thread that does not run yet. ObjectThreadRoot.cpp names the class.
ObjectThreadRoot::ObjectThreadRoot(const String &name) : m_name(name)
{
    m_pHandle = new (L"ObjectThreadRoot.cpp", 0x64) ThreadHandle;
    m_id = 0;
    m_bLaunched = false;
    m_bEnded = false;
    m_priority = s_defaultPriority;
}

// ObjectThreadRoot::~ObjectThreadRoot -- gives the handle back. ObjectThreadRoot.cpp names the class.
ObjectThreadRoot::~ObjectThreadRoot()
{
    delete m_pHandle;
}

// ObjectThreadRoot::Execute -- the life of the thread. The name is invented.
void ObjectThreadRoot::Execute()
{
    PrepareThread();
    SetPriority(s_defaultPriority);
    m_bEnded = false;
    m_id = GetCurrentThreadId();
    s_threadCount++;
    Run();
    s_threadCount--;
    ThreadVariableRegistry::GetInstance()->ForgetCurrentThread();
    _endthreadex(0);
}

// ObjectThreadRoot::GetCurrent -- the calling thread, or 0 when the library did not make it. The name is invented.
ObjectThreadRoot *ObjectThreadRoot::GetCurrent()
{
    return s_current;
}

// ObjectThreadRoot::ThreadMain -- where Windows starts the thread. The name is invented.
unsigned int __stdcall ObjectThreadRoot::ThreadMain(void *thread)
{
    s_current = (ObjectThreadRoot *)thread;
    ((ObjectThreadRoot *)thread)->Execute();
    return 0;
}

// ObjectThreadRoot::Launch -- starts the thread and waits until it runs. The name is invented.
bool ObjectThreadRoot::Launch()
{
    if (m_pHandle->m_handle != INVALID_HANDLE_VALUE) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    m_bStarted = false;
    m_bLaunched = true;
    m_pHandle->m_handle = (HANDLE)_beginthreadex(0, 0, ThreadMain, this, 0, &m_id);
    if (m_pHandle->m_handle == 0) {
        SignalError(0, 0, 0xe0000002, GetLastError());
        return false;
    }
    while (!m_bStarted) {
        SleepFor(10);
    }
    return true;
}

// ObjectThreadRoot::GetCurrentName -- the name of the calling thread. The name is invented.
const wchar_t *ObjectThreadRoot::GetCurrentName()
{
    if (s_current != 0) {
        return ((ObjectThreadRoot *)s_current)->m_name.m_szContent;
    }
    return 0;
}

} // namespace Quazal
