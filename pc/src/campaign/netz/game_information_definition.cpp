// game_information_definition.cpp -- the class description of GameInformation, from
// \\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\GameInformationDDL.cpp
#include "game_information_definition.h"

namespace Quazal {

// Handles the data set m_repData of GameInformation. The name is invented.
class GameRepDataOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((GameRepData *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((GameRepData *)dataSet)->Read(message);
    }
};

// GameInformationClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *GameInformationClass::Create()
{
    return new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\GameInformationDDL.cpp", 0xb) GameInformation;
}

// GameInformationClass::Delete -- deletes an object of the class. The name is invented.
void GameInformationClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// GameInformationClass::GetName -- the name of the class. The name is invented.
const wchar_t *GameInformationClass::GetName()
{
    return L"GameInformation";
}

// GameInformationClass::unk_slot_5 -- passes the call on to the object.
bool GameInformationClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// GameInformationClass::unk_slot_6 -- passes the call on to the object.
bool GameInformationClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// GameInformationClass::Trace -- has the object log its state. The name is invented.
void GameInformationClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// GameInformationClass::IsA -- whether the class is or derives from another one. The name is
// invented.
bool GameInformationClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// GameInformationClass::DescribeMember -- writes a member of a data set as text. The name is
// invented.
bool GameInformationClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_repData") {
        return ((GameInformationData *)object)->m_repData.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// GameInformationClass::DispatchMessage -- calls the method that a message names. The name is
// invented.
bool GameInformationClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// GameInformationClass::unk_slot_22 -- only passes the call on.
void GameInformationClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// GameInformationData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *GameInformationData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(GameInformationClass::s_id, flags);
}

// GameInformationData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *GameInformationData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(GameInformationClass::s_id, handle);
}

// GameInformationData::Create -- makes the copy that another station asked for. The name is
// invented.
DuplicatedObject *GameInformationData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(GameInformationClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// GameInformationData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle GameInformationData::GetNewHandle()
{
    return GetDOClass(GameInformationClass::s_id)->GetNewHandle();
}

// GameInformationData::unk_nothing -- does nothing.
void GameInformationData::unk_nothing()
{
}

// GameInformationData::OnOperation -- asks an operation about each data set. The name is invented.
void GameInformationData::OnOperation(Operation *operation, int phase)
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

// GameInformationData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool GameInformationData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_repData.Forget(context);
    }
    if (dataSet == &m_repData) {
        return m_repData.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// GameInformationClass::DispatchCall -- calls the method that has been asked for. The name is
// invented.
bool GameInformationClass::DispatchCall(CallMethodOperation *operation)
{
    return RootDOClass::DispatchCall(operation);
}

// GameInformationClass::DispatchResult -- takes the answer to a call. The name is invented.
bool GameInformationClass::DispatchResult(RMCContext *context)
{
    return RootDOClass::DispatchResult(context);
}

// GameInformationData::GameInformationData -- notes the class of the object. The name is invented.
GameInformationData::GameInformationData()
{
    m_handle.SetClass(GameInformationClass::s_id);
}

// GameInformationClass::Register -- makes the description of the class under a number. The name is
// invented.
void GameInformationClass::Register(unsigned int id)
{
    s_id = id;
    GameInformationClass *description = new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\GameInformationDDL.cpp", 0x35) GameInformationClass(id);
    description->DOClass::Register();
}

// GameInformationClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void GameInformationClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\GameInformationDDL.cpp", 0x19) GameRepDataOperations);
    }
}

// GameInformationData::WriteDataSets -- writes every data set. The name is invented.
void GameInformationData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_repData, 1, context, message);
    RootDO::WriteDataSets(message, context);
}

// GameInformationData::ReadDataSets -- reads every data set. The name is invented.
void GameInformationData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_repData, 1, message);
    RootDO::ReadDataSets(message);
}

// GameInformationData::Update -- sends one data set or all of them. The name is invented.
bool GameInformationData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_repData) {
        GetClass()->GetDataSet(1)->Update(this, &m_repData, 1, time);
        if (dataSet == &m_repData) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// GameInformationData::Read -- reads the data set with a number. The name is invented.
bool GameInformationData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_repData, 1, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
