// sim_station_definition.h -- the part of SimStation that its definition gives
#ifndef CAMPAIGN_SIM_STATION_DEFINITION_H
#define CAMPAIGN_SIM_STATION_DEFINITION_H

#include "buffer.h"
#include "remote_call.h"
#include "sync_object_definition.h"

namespace Quazal {

// What the simulation had come to at each step. The names are invented.
class StateChecksum : public DataSet {
public:
    StateChecksum();
    ~StateChecksum();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_value0;
        *message >> m_value1;
        *message >> m_value2;
        *message >> m_value3;
        *message >> m_value4;
        *message >> m_value5;
    }

    unsigned int unk_0;              // +0x000
    unsigned int m_value0;           // +0x004
    unsigned int unk_8[0x54];        // +0x008
    unsigned int m_value1;           // +0x158
    unsigned int unk_15c[0x54];      // +0x15c
    unsigned int m_value2;           // +0x2ac
    unsigned int unk_2b0[0x54];      // +0x2b0
    unsigned int m_value3;           // +0x400
    unsigned int unk_404[0x54];      // +0x404
    unsigned int m_value4;           // +0x554
    unsigned int unk_558[0x54];      // +0x558
    unsigned int m_value5;           // +0x6a8
    unsigned int unk_6ac[0x54];      // +0x6ac
};

// How a station takes part in the simulation. The names are invented.
class SimStationInfo : public DataSet {
public:
    SimStationInfo();
    ~SimStationInfo();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        *message >> m_us4;
        *message >> m_uib0;
        *message >> m_us204;
    }

    unsigned int unk_0;              // +0x000
    unsigned short m_us4;            // +0x004
    unsigned short unk_6[0x55];      // +0x006
    unsigned int m_uib0;             // +0x0b0
    unsigned int unk_b4[0x54];       // +0x0b4
    unsigned short m_us204;          // +0x204
    unsigned short unk_206[0x55];    // +0x206
};

// The part of SimStation that is made from its definition. The name is invented.
class SimStationData : public SyncObject {
public:
    SimStationData();
    virtual ~SimStationData() {}
    virtual bool IsWellKnown() const { return false; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return true; }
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

    bool CallQueueSteps(RMCContext *context, const unsigned int &station,
        const unsigned int &first, const unsigned int &last, const Buffer &steps);
    void DispatchQueueSteps(CallMethodOperation *operation);
    static void ReadQueueSteps(RMCContext *context);
    void QueueSteps(unsigned int station, unsigned int first, unsigned int last,
        const Buffer &steps);

    StateChecksum m_dsStateChecksum;  // +0x48
    SimStationInfo m_dsStationInfo;   // +0x844
};

// The strings of the library name the class.
class SimStation : public SimStationData {
public:
    SimStation();
    virtual ~SimStation();

private:
    unsigned int unk_af4[7];
};

// The name is invented.
class SimStationClass : public DOClassOf<SimStationData, SyncObjectClass> {
public:
    SimStationClass(unsigned int id);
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
    unsigned short m_queueSteps;                    // number of the method
};

} // namespace Quazal

#endif // CAMPAIGN_SIM_STATION_DEFINITION_H
