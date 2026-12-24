// worker_thread_pool.cpp -- a group of threads that do the same work, from WorkerThreads.cpp
#include "worker_thread_pool.h"

namespace Quazal {

// WorkerThreads::ThreadMain -- what each thread does until the group stops. The name is invented.
void WorkerThreads::ThreadMain(void *)
{
    OnThreadStart();
    while (m_state == STATE_RUNNING) {
        Work();
    }
    OnThreadEnd();
}

// WorkerThreads::GetThreadCount -- the size of the group. The name is invented.
unsigned int WorkerThreads::GetThreadCount() const
{
    return m_threads.size();
}

// WorkerThreads::HasThread -- whether a thread belongs to the group. The name is invented.
bool WorkerThreads::HasThread(unsigned int id) const
{
    for (unsigned int i = 0; i < m_threads.size(); i++) {
        if (m_threads[i]->GetId() == id) {
            return true;
        }
    }
    return false;
}

// WorkerThreads::IsCurrentThread -- whether the calling thread belongs to the group. The name is invented.
bool WorkerThreads::IsCurrentThread() const
{
    return HasThread(GetCurrentThreadNumber());
}

// WorkerThreads::Stop -- ends the threads and waits for them. The name is invented.
bool WorkerThreads::Stop()
{
    {
        ScopedLock lock(m_lock);
        if (m_state != STATE_RUNNING) {
            return false;
        }
        m_state = STATE_STOPPING;
    }
    for (unsigned int i = 0; i < m_threads.size(); i++) {
        m_threads[i]->WaitForEnd(ObjectThreadRoot::FOREVER);
        delete m_threads[i];
    }
    m_threads.clear();
    {
        ScopedLock lock(m_lock);
        m_state = STATE_STOPPED;
    }
    return true;
}

// WorkerThreads::~WorkerThreads -- stops the group. WorkerThreads.cpp names the class.
WorkerThreads::~WorkerThreads()
{
    Stop();
}

// WorkerThreads::WorkerThreads -- makes a group without threads. WorkerThreads.cpp names the class.
WorkerThreads::WorkerThreads()
{
    m_state = STATE_STOPPED;
}

// WorkerThreads::Start -- makes the threads and starts them. The name is invented.
bool WorkerThreads::Start(unsigned int count)
{
    ScopedLock lock(m_lock);
    if (m_state != STATE_STOPPED) {
        return false;
    }
    m_state = STATE_RUNNING;
    for (unsigned int i = 0; i < count; i++) {
        String name;
        String::Format(&name, L"WorkerThread ID %d", i + 1);
        Thread *thread = new (L"WorkerThreads.cpp", 0x29) Thread(name);
        thread->Launch(this, &WorkerThreads::ThreadMain, 0, true);
        m_threads.push_back(thread);
    }
    return true;
}

} // namespace Quazal
