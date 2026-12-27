// sync_object_definition.h -- the part of SyncObject that its definition gives
#ifndef CAMPAIGN_SYNC_OBJECT_DEFINITION_H
#define CAMPAIGN_SYNC_OBJECT_DEFINITION_H

#include "root_do.h"
#include "sync_sim_definition.h"

namespace Quazal {

// The simulation that an object belongs to. The names are invented.
class SyncObjectInfo : public DataSet {
public:
    SyncObjectInfo() { m_simulationID = SyncSim::GetInstance()->m_dsSyncSimAttributes.m_uiSimulationID; }

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_simulationID;
    }

    unsigned short m_simulationID;   // +0x00
};

// The part of SyncObject that is made from its definition. The name is invented.
class SyncObjectData : public RootDO {
public:
    SyncObjectData();
    virtual ~SyncObjectData() {}
    virtual bool IsWellKnown() const { return false; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return true; }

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

    SyncObjectInfo m_dsSyncObjectInfo; // +0x44
};

// The strings of the library name the class.
class SyncObject : public SyncObjectData {
public:
    SyncObject();
    virtual ~SyncObject();

    virtual void unk_slot_4() { unk_slot_20(); }
    virtual void WriteSteps(Message *, unsigned int, unsigned int) {}
    virtual void ReadSteps(Message *, unsigned int, unsigned int) {}
    virtual bool unk_slot_18(unsigned int) { return true; }
    virtual void unk_slot_19(int, int) {}
    virtual void unk_slot_20() {}
};

// The name is invented.
class SyncObjectClass : public DOClassOf<SyncObjectData, RootDOClass> {
public:
    SyncObjectClass(unsigned int id) : DOClassOf<SyncObjectData, RootDOClass>(id) {}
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

#endif // CAMPAIGN_SYNC_OBJECT_DEFINITION_H
