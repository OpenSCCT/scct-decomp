// sync_event_definition.h -- the part of SyncEvent that its definition gives
#ifndef CAMPAIGN_SYNC_EVENT_DEFINITION_H
#define CAMPAIGN_SYNC_EVENT_DEFINITION_H

#include "../lib/quazal/sync_object_definition.h"

namespace Quazal {

class EventRecordQueue;

Message &operator>>(Message &message, EventRecordQueue &queue);

// The records of the events of the last steps. The names are invented.
class EventRecordQueue {
private:
    unsigned int unk_0[0x120];
};

// The events that the stations have to replay. The names are invented.
class EventQueue : public DataSet {
public:
    EventQueue();
    ~EventQueue();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_queue;
    }

    unsigned int unk_0;              // +0x000
    EventRecordQueue m_queue;        // +0x004
};

// The part of SyncEvent that is made from its definition. The name is invented.
class SyncEventData : public SyncObject {
public:
    SyncEventData();
    virtual ~SyncEventData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return false; }
    virtual void WriteSteps(Message *message, unsigned int first, unsigned int last);
    virtual void ReadSteps(Message *message, unsigned int first, unsigned int last);
    virtual bool unk_slot_18(unsigned int step);
    virtual void unk_slot_20();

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

    EventQueue m_EventQueue;          // +0x48
};

// The strings of the library name the class.
class SyncEvent : public SyncEventData {
public:
    SyncEvent();
    virtual ~SyncEvent();

private:
    unsigned int unk_4cc[6];
};

// The name is invented.
class SyncEventClass : public DOClassOf<SyncEventData, SyncObjectClass> {
public:
    SyncEventClass(unsigned int id) : DOClassOf<SyncEventData, SyncObjectClass>(id) {}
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
};

} // namespace Quazal

#endif // CAMPAIGN_SYNC_EVENT_DEFINITION_H
