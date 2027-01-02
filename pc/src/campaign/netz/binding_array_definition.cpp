// binding_array_definition.cpp -- the class description of BindingArray, from
// \\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\BindingArrayDDL.cpp
#include "binding_array_definition.h"

namespace Quazal {

// Handles the data set m_repData of BindingArray. The name is invented.
class BindingRepDataOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((BindingRepData *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((BindingRepData *)dataSet)->Read(message);
    }
};

// BindingArrayClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *BindingArrayClass::Create()
{
    return new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\BindingArrayDDL.cpp", 0xb) BindingArray;
}

// BindingArrayClass::Delete -- deletes an object of the class. The name is invented.
void BindingArrayClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// BindingArrayClass::GetName -- the name of the class. The name is invented.
const wchar_t *BindingArrayClass::GetName()
{
    return L"BindingArray";
}

// BindingArrayClass::unk_slot_5 -- passes the call on to the object.
bool BindingArrayClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// BindingArrayClass::unk_slot_6 -- passes the call on to the object.
bool BindingArrayClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// BindingArrayClass::Trace -- has the object log its state. The name is invented.
void BindingArrayClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// BindingArrayClass::IsA -- whether the class is or derives from another one. The name is invented.
bool BindingArrayClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// BindingArrayClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool BindingArrayClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_repData") {
        return ((BindingArrayData *)object)->m_repData.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// BindingArrayClass::DispatchMessage -- calls the method that a message names. The name is
// invented.
bool BindingArrayClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// BindingArrayClass::unk_slot_22 -- only passes the call on.
void BindingArrayClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// BindingArrayData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *BindingArrayData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(BindingArrayClass::s_id, flags);
}

// BindingArrayData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *BindingArrayData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(BindingArrayClass::s_id, handle);
}

// BindingArrayData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *BindingArrayData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(BindingArrayClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// BindingArrayData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle BindingArrayData::GetNewHandle()
{
    return GetDOClass(BindingArrayClass::s_id)->GetNewHandle();
}

// BindingArrayData::unk_nothing -- does nothing.
void BindingArrayData::unk_nothing()
{
}

// BindingArrayData::OnOperation -- asks an operation about each data set. The name is invented.
void BindingArrayData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(1)) {
            m_repData.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(1)) {
            m_repData.AfterOperation(operation);
        }
    }
    RootDO::OnOperation(operation, phase);
}

// BindingArrayData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool BindingArrayData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_repData.Forget(context);
    }
    if (dataSet == &m_repData) {
        return m_repData.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// BindingArrayClass::DispatchCall -- calls the method that has been asked for. The name is
// invented.
bool BindingArrayClass::DispatchCall(CallMethodOperation *operation)
{
    return RootDOClass::DispatchCall(operation);
}

// BindingArrayClass::DispatchResult -- takes the answer to a call. The name is invented.
bool BindingArrayClass::DispatchResult(RMCContext *context)
{
    return RootDOClass::DispatchResult(context);
}

// BindingArrayData::BindingArrayData -- notes the class of the object. The name is invented.
BindingArrayData::BindingArrayData()
{
    m_handle.SetClass(BindingArrayClass::s_id);
}

// BindingArrayClass::Register -- makes the description of the class under a number. The name is
// invented.
void BindingArrayClass::Register(unsigned int id)
{
    s_id = id;
    BindingArrayClass *description = new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\BindingArrayDDL.cpp", 0x35) BindingArrayClass(id);
    description->DOClass::Register();
}

// BindingArrayClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void BindingArrayClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\BindingArrayDDL.cpp", 0x19) BindingRepDataOperations);
    }
}

// BindingArrayData::WriteDataSets -- writes every data set. The name is invented.
void BindingArrayData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_repData, 1, context, message);
    RootDO::WriteDataSets(message, context);
}

// BindingArrayData::ReadDataSets -- reads every data set. The name is invented.
void BindingArrayData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_repData, 1, message);
    RootDO::ReadDataSets(message);
}

// BindingArrayData::Update -- sends one data set or all of them. The name is invented.
bool BindingArrayData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_repData) {
        GetClass()->GetDataSet(1)->Update(this, &m_repData, 1, time);
        if (dataSet == &m_repData) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// BindingArrayData::Read -- reads the data set with a number. The name is invented.
bool BindingArrayData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_repData, 1, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
