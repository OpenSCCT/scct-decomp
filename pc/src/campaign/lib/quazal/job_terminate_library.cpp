// job_terminate_library.cpp -- takes the library down step by step, from JobTerminateFacade.cpp
#include "call_context.h"
#include "instance_table.h"
#include "job_scheduler.h"
#include "result.h"
#include "step_sequence_job.h"
#include "system_component.h"

namespace Quazal {

// VIEW: to be joined with product_facade.cpp and the files of the functions. The names are invented.
bool ReleaseFacade();                                                                   // 0x490390
void ResetWellKnownHandles();                                                           // 0x4b62a0
void ResetClassList();                                                                  // 0x4b3cb0
void ResetClassIds();                                                                   // 0x4c4930
void ResetFactories();                                                                  // 0x4a38e0
void EndClassUses();                                                                    // 0x4c49f0
void FreeContextVariables();                                                            // 0x4986f0

// The groups of components that stop together. The names are invented.
class LibraryComponents : public SystemComponent {
public:
    SystemComponent *GetCoreGroup() const { return m_pCoreGroup; }
    SystemComponent *GetSessionGroup() const { return m_pSessionGroup; }

private:
    unsigned int unk_18[5];
    SystemComponent *m_pSessionGroup;       // +0x2c
    SystemComponent *m_pCoreGroup;          // +0x30
};

// VIEW: the components of Core, to be joined with job_scheduler.h
class CoreComponents {
public:
    static CoreComponents *GetInstance()
    {
        return (CoreComponents *)InstanceTable::GetInstance(InstanceControl::INDEX_CORE);
    }

    // GetComponents -- the components of the current context. The name is invented.
    static LibraryComponents *GetComponents()
    {
        if (GetInstance() == 0) {
            return 0;
        }
        return GetInstance()->m_pComponents;
    }

private:
    unsigned int unk_00[4];
    LibraryComponents *m_pComponents;       // +0x10
};

// VIEW: what the job changes in the scheduler, to be joined with job_scheduler.h
class SchedulerParts {
public:
    void AskJobs() { m_bAskJobs = true; }                                               // 0x4c4a10

private:
    unsigned char unk_00[0x54];
    bool m_bAskJobs;                // +0x54
};

// VIEW: to be joined with object_directory.h
class DirectoryParts {
public:
    static DirectoryParts *GetInstance()
    {
        InstanceControl *control = InstanceTable::GetControl(InstanceControl::INDEX_OBJECT_DIRECTORY);
        if (control == 0) {
            return 0;
        }
        return (DirectoryParts *)control->GetInstance();
    }
    void Shutdown() { m_bShutDown = true; }                                             // 0x4c4a30

private:
    bool unk_00;
    bool m_bShutDown;               // +0x01
};

// VIEW: to be joined with duplicated_object_core.cpp
class DOCore : public InstanceControl {
public:
    static DOCore *GetInstance() { return (DOCore *)InstanceTable::GetControl(INDEX_SESSION_DISCOVERY); }

    bool IsFaulty() const { return m_bFaulty; }                                         // 0x4c4a20

private:
    unsigned int unk_14[11];
    bool m_bFaulty;                 // +0x40
};

// VIEW: to be joined with obj_dup_protocol.h
class ObjDupProtocol {
public:
    static ObjDupProtocol *GetInstance();                                               // 0x4a9120

    void ClosePorts();                                                                  // 0x4a92a0
};

// VIEW: to be joined with connection_manager_base.h
class ConnectionManager {
public:
    void Terminate();
    bool IsTerminated();
};

// VIEW: to be joined with station_connection_manager.h
class StationConnectionManager : public ConnectionManager {
public:
    static StationConnectionManager *GetInstance();                                     // 0x4dbbb0
};

// Takes the objects out of the store. The names are invented.
class JobClearStore : public Job {
public:
    JobClearStore();                                                                    // 0x4e1ec0
    virtual ~JobClearStore();
    virtual void Prepare();
    virtual void Execute();

private:
    unsigned int unk_64[(0x138 - sizeof(Job)) / 4];
};

// JobTerminateFacade.cpp names the class, and its texts name the steps.
class JobTerminateFacade : public StepSequenceJob {
public:
    JobTerminateFacade(unsigned int unread, unsigned int callId);                       // 0x4c4fd0
    virtual ~JobTerminateFacade();
    virtual void Execute();

    void CompleteTeardown();                                                            // 0x4c4a90
    void DeleteDOCore();                                                                // 0x4c4b40
    void TerminateStationConnectionManager();                                           // 0x4c4b80
    void WaitForJobsTermination();                                                      // 0x4c4bd0
    void CompleteAllJobs();                                                             // 0x4c4c80
    void TerminateDOS();                                                                // 0x4c4cd0
    void StopToListen();                                                                // 0x4c4d10
    void ClearTheStore();                                                               // 0x4c4d40
    void TerminateSystemComponents();                                                   // 0x4c4df0
    void TerminateDOCoreGroup();                                                        // 0x4c4e90
    void TerminateSessionGroup();                                                       // 0x4c4f20
    void InitiateTeardown();                                                            // 0x4c4fb0

private:
    Job *m_pClearStore;             // +0x78
    unsigned int unk_7c;            // +0x7c: the first argument of the constructor
    unsigned int m_callId;          // +0x80
};

// JobTerminateFacade::JobTerminateFacade -- starts with the components of the session. The name follows from the class.
JobTerminateFacade::JobTerminateFacade(unsigned int unread, unsigned int callId) : StepSequenceJob(L"JobTerminateFacade")
{
    SetStep(QUAZAL_STEP(JobTerminateFacade, InitiateTeardown));
    m_pClearStore = 0;
    unk_7c = unread;
    m_callId = callId;
}

// JobTerminateFacade::CompleteTeardown -- frees what all contexts share and ends the call. The name is from its text.
void JobTerminateFacade::CompleteTeardown()
{
    if (ReleaseFacade()) {
        ResetWellKnownHandles();
        ResetClassList();
        ResetClassIds();
        ResetFactories();
    }
    EndClassUses();
    FreeContextVariables();
    CallContext *context = Core::GetInstance()->GetCallContextRegister()->Find(m_callId);
    if (context != 0) {
        context->SetState(CallContext::CallSuccess, Result(RESULT_SUCCESS), true);
    }
    SetState(Complete);
}

// JobTerminateFacade::DeleteDOCore -- deletes the parts of the context. The name is from its text.
void JobTerminateFacade::DeleteDOCore()
{
    delete DOCore::GetInstance();
    SetStep(QUAZAL_STEP(JobTerminateFacade, CompleteTeardown));
}

// JobTerminateFacade::TerminateStationConnectionManager -- waits for the connections. The name is from its text.
void JobTerminateFacade::TerminateStationConnectionManager()
{
    StationConnectionManager::GetInstance()->Terminate();
    if (!StationConnectionManager::GetInstance()->IsTerminated()) {
        SleepFor(50);
        return;
    }
    SetStep(QUAZAL_STEP(JobTerminateFacade, DeleteDOCore));
}

// JobTerminateFacade::WaitForJobsTermination -- waits for the other jobs. The name is from its text.
void JobTerminateFacade::WaitForJobsTermination()
{
    if (DOCore::GetInstance()->IsFaulty()) {
        Scheduler::GetInstance()->ClearQueues();
    }
    if (Scheduler::GetInstance()->GetTotalQueueSize() > 0) {
        SleepFor(50);
        return;
    }
    SetStep(QUAZAL_STEP(JobTerminateFacade, TerminateStationConnectionManager));
}

// JobTerminateFacade::CompleteAllJobs -- lets waiting jobs say that they are ready. The name is from its text.
void JobTerminateFacade::CompleteAllJobs()
{
    ((SchedulerParts *)Scheduler::GetInstance())->AskJobs();
    SetStep(QUAZAL_STEP(JobTerminateFacade, WaitForJobsTermination));
}

// JobTerminateFacade::TerminateDOS -- shuts the directory of the objects. The name is from its text.
void JobTerminateFacade::TerminateDOS()
{
    DirectoryParts::GetInstance()->Shutdown();
    SetStep(QUAZAL_STEP(JobTerminateFacade, CompleteAllJobs));
}

// JobTerminateFacade::StopToListen -- closes the ports. The name is from its text.
void JobTerminateFacade::StopToListen()
{
    ObjDupProtocol::GetInstance()->ClosePorts();
    SetStep(QUAZAL_STEP(JobTerminateFacade, TerminateDOS));
}

// JobTerminateFacade::ClearTheStore -- takes the objects out of the store. The name is from its text.
void JobTerminateFacade::ClearTheStore()
{
    if (m_pClearStore == 0) {
        m_pClearStore = new (L"JobTerminateFacade.cpp", 0x36) JobClearStore;
        m_pClearStore->AddReference();
        Scheduler::GetInstance()->Queue(m_pClearStore, false);
    }
    if (m_pClearStore->GetState() != Complete) {
        SleepFor(10);
        return;
    }
    m_pClearStore->ReleaseReference();
    m_pClearStore = 0;
    SetStep(QUAZAL_STEP(JobTerminateFacade, StopToListen));
}

// JobTerminateFacade::TerminateSystemComponents -- stops all components. The name is from its text.
void JobTerminateFacade::TerminateSystemComponents()
{
    AfterTermination(CoreComponents::GetComponents(), QUAZAL_STEP(JobTerminateFacade, ClearTheStore));
}

// JobTerminateFacade::TerminateDOCoreGroup -- stops the components of the objects. The name is from its text.
void JobTerminateFacade::TerminateDOCoreGroup()
{
    AfterTermination(CoreComponents::GetComponents()->GetCoreGroup(),
        QUAZAL_STEP(JobTerminateFacade, TerminateSystemComponents));
}

// JobTerminateFacade::TerminateSessionGroup -- stops the components of the session. The name is from its text.
void JobTerminateFacade::TerminateSessionGroup()
{
    AfterTermination(CoreComponents::GetComponents()->GetSessionGroup(),
        QUAZAL_STEP(JobTerminateFacade, TerminateDOCoreGroup));
}

// JobTerminateFacade::InitiateTeardown -- the first step. The name is from its text.
void JobTerminateFacade::InitiateTeardown()
{
    SetStep(QUAZAL_STEP(JobTerminateFacade, TerminateSessionGroup));
}

} // namespace Quazal
