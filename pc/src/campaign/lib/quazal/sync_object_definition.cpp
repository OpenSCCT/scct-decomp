// sync_object_definition.cpp -- the class description of SyncObject, from SyncObjectDDL.cpp
#include "sync_object_definition.h"

namespace Quazal {

// Handles the data set m_dsSyncObjectInfo of SyncObject. The name is invented.
class SyncObjectInfoOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SyncObjectInfo *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SyncObjectInfo *)dataSet)->Read(message);
    }
};

// SyncObjectClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *SyncObjectClass::Create()
{
    return new (L"SyncObjectDDL.cpp", 0xb) SyncObject;
}

// SyncObjectClass::Delete -- deletes an object of the class. The name is invented.
void SyncObjectClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// SyncObjectClass::GetName -- the name of the class. The name is invented.
const wchar_t *SyncObjectClass::GetName()
{
    return L"SyncObject";
}

// SyncObjectClass::unk_slot_5 -- passes the call on to the object.
bool SyncObjectClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// SyncObjectClass::unk_slot_6 -- passes the call on to the object.
bool SyncObjectClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// SyncObjectClass::Trace -- has the object log its state. The name is invented.
void SyncObjectClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// SyncObjectClass::IsA -- whether the class is or derives from another one. The name is invented.
bool SyncObjectClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// SyncObjectClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool SyncObjectClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_dsSyncObjectInfo") {
        return ((SyncObjectData *)object)->m_dsSyncObjectInfo.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// SyncObjectClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool SyncObjectClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// SyncObjectClass::unk_slot_22 -- only passes the call on.
void SyncObjectClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// SyncObjectData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *SyncObjectData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(SyncObjectClass::s_id, flags);
}

// SyncObjectData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *SyncObjectData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(SyncObjectClass::s_id, handle);
}

// SyncObjectData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *SyncObjectData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(SyncObjectClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// SyncObjectData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle SyncObjectData::GetNewHandle()
{
    return GetDOClass(SyncObjectClass::s_id)->GetNewHandle();
}

// SyncObjectData::unk_nothing -- does nothing.
void SyncObjectData::unk_nothing()
{
}

// SyncObjectData::OnOperation -- asks an operation about each data set. The name is invented.
void SyncObjectData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(1)) {
            m_dsSyncObjectInfo.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(1)) {
            m_dsSyncObjectInfo.AfterOperation(operation);
        }
    }
    RootDO::OnOperation(operation, phase);
}

// SyncObjectData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool SyncObjectData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_dsSyncObjectInfo.Forget(context);
    }
    if (dataSet == &m_dsSyncObjectInfo) {
        return m_dsSyncObjectInfo.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// SyncObjectClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool SyncObjectClass::DispatchCall(CallMethodOperation *operation)
{
    return RootDOClass::DispatchCall(operation);
}

// SyncObjectClass::DispatchResult -- takes the answer to a call. The name is invented.
bool SyncObjectClass::DispatchResult(RMCContext *context)
{
    return RootDOClass::DispatchResult(context);
}

// SyncObjectData::SyncObjectData -- notes the class of the object. The name is invented.
SyncObjectData::SyncObjectData()
{
    m_handle.SetClass(SyncObjectClass::s_id);
}

// SyncObjectClass::Register -- makes the description of the class under a number. The name is
// invented.
void SyncObjectClass::Register(unsigned int id)
{
    s_id = id;
    SyncObjectClass *description = new (L"SyncObjectDDL.cpp", 0x36) SyncObjectClass(id);
    description->DOClass::Register();
}

// SyncObjectClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void SyncObjectClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"SyncObjectDDL.cpp", 0x19) SyncObjectInfoOperations);
        GetDataSet(1)->AddUpdateFilter(new (L"SyncObjectDDL.cpp", 0x1a) ConstantDataSetFilter);
    }
}

// SyncObjectData::WriteDataSets -- writes every data set. The name is invented.
void SyncObjectData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_dsSyncObjectInfo, 1, context, message);
    RootDO::WriteDataSets(message, context);
}

// SyncObjectData::ReadDataSets -- reads every data set. The name is invented.
void SyncObjectData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_dsSyncObjectInfo, 1, message);
    RootDO::ReadDataSets(message);
}

// SyncObjectData::Update -- sends one data set or all of them. The name is invented.
bool SyncObjectData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_dsSyncObjectInfo) {
        GetClass()->GetDataSet(1)->Update(this, &m_dsSyncObjectInfo, 1, time);
        if (dataSet == &m_dsSyncObjectInfo) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// SyncObjectData::Read -- reads the data set with a number. The name is invented.
bool SyncObjectData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_dsSyncObjectInfo, 1, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
