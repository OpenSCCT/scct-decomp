// call_context.h -- a call that has not come back yet, from CallContext.cpp
#ifndef CAMPAIGN_QUAZAL_CALL_CONTEXT_H
#define CAMPAIGN_QUAZAL_CALL_CONTEXT_H

#include "job_scheduler.h"
#include "result.h"
#include "timeout.h"
#include "vector.h"

namespace Quazal {

// Something to do at the end of a call. The names are invented.
class CallAction : public RootObject {
public:
    virtual ~CallAction() {}
    virtual void Execute() = 0;
};

// The register of the calls that are under way. The names are invented.
class CallContext;

class CallContextRegister : public RootObject {
public:
    unsigned int Register(CallContext *context);                                        // 0x4c6880
    void Unregister(unsigned int id);                                                   // 0x4c6450
    CallContext *Find(unsigned int id);                                                 // 0x4c5cc0
    void CancelCallsTo(unsigned int station);                                           // 0x4c6670
};

// CallContext.cpp names the class; texts name GetState, Wait and the states. The other names are invented.
class CallContext : public ReferenceCounted {
public:
    enum State {
        Available = 0,
        CallInProgress = 1,
        CallSuccess = 2,
        CallFailure = 3,
        CallCancelled = 4
    };
    enum { FOREVER = 0xffffffff };
    enum Flag {
        FLAG_RELEASE_WHEN_COMPLETE = 2,
        FLAG_4 = 4,
        FLAG_8 = 8
    };

    // What a receiver gets back.
    struct ReceiverData {
        ReceiverData() : m_pAction(0) {}
        ~ReceiverData() {}

        CallAction *m_pAction;
    };
    typedef void (*Receiver)(CallContext *context, const ReceiverData &data);

    CallContext();                                                                      // 0x495e80
    virtual ~CallContext();                                                             // 0x4956a0
    virtual bool unk_slot_3();                                                          // slot 3: 0x4944e0
    virtual void OnStateChange(State, State) {}                                         // slot 4: 0x1a3d20
    virtual void OnComplete() {}                                                        // slot 5: 0x1a3d30

    static bool IsComplete(State state)                                                 // 0x493e60
    {
        return state == CallSuccess || state == CallFailure || state == CallCancelled;
    }
    bool IsComplete() const { return IsComplete(m_state); }                             // 0x493e80
    State GetState() const { return m_state; }                                          // 0x493ea0

    static bool MayChange(State from, State to);                                        // 0x493f00
    Result GetResult() const { return m_result; }
    bool IsRegistered() const;                                                          // 0x493f50
    static const wchar_t *GetStateName(State state);                                    // 0x493f60
    void SetCancelAction(CallAction *action);                                           // 0x493fb0
    void SetFlag(unsigned int flag);                                                    // 0x493fc0
    void ClearFlag(unsigned int flag);                                                  // 0x493fd0
    bool HasFlag(unsigned int flag) const;                                              // 0x493ff0
    unsigned int GetFlags() const { return m_flags; }                                   // 0x4a74e0
    void Trace(unsigned int kinds) const;                                               // 0x494010
    void SetTargetStation(unsigned int station) { m_targetStation = station; }          // 0x4dc5e0
    unsigned int GetRegisterId() const { return m_registerId; }
    ReceiverData &GetValue(unsigned int index);                                       // 0x494c40
    static CallContextRegister *GetRegister();                                                 // 0x494d40
    void Register();                                                                    // 0x494d70
    void Unregister();                                                                  // 0x494db0
    bool Wait(unsigned int milliseconds);                                               // 0x494df0
    void SetState(State state, Result result, bool hasResult);                          // 0x4950c0
    void SetState(State state)                                                          // 0x47fcf0
    {
        SetState(state, Result(RESULT_FAILURE), false);
    }
    bool Reset();                                                                       // 0x4952c0
    bool Begin();                                                                       // 0x495310
    bool Complete(State state);                                                         // 0x4953e0
    void AddReceiver(Receiver receiver, const ReceiverData &data, bool last);           // 0x495d40
    void AddAction(CallAction *action, bool onlyOnSuccess, bool last);                  // 0x495e10
    void InsertValue(unsigned int index, const ReceiverData &value);                     // 0x495f00

private:
    static void ExecuteOnSuccess(CallContext *context, const ReceiverData &data);       // 0x493eb0
    static void ExecuteAlways(CallContext *context, const ReceiverData &data);          // 0x493ee0

    unsigned int m_flags;               // +0x08
    State m_state;                      // +0x0c
    List<Receiver> m_receivers;         // +0x10
    List<ReceiverData> m_receiverData;  // +0x20
    Vector<ReceiverData> m_values;      // +0x30

protected:
    Result m_result;                    // +0x44

private:
    unsigned int m_registerId;          // +0x50: in the register of the calls
    unsigned int m_targetStation;       // +0x54: who has to answer
    CallAction *m_pCancelAction;        // +0x58
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CALL_CONTEXT_H
