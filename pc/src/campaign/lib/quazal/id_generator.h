// id_generator.h -- hands out numbers that no other station uses
#ifndef CAMPAIGN_QUAZAL_ID_GENERATOR_H
#define CAMPAIGN_QUAZAL_ID_GENERATOR_H

#include "remote_call.h"
#include "root_do.h"

namespace Quazal {

// A range of numbers as a data set. Its text gives the members' names; the class name is invented.
class IDRange : public DataSet {
public:
    IDRange();                                                                          // 0x5ead0
    ~IDRange();                                                                         // 0x4e99f0

    bool Describe(NameQuery *member, String *text);                                     // 0x4e9900
    void Write(Message *message, unsigned __int64 time, bool complete);                             // 0x4e99a0

    unsigned int m_uiFirst;         // +0x00
    unsigned int m_uiLast;          // +0x04
};

// The part of IDGenerator that is made from its definition. The name is invented.
class IDGeneratorData : public RootDO {
public:
    IDGeneratorData();                                                                  // 0x4d2de0
    virtual ~IDGeneratorData() {}                                                       // slot 0: 0x4d32d0
    virtual bool IsWellKnown() const { return true; }                                   // slot 1: 0x4d2e30
    virtual void OnOperation(Operation *operation, int phase);                          // slot 6: 0x4d2b10
    virtual bool IsReliable() { return true; }                                          // slot 13: 0x4d2e10
    virtual bool unk_slot_14() { return true; }                                         // slot 14: 0x4d2e20

    static DuplicatedObject *Create(unsigned int flags);                                // 0x4d2a60
    static DuplicatedObject *Create(DOHandle handle);                                   // 0x4d2a80
    static DuplicatedObject *Create(DORequest *request);                                // 0x4d2aa0
    static DOHandle GetNewHandle();                                                     // 0x4d2ae0
    static void unk_10dd2b00();                                                         // 0x4d2b00

    void WriteDataSets(Message *message, void *context);                                // 0x4d3080
    void ReadDataSets(Message *message);                                                // 0x4d30e0
    bool Update(DataSet *dataSet, const unsigned __int64 &time);                                    // 0x4d3140
    bool Read(Message *message, unsigned char id);                                      // 0x4d31c0
    bool Forget(DataSet *dataSet, void *context);                                       // 0x4d2b60

    bool CallRequestIDRangeFromMaster(RMCContext *context, const unsigned int &count, unsigned int *first,
        unsigned int *last);                                                            // 0x4d2ba0
    void DispatchRequestIDRangeFromMaster(CallMethodOperation *operation);              // 0x4d2c40
    static void ReadRequestIDRangeFromMaster(RMCContext *context);                      // 0x4d2ca0
    void RequestIDRangeFromMaster(unsigned int count, unsigned int *first, unsigned int *last);     // 0x4d33c0

    IDRange m_rngMaster;            // +0x44
};

// IDGenerator.cpp and the text of the class name it. The members' names are invented.
class IDGenerator : public IDGeneratorData {
public:
    IDGenerator();                                                                      // 0x4d3300
    virtual ~IDGenerator();                                                             // slot 0: 0x4d3360

    static DOHandle GetHandleFor(InstanceNumber classId);                               // 0x49efd0: invented name
    bool SetRange(unsigned int first, unsigned int last);                               // 0x4d34d0: invented name
    bool GetID(unsigned int *id, unsigned int milliseconds);                            // 0x4d3670: invented name

private:
    IDRange m_current;              // +0x4c
    IDRange m_next;                 // +0x54
    unsigned int m_count;           // +0x5c
    RMCContext m_context;           // +0x60
    float m_growth;                 // +0x120
};

// The name is invented.
class IDGeneratorClass : public DOClassOf<IDGeneratorData, RootDOClass> {
public:
    IDGeneratorClass(unsigned int id);                                                  // 0x4d2f40
    virtual void AddDataSets(int remove);                                               // slot 2: 0x4d3010
    virtual DuplicatedObject *Create();                                                 // slot 3: 0x4d2900
    virtual void Delete(DuplicatedObject *object);                                      // slot 4: 0x4d2930
    virtual bool unk_slot_5(DuplicatedObject *object);                                  // slot 5: 0x4d2960
    virtual bool unk_slot_6(DuplicatedObject *object, int value);                       // slot 6: 0x4d2970
    virtual void Trace(DuplicatedObject *object, unsigned int flags);                        // slot 7: 0x4d2990
    virtual bool IsA(unsigned int classId);                                             // slot 15: 0x4d29b0
    virtual const wchar_t *GetName();                                                   // slot 16: 0x4d2950
    // slot 17: 0x4d29d0
    virtual bool DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member, String *text);
    virtual bool DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message);    // slot 18
    virtual bool DispatchCall(CallMethodOperation *operation);                          // slot 19: 0x4d2d80
    virtual bool DispatchResult(RMCContext *context);                                   // slot 20: 0x4d2db0
    virtual void unk_slot_22(int a, int b, int c);                                      // slot 22: 0x4d2a50

    static void Register(unsigned int id);                                              // 0x4d2f80

    static unsigned int s_id;                                                           // 0x1131b2ac

private:
    unsigned short m_requestIDRangeFromMaster;          // +0x20: number of the method
};

typedef DORefOf<IDGenerator, IDGeneratorClass> IDGeneratorRef;

// IDGenerator::GetHandleFor -- the number of the generator that serves a class.
inline DOHandle IDGenerator::GetHandleFor(InstanceNumber classId)
{
    DOHandle handle;
    handle.SetClass(IDGeneratorClass::s_id);
    handle.SetInstance(classId);
    return handle;
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ID_GENERATOR_H
