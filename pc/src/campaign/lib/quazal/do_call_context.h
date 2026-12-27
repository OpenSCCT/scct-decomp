// do_call_context.h -- calls that concern a duplicated object, from DOCallContext.cpp and DOCoreTypes.cpp
#ifndef CAMPAIGN_QUAZAL_DO_CALL_CONTEXT_H
#define CAMPAIGN_QUAZAL_DO_CALL_CONTEXT_H

#include "call_context.h"
#include "duplicated_object.h"
#include "message.h"

namespace Quazal {

// DOCallContext.cpp names the class; a text names GetRefCount. The other names are invented.
class DOCallContext : public CallContext {
public:
    enum DOFlag {
        FLAG_FINISH_FIRST = 1,          // cannot be given up
        FLAG_ONE_WAY = 4,               // no answer is expected
        FLAG_UNRELIABLE = 8,
        FLAG_10 = 0x10,
        FLAG_SYNCHRONOUS = 0x20,
        FLAG_40 = 0x40,
        FLAG_80 = 0x80,
        FLAG_REPEAT = 0x100,            // sent again when the object has moved
        FLAG_TO_DUPLICAS = 0x200,
        FLAG_TO_MASTER = 0x400,
        FLAG_TO_STATION = 0x800,
        FLAG_TO_ALL_STATIONS = 0x1000,
        FLAG_TO_SELF = 0x2000,
        FLAG_4000 = 0x4000
    };
    // What ends a call: a message with the answer, or only a code.
    union Response {
        Message *message;
        ResultCode code;
    };

    enum Kind { KIND_METHOD = 0, KIND_FETCH = 1, KIND_MIGRATION = 2 };

    DOCallContext(DOHandle station, bool synchronous);                                  // 0x4b8840
    virtual ~DOCallContext();                                                           // slot 0: 0x4b8da0
    virtual bool unk_slot_3();                                                          // slot 3: 0x4b8540
    virtual void OnComplete();                                                          // slot 5: 0x4b8750
    virtual void ProcessResponse(Response response, State *state, ResultCode *code);    // slot 6: 0x4b8640
    virtual void OnResult(DOHandle, ResultCode) {}                                      // slot 7: 0x49c740
    virtual void unk_slot_8(int) {}                                                     // slot 8: 0x4b8830
    virtual int GetKind() = 0;                                                          // slot 9
    virtual void OnStationLost();                                                       // slot 10: 0x4b8ef0
    virtual bool Send(Message *message) = 0;                                            // slot 11

    static const wchar_t *GetResultName(ResultCode code);                               // 0x4b83b0
    void SetId(unsigned short id);                                                      // 0x4b8480
    void SetTargetStation(DOHandle station);                                            // 0x4b8490
    unsigned int CountTargets();                                                        // 0x4b84d0
    void ProcessResponse(Response response);                                            // 0x4b85d0
    void SetSuccess();                                                                  // 0x4b8660
    void SetFailure(ResultCode code);                                                   // 0x4b86b0
    void SetCancelled();                                                                // 0x4b8700
    void SetTimeLimit(unsigned int milliseconds);                                       // 0x4b8780
    bool IsLate();                                                                      // 0x4b87c0
    ResultCode GetResultCode();                                                         // 0x4b8810
    void Complete(DOHandle station, ResultCode code);                                   // 0x4b8900
    bool Wait(unsigned int milliseconds);                                               // 0x4b89a0
    bool End(State state, ResultCode code);                                             // 0x4b8b00
    bool End(State state);                                                              // 0x4b8c00
    void Finish();                                                                      // 0x4b8c30

    // GetId, GetStation, GetTarget -- the number of the call, whom it goes to and what it concerns. The names are
    // invented.
    unsigned short GetId() const { return m_id; }                                       // 0x4a5440
    DOHandle GetStation() const { return m_station.GetHandle(); }                       // 0x4a5a80
    DOHandle GetTarget() const { return m_target.GetHandle(); }                         // 0x4a5a90
    DOHandle GetCaller() const { return m_caller; }                                     // 0x4a74f0

protected:
    void SetResult(State state, ResultCode code) { SetState(state, Result(code), true); }

    unsigned short m_id;            // +0x5c: in the messages
    DOHandle m_caller;              // +0x60
    DORef m_station;                // +0x64: whom the call goes to
    DORef m_target;                 // +0x70: what the call concerns
    EventHandler m_events;          // +0x7c
    Event *m_pCompleted;            // +0x90
    Time m_timeLimit;               // +0x94
};

// A call that goes out as one message. The names are invented.
class MessageCallContext : public DOCallContext {
public:
    MessageCallContext(DOHandle station, bool synchronous);                             // 0x4a2920
    virtual ~MessageCallContext();                                                      // slot 0: 0x4a2970
    virtual bool Send(Message *message);                                                // slot 11: 0x4a2c20

    Message *GetMessage();                                                              // 0x4a2950
    bool IsRepeated();                                                                  // 0x4a2960
    bool SendTo(Message *message, DOHandle station, unsigned int flags);                // 0x4a2a00
    bool Send();                                                                        // 0x4a2a80
    bool Call();                                                                        // 0x4a2bd0

protected:
    void DeleteMessage()
    {
        delete m_pMessage;
        m_pMessage = 0;
    }

    Message *m_pMessage;            // +0x9c
};

// Makes another station the master of an object. The names are invented.
class MigrationContext : public MessageCallContext {
public:
    MigrationContext(bool synchronous);                                                 // 0x4b7fb0
    virtual ~MigrationContext();                                                        // slot 0: 0x4b8000
    virtual void OnResult(DOHandle station, ResultCode code);                           // slot 7: 0x4b8020
    virtual void unk_slot_8(int value);                                                 // slot 8: 0x4b7f70
    virtual int GetKind() { return KIND_MIGRATION; }                                    // slot 9: 0x4b7ff0
    virtual bool Send(Message *message);                                                // slot 11: 0x4b8230

    // GetGeneration, GetObject -- what the call concerns. The names are invented.
    unsigned char GetGeneration() const { return m_generation.GetValue(); }
    DuplicatedObject *GetObject() const { return m_target.Get(); }

    bool Begin(DOHandle object, DOHandle station);                                      // 0x4b80a0
    bool Migrate(DOHandle object, DOHandle station);                                    // 0x4b8370

private:
    Generation m_generation;        // +0xa0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DO_CALL_CONTEXT_H
