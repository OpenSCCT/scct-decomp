// remote_call.h -- calls of methods of duplicated objects on other stations
#ifndef CAMPAIGN_QUAZAL_REMOTE_CALL_H
#define CAMPAIGN_QUAZAL_REMOTE_CALL_H

#include "do_call_context.h"
#include "object_operation.h"
#include "quazal_string.h"

namespace Quazal {

// MethodIDGenerator.cpp and a log line name the class.
class MethodIDGenerator {
public:
    static unsigned short GetID(String name);                                           // 0x4a3740
    static unsigned short AddMethod(String name);                                       // 0x4a4220: invented name
};

// The call of a method that has arrived. Its own text gives the name; the members' names are invented.
class CallMethodOperation : public DOOperation {
public:
    enum {
        CALL_AS_MASTER = 0x40,
        CALL_UNLESS_MIGRATING = 0x80
    };

    CallMethodOperation(unsigned short callId, DOHandle station, unsigned int flags, DOHandle target,
        unsigned short method, Message *parameters);                                    // 0x4a2190
    virtual ~CallMethodOperation() {}                                                   // slot 0: 0x4a2290
    virtual int GetKind() { return 3; }                                                 // slot 1: 0x4a2250
    virtual const wchar_t *GetName() { return L"CallMethod"; }                          // slot 2: 0x4a2260
    virtual void Trace() {}                                                             // slot 3: 0x4a2240
    virtual void TraceDetails(int event, unsigned int kinds) {}                                        // slot 4: 0x4a23d0
    virtual bool Concerns(unsigned char) { return false; }                              // slot 7: 0x4a2280
    virtual bool ChangesObject() { return false; }                                      // slot 8: 0x4a2270

    // Cast -- the operation if it is of this kind. The name is invented.
    static CallMethodOperation *Cast(Operation *operation)                              // 0x483890
    {
        if (operation != 0 && operation->GetKind() == KIND_CALL_METHOD) {
            return (CallMethodOperation *)operation;
        }
        return 0;
    }

    void ClearConditions();                                                             // 0x4a22a0
    void unk_4a22b0(int);                                                               // 0x4a22b0
    void Dispatch();                                                                    // 0x4a22c0
    void unk_4a2440(const DOHandle &handle);                                            // 0x4a2440
    const DOHandle &unk_4a2450() const;                                                 // 0x4a2450
    static bool HasConditions(unsigned int flags);                                      // 0x4a2340

    // GetTarget -- the object whose method is called. The name is invented.
    DuplicatedObject *GetTarget();                                                      // 0x4a2350
    Message *GetParameters();                                                           // 0x4a2360: invented name
    void MakeReplyMessage();                                                            // 0x4a2370
    void AppendResult();                                                                // 0x4a2390
    void DeleteReply();                                                                 // 0x4a23a0
    void Postpone(unsigned int duration);                                               // 0x4a23e0
    bool IsPostponed();                                                                 // 0x4a2420
    Message *MakeReply();                                                               // 0x4a24a0: invented name
    void SendReply();                                                                   // 0x4a2500
    void Execute();                                                                     // 0x4a2570

    // GetMethod, GetCallId, GetPostponement -- the number of the method, the number that the caller has given the
    // call and how long it waits. The names are invented.
    unsigned short GetMethod() const { return m_method; }
    unsigned short GetCallId() const { return m_callId; }
    unsigned int GetPostponement() const { return m_postponement; }

private:
    unsigned int m_dispatchCount;   // +0x20
    bool m_bPostponed;              // +0x24
    DOHandle unk_28;                // +0x28
    unsigned int m_postponement;    // +0x2c
    unsigned short m_callId;        // +0x30
    unsigned short m_method;        // +0x32
    Message *m_pParameters;         // +0x34
    Message *m_pReply;              // +0x38
    unsigned int m_flags;           // +0x3c
    Result m_result;                // +0x40
};

// RMCContext.cpp names the class. The members' names are invented.
class RMCContext : public MessageCallContext {
public:
    RMCContext(DOHandle station, bool synchronous);                                     // 0x49cc40
    virtual ~RMCContext();                                                              // slot 0: 0x49c6d0
    virtual void ProcessResponse(Response response, State *state, ResultCode *code);    // slot 6: 0x49c160
    virtual void unk_slot_8(int value);                                                 // slot 8: 0x49bee0
    virtual int GetKind() { return KIND_METHOD; }                                       // slot 9: 0x49c750

    DOHandle GetTarget() const;                                                         // 0x49c150
    void AddResult(void *result);                                                       // 0x49cca0
    void ClearResults();                                                                // 0x49ccc0
    bool Begin(DOHandle target, unsigned short method);                                 // 0x49ccd0
    void *GetResult(unsigned int index);                                                // 0x49c5a0
    Message *GetReply();                                                                // 0x49bed0

    // GetMethod -- the number of the method. The name is invented.
    unsigned short GetMethod() const { return m_method; }

private:
    unsigned short m_method;        // +0xa0
    Vector<void *> m_results;       // +0xa4: where the results go
    void *m_pUnusedResult;          // +0xb8
    Message *m_pReply;              // +0xbc
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_REMOTE_CALL_H
