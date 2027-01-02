// chat_message_queue_definition.cpp -- the class description of ChatMessageQueue, from
// \\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\ChatMessageQueueDDL.cpp
#include "chat_message_queue_definition.h"

namespace Quazal {

// Handles the data set m_repData of ChatMessageQueue. The name is invented.
class ChatRepDataOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((ChatRepData *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((ChatRepData *)dataSet)->Read(message);
    }
};

// ChatMessageQueueClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *ChatMessageQueueClass::Create()
{
    return new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\ChatMessageQueueDDL.cpp", 0xb) ChatMessageQueue;
}

// ChatMessageQueueClass::Delete -- deletes an object of the class. The name is invented.
void ChatMessageQueueClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// ChatMessageQueueClass::GetName -- the name of the class. The name is invented.
const wchar_t *ChatMessageQueueClass::GetName()
{
    return L"ChatMessageQueue";
}

// ChatMessageQueueClass::unk_slot_5 -- passes the call on to the object.
bool ChatMessageQueueClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// ChatMessageQueueClass::unk_slot_6 -- passes the call on to the object.
bool ChatMessageQueueClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// ChatMessageQueueClass::Trace -- has the object log its state. The name is invented.
void ChatMessageQueueClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// ChatMessageQueueClass::IsA -- whether the class is or derives from another one. The name is
// invented.
bool ChatMessageQueueClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// ChatMessageQueueClass::DescribeMember -- writes a member of a data set as text. The name is
// invented.
bool ChatMessageQueueClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_repData") {
        return ((ChatMessageQueueData *)object)->m_repData.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// ChatMessageQueueClass::DispatchMessage -- calls the method that a message names. The name is
// invented.
bool ChatMessageQueueClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// ChatMessageQueueClass::unk_slot_22 -- only passes the call on.
void ChatMessageQueueClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// ChatMessageQueueData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *ChatMessageQueueData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(ChatMessageQueueClass::s_id, flags);
}

// ChatMessageQueueData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *ChatMessageQueueData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(ChatMessageQueueClass::s_id, handle);
}

// ChatMessageQueueData::Create -- makes the copy that another station asked for. The name is
// invented.
DuplicatedObject *ChatMessageQueueData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(ChatMessageQueueClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// ChatMessageQueueData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle ChatMessageQueueData::GetNewHandle()
{
    return GetDOClass(ChatMessageQueueClass::s_id)->GetNewHandle();
}

// ChatMessageQueueData::unk_nothing -- does nothing.
void ChatMessageQueueData::unk_nothing()
{
}

// ChatMessageQueueData::OnOperation -- asks an operation about each data set. The name is invented.
void ChatMessageQueueData::OnOperation(Operation *operation, int phase)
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

// ChatMessageQueueData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool ChatMessageQueueData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_repData.Forget(context);
    }
    if (dataSet == &m_repData) {
        return m_repData.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// ChatMessageQueueClass::DispatchCall -- calls the method that has been asked for. The name is
// invented.
bool ChatMessageQueueClass::DispatchCall(CallMethodOperation *operation)
{
    return RootDOClass::DispatchCall(operation);
}

// ChatMessageQueueClass::DispatchResult -- takes the answer to a call. The name is invented.
bool ChatMessageQueueClass::DispatchResult(RMCContext *context)
{
    return RootDOClass::DispatchResult(context);
}

// ChatMessageQueueData::ChatMessageQueueData -- notes the class of the object. The name is
// invented.
ChatMessageQueueData::ChatMessageQueueData()
{
    m_handle.SetClass(ChatMessageQueueClass::s_id);
}

// ChatMessageQueueClass::Register -- makes the description of the class under a number. The name
// is invented.
void ChatMessageQueueClass::Register(unsigned int id)
{
    s_id = id;
    ChatMessageQueueClass *description = new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\ChatMessageQueueDDL.cpp", 0x35) ChatMessageQueueClass(id);
    description->DOClass::Register();
}

// ChatMessageQueueClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void ChatMessageQueueClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\ChatMessageQueueDDL.cpp", 0x19) ChatRepDataOperations);
    }
}

// ChatMessageQueueData::WriteDataSets -- writes every data set. The name is invented.
void ChatMessageQueueData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_repData, 1, context, message);
    RootDO::WriteDataSets(message, context);
}

// ChatMessageQueueData::ReadDataSets -- reads every data set. The name is invented.
void ChatMessageQueueData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_repData, 1, message);
    RootDO::ReadDataSets(message);
}

// ChatMessageQueueData::Update -- sends one data set or all of them. The name is invented.
bool ChatMessageQueueData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_repData) {
        GetClass()->GetDataSet(1)->Update(this, &m_repData, 1, time);
        if (dataSet == &m_repData) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// ChatMessageQueueData::Read -- reads the data set with a number. The name is invented.
bool ChatMessageQueueData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_repData, 1, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
