// context_core.cpp -- what every context of the library has, from Core.cpp
#include "critical_section.h"
#include "instance_table.h"
#include "reference_counted.h"
#include "result.h"
#include "system_component.h"

namespace Quazal {

class SchedulerThreads;

// VIEW: the size and the lock of Scheduler, to be joined with job_scheduler.h
class Scheduler : public RootObject {
public:
    Scheduler(SchedulerThreads *threads);                                               // 0x48e910
    virtual ~Scheduler();

    static CriticalSection s_lock;  // 0x1131a688

private:
    unsigned int unk_04[52];
};

// VIEW: the size of CallContextRegister, to be joined with call_context.h
class CallContextRegister : public RootObject {
public:
    CallContextRegister();                                                              // 0x4c6990
    ~CallContextRegister();                                                             // 0x4c6950

private:
    unsigned int unk_00[4];
};

// VIEW: the size of CallerStack, to be joined with caller_stack.h
class CallerStack : public RootObject {
public:
    CallerStack();                                                                      // 0x4df8e0
    ~CallerStack();                                                                     // 0x4df680

private:
    unsigned int unk_00[9];
};

// SystemComponents.cpp names the class. The names of its members are invented.
class SystemComponents : public SystemComponent {
public:
    SystemComponents();                                                                 // 0x4dfa00
    virtual ~SystemComponents();
    virtual void Trace() const;

    SystemComponent *GetCoreGroup() const { return m_pCoreGroup; }

private:
    unsigned int unk_18[7];
    SystemComponent *m_pCoreGroup;  // +0x34
};

// VIEW: all of Core, to be joined with job_scheduler.h. Core.cpp names the class; its members' names are invented.
class Core : public ReferenceCounted {
public:
    Core();                                                                             // 0x4c17b0
    virtual ~Core();                                                                    // slot 0: 0x4c1960

    static Core *GetInstance() { return (Core *)InstanceTable::GetInstance(InstanceControl::INDEX_CORE); }

    static void BeginDispatch();                                                        // 0x4c1980
    static void EndDispatch();                                                          // 0x4c1a10

private:
    Scheduler *m_pScheduler;        // +0x08
    CallContextRegister *m_pCallContextRegister;    // +0x0c
    SystemComponents *m_pComponents;        // +0x10
    CallerStack *m_pCallerStack;    // +0x14
    InstanceControl m_control;      // +0x18
};

// FAKEMATCH: L"Core.cpp" three times more; the original was built without the merging of equal texts
extern const wchar_t g_szCore2[];
extern const wchar_t g_szCore3[];
extern const wchar_t g_szCore4[];

// Core::Core -- makes the scheduler and what belongs to it. The name follows from the class.
Core::Core() : m_control(InstanceControl::INDEX_CORE)
{
    m_control.SetInstance(this);
    m_pScheduler = new (L"Core.cpp", 0x19) Scheduler(0);
    m_pCallContextRegister = new (g_szCore2, 0x1a) CallContextRegister;
    m_pComponents = new (g_szCore3, 0x1b) SystemComponents;
    m_pCallerStack = new (g_szCore4, 0x1c) CallerStack;
    m_pComponents->GetCoreGroup()->Initialize();
}

// Core::~Core -- stops the components and deletes the parts. The name follows from the class.
Core::~Core()
{
    m_pComponents->GetCoreGroup()->Terminate();
    m_pComponents->WaitForTerminatedState(0xffffffff);
    delete m_pScheduler;
    delete m_pCallContextRegister;
    delete m_pComponents;
    delete m_pCallerStack;
}

// Core::BeginDispatch -- makes the core of the context, or adds a user. The name is invented.
void Core::BeginDispatch()
{
    ScopedLock lock(Scheduler::s_lock);
    if (GetInstance() == 0) {
        new (L"Core.cpp", 0x32) Core;
    } else {
        GetInstance()->AddReference();
    }
}

// Core::EndDispatch -- one user less. The name is invented.
void Core::EndDispatch()
{
    ScopedLock lock(Scheduler::s_lock);
    GetInstance()->ReleaseReference();
}

} // namespace Quazal
