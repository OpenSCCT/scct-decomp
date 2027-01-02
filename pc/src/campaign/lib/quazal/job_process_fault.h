// job_process_fault.h -- finds new masters for the objects of a station that has gone without a word
#ifndef CAMPAIGN_QUAZAL_JOB_PROCESS_FAULT_H
#define CAMPAIGN_QUAZAL_JOB_PROCESS_FAULT_H

#include "job_base.h"
#include "list.h"
#include "promotion_referee_definition.h"
#include "remote_call.h"
#include "station_definition.h"
#include "system_component.h"

namespace Quazal {

#pragma pack(push, 4)

typedef DORefOf<PromotionReferee, PromotionRefereeClass> PromotionRefereeRef;

// VIEW: the functions of PromotionReferee that fault handling calls, to be joined with promotion_referee_definition.h
class PromotionRefereeCalls : public PromotionReferee {
public:
    // BeginElection -- asks for a new master. True when this station decides. The name is invented.
    bool BeginElection(RMCContext *context, DOHandle *master, unsigned char *generation, DOHandle object,
        DOHandle formerMaster, Generation formerGeneration);                            // 0x4a5230

    static DOHandle s_handle;
};

// GetSessionPhase -- how far this station is with the session. The name is invented.
int GetSessionPhase();                                                                  // 0x4b4aa0

// The election of a new master for one object. The texts of GetStateName name the states. The other names are invented.
class MasterElection : public RootObject {
public:
    enum State {
        Ready = 0,
        ElectionInProgress = 1,
        ElectionComplete = 2,
        ConfirmingElection = 3,
        FaultProcessingComplete = 4,
        DecliningPromotion = 5
    };

    MasterElection();                                                                   // 0x4da510
    virtual ~MasterElection();                                                          // slot 0: 0x4da550

    void Trace(unsigned int kinds);                                                     // 0x4da570
    // ProcessConfirmation -- looks at the answer to the last call.
    void ProcessConfirmation()                                                          // 0x4da590
    {
        switch (m_call.GetState()) {
        case CallContext::CallFailure:
        case CallContext::CallCancelled:
            m_state = Ready;
            break;
        case CallContext::CallSuccess:
            m_state = FaultProcessingComplete;
            break;
        }
    }
    void SetComplete() { m_state = FaultProcessingComplete; }                           // 0x4da5b0
    bool IsComplete() const;                                                            // 0x4da5c0
    const wchar_t *GetStateName() const;                                                // 0x4da5d0
    void Begin(DuplicatedObject *object, PromotionReferee *referee);                    // 0x4da650
    void ProcessElection();                                                             // 0x4da710
    void ApplyElection();                                                               // 0x4da7c0
    bool Update();                                                                      // 0x4da940

private:
    DOHandle GetObjectHandle() const { return m_object.GetHandle(); }
    bool IsNew() const
    {
        bool isNew = m_formerMaster == DOHandle(0);
        return isNew;
    }

    State m_state;                  // +0x04
    DORef m_object;                 // +0x08
    DOHandle m_formerMaster;        // +0x14
    DOHandle m_master;              // +0x18
    unsigned char m_generation;     // +0x1c: the value of a Generation
    RMCContext m_call;              // +0x20
    DOHandle m_referee;             // +0xe0
};

// JobProcessFault.cpp names the class. The members' names are invented.
class JobProcessFault : public Job {
public:
    JobProcessFault(DOHandle station);                                                  // 0x4b2020
    virtual ~JobProcessFault();                                                         // slot 0: 0x4b1e60
    virtual void Prepare();                                                             // slot 3: 0x4b2550
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4b1db0
    virtual void Execute();                                                             // slot 6: 0x4b18a0

    static void ProcessFault(DOHandle station);                                         // 0x4b20d0

private:
    bool IsPointless();                                                                 // 0x4b1ec0
    bool UpdateElections();                                                             // 0x4b1f60
    void AddElection(DuplicatedObject *object, PromotionReferee *referee);              // 0x4b2270
    bool FindObjects();                                                                 // 0x4b2300

    DORefOf<Station, StationClass> m_station;   // +0x64
    List<MasterElection *> m_elections;         // +0x70
    ComponentUse m_componentUse;                // +0x80
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_PROCESS_FAULT_H
