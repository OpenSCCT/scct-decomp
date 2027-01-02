// binding_array_definition.h -- the part of BindingArray that its definition gives
#ifndef CAMPAIGN_BINDING_ARRAY_DEFINITION_H
#define CAMPAIGN_BINDING_ARRAY_DEFINITION_H

#include "../lib/quazal/quazal_string.h"
#include "../lib/quazal/root_do.h"

namespace Quazal {

// The names of the objects that the stations share. The names are invented.
class BindingRepData : public DataSet {
public:
    BindingRepData();
    ~BindingRepData();

    bool Describe(NameQuery *member, String *text);
    void Write(Message *message, unsigned __int64 time, bool complete);

    // Read -- takes the members from a message. The name is invented.
    void Read(Message *message)
    {
        for (int i = 0; i < 0xff; i++) {
            *message >> m_names[i];
        }
    }

    String m_names[0xff];            // +0x00
};

// The part of BindingArray that is made from its definition. The name is invented.
class BindingArrayData : public RootDO {
public:
    BindingArrayData();
    virtual ~BindingArrayData() {}
    virtual bool IsWellKnown() const { return true; }
    virtual void OnOperation(Operation *operation, int phase);
    virtual bool IsReliable() { return false; }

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

    BindingRepData m_repData;         // +0x44
};

// The strings of the library name the class.
class BindingArray : public BindingArrayData {
public:
    BindingArray();
    virtual ~BindingArray();
};

// The name is invented.
class BindingArrayClass : public DOClassOf<BindingArrayData, RootDOClass> {
public:
    BindingArrayClass(unsigned int id) : DOClassOf<BindingArrayData, RootDOClass>(id) {}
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

#endif // CAMPAIGN_BINDING_ARRAY_DEFINITION_H
