// player_information_definition.cpp -- the class description of PlayerInformation, from
// \\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInformationDDL.cpp
#include "player_information_definition.h"

namespace Quazal {

// Handles the data set m_repData of PlayerInformation. The name is invented.
class PlayerRepDataOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((PlayerRepData *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((PlayerRepData *)dataSet)->Read(message);
    }
};

// PlayerInformationClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *PlayerInformationClass::Create()
{
    return new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInformationDDL.cpp", 0xb) PlayerInformation;
}

// PlayerInformationClass::Delete -- deletes an object of the class. The name is invented.
void PlayerInformationClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// PlayerInformationClass::GetName -- the name of the class. The name is invented.
const wchar_t *PlayerInformationClass::GetName()
{
    return L"PlayerInformation";
}

// PlayerInformationClass::unk_slot_5 -- passes the call on to the object.
bool PlayerInformationClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// PlayerInformationClass::unk_slot_6 -- passes the call on to the object.
bool PlayerInformationClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// PlayerInformationClass::Trace -- has the object log its state. The name is invented.
void PlayerInformationClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// PlayerInformationClass::IsA -- whether the class is or derives from another one. The name is
// invented.
bool PlayerInformationClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// PlayerInformationClass::DescribeMember -- writes a member of a data set as text. The name is
// invented.
bool PlayerInformationClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_repData") {
        return ((PlayerInformationData *)object)->m_repData.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// PlayerInformationClass::DispatchMessage -- calls the method that a message names. The name is
// invented.
bool PlayerInformationClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// PlayerInformationClass::unk_slot_22 -- only passes the call on.
void PlayerInformationClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// PlayerInformationData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *PlayerInformationData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(PlayerInformationClass::s_id, flags);
}

// PlayerInformationData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *PlayerInformationData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(PlayerInformationClass::s_id, handle);
}

// PlayerInformationData::Create -- makes the copy that another station asked for. The name is
// invented.
DuplicatedObject *PlayerInformationData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(PlayerInformationClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// PlayerInformationData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle PlayerInformationData::GetNewHandle()
{
    return GetDOClass(PlayerInformationClass::s_id)->GetNewHandle();
}

// PlayerInformationData::unk_nothing -- does nothing.
void PlayerInformationData::unk_nothing()
{
}

// PlayerInformationData::OnOperation -- asks an operation about each data set. The name is
// invented.
void PlayerInformationData::OnOperation(Operation *operation, int phase)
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

// PlayerInformationData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool PlayerInformationData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_repData.Forget(context);
    }
    if (dataSet == &m_repData) {
        return m_repData.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// PlayerInformationData::CallKick -- calls the method on the master. Its text gives the name.
bool PlayerInformationData::CallKick(RMCContext *context)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("Kick"))) {
        return false;
    }
    context->GetMessage();
    return context->Call();
}

// PlayerInformationData::DispatchKick -- answers a call of the method. Its text gives the name.
void PlayerInformationData::DispatchKick(CallMethodOperation *operation)
{
    operation->GetParameters();
    Kick();
    operation->MakeReply();
}

// PlayerInformationData::ReadKick -- takes the results from the answer. Its text gives the name.
void PlayerInformationData::ReadKick(RMCContext *context)
{
    context->GetReply();
}

// PlayerInformationClass::DispatchCall -- calls the method that has been asked for. The name is
// invented.
bool PlayerInformationClass::DispatchCall(CallMethodOperation *operation)
{
    if (operation->GetMethod() == m_kick) {
        ((PlayerInformationData *)operation->GetTarget())->DispatchKick(operation);
        return true;
    }
    return RootDOClass::DispatchCall(operation);
}

// PlayerInformationClass::DispatchResult -- takes the answer to a call. The name is invented.
bool PlayerInformationClass::DispatchResult(RMCContext *context)
{
    if (context->GetMethod() == m_kick) {
        PlayerInformationData::ReadKick(context);
        return true;
    }
    return RootDOClass::DispatchResult(context);
}

// PlayerInformationData::PlayerInformationData -- notes the class of the object. The name is
// invented.
PlayerInformationData::PlayerInformationData()
{
    m_handle.SetClass(PlayerInformationClass::s_id);
}

// PlayerInformationClass::PlayerInformationClass -- numbers the methods that can be called. The
// name is invented.
PlayerInformationClass::PlayerInformationClass(unsigned int id) : DOClassOf<PlayerInformationData,
    RootDOClass>(id)
{
    m_kick = MethodIDGenerator::AddMethod("Kick");
}

// PlayerInformationClass::Register -- makes the description of the class under a number. The name
// is invented.
void PlayerInformationClass::Register(unsigned int id)
{
    s_id = id;
    PlayerInformationClass *description = new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInformationDDL.cpp", 0x38) PlayerInformationClass(id);
    description->DOClass::Register();
}

// PlayerInformationClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void PlayerInformationClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInformationDDL.cpp", 0x1a) PlayerRepDataOperations);
    }
}

// PlayerInformationData::WriteDataSets -- writes every data set. The name is invented.
void PlayerInformationData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_repData, 1, context, message);
    RootDO::WriteDataSets(message, context);
}

// PlayerInformationData::ReadDataSets -- reads every data set. The name is invented.
void PlayerInformationData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_repData, 1, message);
    RootDO::ReadDataSets(message);
}

// PlayerInformationData::Update -- sends one data set or all of them. The name is invented.
bool PlayerInformationData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_repData) {
        GetClass()->GetDataSet(1)->Update(this, &m_repData, 1, time);
        if (dataSet == &m_repData) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// PlayerInformationData::Read -- reads the data set with a number. The name is invented.
bool PlayerInformationData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_repData, 1, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
