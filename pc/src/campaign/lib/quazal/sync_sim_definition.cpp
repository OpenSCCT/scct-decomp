// sync_sim_definition.cpp -- the class description of SyncSim, from SyncSimDDL.cpp
#include "sync_sim_definition.h"

namespace Quazal {

// Handles the data set m_dsSyncSimAttributes of SyncSim. The name is invented.
class SyncSimAttributesOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SyncSimAttributes *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SyncSimAttributes *)dataSet)->Read(message);
    }
};

// Lets m_dsSyncSimAttributes of SyncSim go out only after a change. The name is invented.
class SyncSimAttributesFilter : public DataSetFilter {
public:
    // Passes -- whether the data set has to be sent. The name is invented.
    virtual bool Passes(DuplicatedObject *, DataSet *dataSet, unsigned __int64)
    {
        return ((SyncSimAttributes *)dataSet)->IsChanged();
    }

    // OnSent -- notes that the data set has been sent. The name is invented.
    virtual void OnSent(DuplicatedObject *, DataSet *dataSet, unsigned __int64, unsigned int)
    {
        ((SyncSimAttributes *)dataSet)->ClearChanged();
    }
};

// SyncSimClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *SyncSimClass::Create()
{
    return new (L"SyncSimDDL.cpp", 0xb) SyncSim;
}

// SyncSimClass::Delete -- deletes an object of the class. The name is invented.
void SyncSimClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// SyncSimClass::GetName -- the name of the class. The name is invented.
const wchar_t *SyncSimClass::GetName()
{
    return L"SyncSim";
}

// SyncSimClass::unk_slot_5 -- passes the call on to the object.
bool SyncSimClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// SyncSimClass::unk_slot_6 -- passes the call on to the object.
bool SyncSimClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// SyncSimClass::Trace -- has the object log its state. The name is invented.
void SyncSimClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// SyncSimClass::IsA -- whether the class is or derives from another one. The name is invented.
bool SyncSimClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// SyncSimClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool SyncSimClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member,
    String *text)
{
    if (dataSet->GetName() == L"m_dsSyncSimAttributes") {
        return ((SyncSimData *)object)->m_dsSyncSimAttributes.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// SyncSimClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool SyncSimClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// SyncSimClass::unk_slot_22 -- only passes the call on.
void SyncSimClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// SyncSimData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *SyncSimData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(SyncSimClass::s_id, flags);
}

// SyncSimData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *SyncSimData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(SyncSimClass::s_id, handle);
}

// SyncSimData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *SyncSimData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(SyncSimClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// SyncSimData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle SyncSimData::GetNewHandle()
{
    return GetDOClass(SyncSimClass::s_id)->GetNewHandle();
}

// SyncSimData::unk_nothing -- does nothing.
void SyncSimData::unk_nothing()
{
}

// SyncSimData::OnOperation -- asks an operation about each data set. The name is invented.
void SyncSimData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(1)) {
            m_dsSyncSimAttributes.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(1)) {
            m_dsSyncSimAttributes.AfterOperation(operation);
        }
    }
    RootDO::OnOperation(operation, phase);
}

// SyncSimData::Forget -- makes one data set or all of them forget a context. The name is invented.
bool SyncSimData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_dsSyncSimAttributes.Forget(context);
    }
    if (dataSet == &m_dsSyncSimAttributes) {
        return m_dsSyncSimAttributes.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// SyncSimClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool SyncSimClass::DispatchCall(CallMethodOperation *operation)
{
    return RootDOClass::DispatchCall(operation);
}

// SyncSimClass::DispatchResult -- takes the answer to a call. The name is invented.
bool SyncSimClass::DispatchResult(RMCContext *context)
{
    return RootDOClass::DispatchResult(context);
}

// SyncSimData::SyncSimData -- notes the class of the object. The name is invented.
SyncSimData::SyncSimData()
{
    m_handle.SetClass(SyncSimClass::s_id);
}

// SyncSimClass::Register -- makes the description of the class under a number. The name is
// invented.
void SyncSimClass::Register(unsigned int id)
{
    s_id = id;
    SyncSimClass *description = new (L"SyncSimDDL.cpp", 0x36) SyncSimClass(id);
    description->DOClass::Register();
}

// SyncSimClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void SyncSimClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"SyncSimDDL.cpp", 0x19) SyncSimAttributesOperations);
        GetDataSet(1)->AddUpdateFilter(new (L"SyncSimDDL.cpp", 0x1a) SyncSimAttributesFilter);
    }
}

// SyncSimData::WriteDataSets -- writes every data set. The name is invented.
void SyncSimData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_dsSyncSimAttributes, 1, context, message);
    RootDO::WriteDataSets(message, context);
}

// SyncSimData::ReadDataSets -- reads every data set. The name is invented.
void SyncSimData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_dsSyncSimAttributes, 1, message);
    RootDO::ReadDataSets(message);
}

// SyncSimData::Update -- sends one data set or all of them. The name is invented.
bool SyncSimData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_dsSyncSimAttributes) {
        GetClass()->GetDataSet(1)->Update(this, &m_dsSyncSimAttributes, 1, time);
        if (dataSet == &m_dsSyncSimAttributes) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// SyncSimData::Read -- reads the data set with a number. The name is invented.
bool SyncSimData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_dsSyncSimAttributes, 1, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
