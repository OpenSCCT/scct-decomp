// session_clock_definition.h -- the part of SessionClock that its definition gives
#ifndef CAMPAIGN_SESSION_CLOCK_DEFINITION_H
#define CAMPAIGN_SESSION_CLOCK_DEFINITION_H

#include "remote_call.h"
#include "root_do.h"

namespace Quazal {

// The part of SessionClock that is made from its definition. The name is invented.
class SessionClockData : public RootDO {
public:
    SessionClockData();
    virtual ~SessionClockData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return true; }
    virtual bool unk_slot_14() { return true; }

    static DuplicatedObject *Create(unsigned int flags);
    static DuplicatedObject *Create(DOHandle handle);
    static DuplicatedObject *Create(DORequest *request);
    static DOHandle GetNewHandle();
    static void unk_nothing();

    void WriteDataSets(Message *message, void *context);
    void ReadDataSets(Message *message);
    bool Update(DataSet *dataSet, const unsigned __int64 &time);
    bool Read(Message *message, unsigned char id);
    bool Forget(DataSet *dataSet, void *context);

    bool CallAdjustTime(RMCContext *context, const __int64 &adjustment);
    void DispatchAdjustTime(CallMethodOperation *operation);
    static void ReadAdjustTime(RMCContext *context);
    void AdjustTime(__int64 adjustment);

    bool CallSyncRequest(RMCContext *context, const unsigned __int64 &sendTime);
    void DispatchSyncRequest(CallMethodOperation *operation);
    static void ReadSyncRequest(RMCContext *context);
    void SyncRequest(Time sendTime);

    bool CallSyncResponse(RMCContext *context, const unsigned __int64 &sendTime,
        const unsigned __int64 &receiveTime, const int &offset);
    void DispatchSyncResponse(CallMethodOperation *operation);
    static void ReadSyncResponse(RMCContext *context);
    void SyncResponse(Time sendTime, Time receiveTime, int offset);

};

// The strings of the library name the class.
class SessionClock : public SessionClockData {
public:
    SessionClock();
    virtual ~SessionClock();

private:
    unsigned int unk_44[14];
};

// The name is invented.
class SessionClockClass : public DOClassOf<SessionClockData, RootDOClass> {
public:
    SessionClockClass(unsigned int id);
    virtual void AddDataSets(int remove);
    virtual DuplicatedObject *Create();
    virtual void Delete(DuplicatedObject *object);
    virtual bool unk_slot_5(DuplicatedObject *object);
    virtual bool unk_slot_6(DuplicatedObject *object, int value);
    virtual void Trace(DuplicatedObject *object, unsigned int flags);
    virtual bool IsA(unsigned int classId);
    virtual const wchar_t *GetName();
    virtual bool DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member,
        String *text);
    virtual bool DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message);
    virtual bool DispatchCall(CallMethodOperation *operation);
    virtual bool DispatchResult(RMCContext *context);
    virtual void unk_slot_22(int a, int b, int c);

    static void Register(unsigned int id);

    static unsigned int s_id;

private:
    unsigned short m_adjustTime;                    // number of the method
    unsigned short m_syncRequest;                   // number of the method
    unsigned short m_syncResponse;                  // number of the method
};

} // namespace Quazal

#endif // CAMPAIGN_SESSION_CLOCK_DEFINITION_H
