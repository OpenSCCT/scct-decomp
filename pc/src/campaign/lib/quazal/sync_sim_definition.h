// sync_sim_definition.h -- the part of SyncSim that its definition gives
#ifndef CAMPAIGN_SYNC_SIM_DEFINITION_H
#define CAMPAIGN_SYNC_SIM_DEFINITION_H

#include "clock.h"
#include "root_do.h"

namespace Quazal {

// What every station has to know of a simulation. Its text gives the names of the first two
// members; the others are invented.
class SyncSimAttributes : public DataSet {
public:
    SyncSimAttributes() : m_bChanged(false)
    {
        m_uiRNGSeed = (unsigned int)(unsigned __int64)Clock::GetLocalTime();
    }

    void SetChanged();                                                                  // 0x4f5690
    void ClearChanged();                                                                // 0x4f56a0

    // IsChanged -- whether the attributes have to be sent again. The name is invented.
    bool IsChanged() const { return m_bChanged; }

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_uiRNGSeed;
        *message >> m_uiSimulationID;
    }

    unsigned int m_uiRNGSeed;        // +0x00
    unsigned short m_uiSimulationID; // +0x04
    bool m_bChanged;                 // +0x06
};

// The part of SyncSim that is made from its definition. The name is invented.
class SyncSimData : public RootDO {
public:
    SyncSimData();
    virtual ~SyncSimData() {}
    virtual bool IsWellKnown() const { return true; }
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

    SyncSimAttributes m_dsSyncSimAttributes; // +0x44
};

// The strings of the library name the class.
class SyncSim : public SyncSimData {
public:
    SyncSim();
    virtual ~SyncSim();

    static SyncSim *GetInstance();

private:
    unsigned int unk_4c[0x293];
};

// The name is invented.
class SyncSimClass : public DOClassOf<SyncSimData, RootDOClass> {
public:
    SyncSimClass(unsigned int id) : DOClassOf<SyncSimData, RootDOClass>(id) {}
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

#endif // CAMPAIGN_SYNC_SIM_DEFINITION_H
