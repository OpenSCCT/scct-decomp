// worker_thread_pool.h -- a group of threads that do the same work, from WorkerThreads.cpp
#ifndef CAMPAIGN_QUAZAL_WORKER_THREAD_POOL_H
#define CAMPAIGN_QUAZAL_WORKER_THREAD_POOL_H

#include <vector>

#include "object_thread.h"

namespace Quazal {

// WorkerThreads.cpp names the class; its members' names are invented.
class WorkerThreads : public RootObject {
public:
    enum State {
        STATE_RUNNING = 0,
        STATE_STOPPING = 1,
        STATE_STOPPED = 2
    };

    WorkerThreads();                            // 0x4bf2c0
    virtual ~WorkerThreads();                   // 0x4bedf0
    virtual void OnThreadStart() {}             // 0x48b6b0
    virtual void Work() = 0;                    // slot 2
    virtual void OnThreadEnd() {}               // 0x48b6c0

    void ThreadMain(void *argument);            // 0x4be5c0
    unsigned int GetThreadCount() const;        // 0x4be900
    bool HasThread(unsigned int id) const;      // 0x4beb10
    bool IsCurrentThread() const;               // 0x4beb50
    bool Stop();                                // 0x4bed00
    bool Start(unsigned int count);             // 0x4bf2f0

private:
    typedef ObjectThread<WorkerThreads, void *> Thread;

    CriticalSection m_lock;                             // +0x04
    State m_state;                                      // +0x08
    std::vector<Thread *, MemAllocator<Thread *> > m_threads;   // +0x0c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_WORKER_THREAD_POOL_H
