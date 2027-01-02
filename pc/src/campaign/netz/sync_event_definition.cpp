// sync_event_definition.cpp -- the class description of SyncEvent, from
// \\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\SyncEventDDL.cpp
#include "sync_event_definition.h"

namespace Quazal {

// Handles the data set m_EventQueue of SyncEvent. The name is invented.
class EventQueueOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((EventQueue *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((EventQueue *)dataSet)->Read(message);
    }
};

// SyncEventClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *SyncEventClass::Create()
{
    return new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\SyncEventDDL.cpp", 0xb) SyncEvent;
}

// SyncEventClass::Delete -- deletes an object of the class. The name is invented.
void SyncEventClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// SyncEventClass::GetName -- the name of the class. The name is invented.
const wchar_t *SyncEventClass::GetName()
{
    return L"SyncEvent";
}

// SyncEventClass::unk_slot_5 -- passes the call on to the object.
bool SyncEventClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// SyncEventClass::unk_slot_6 -- passes the call on to the object.
bool SyncEventClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// SyncEventClass::Trace -- has the object log its state. The name is invented.
void SyncEventClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// SyncEventClass::IsA -- whether the class is or derives from another one. The name is invented.
bool SyncEventClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return SyncObjectClass::IsA(classId);
}

// SyncEventClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool SyncEventClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_EventQueue") {
        return ((SyncEventData *)object)->m_EventQueue.Describe(member, text);
    }
    return SyncObjectClass::DescribeMember(object, dataSet, member, text);
}

// SyncEventClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool SyncEventClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return SyncObjectClass::DispatchMessage(object, method, message);
}

// SyncEventClass::unk_slot_22 -- only passes the call on.
void SyncEventClass::unk_slot_22(int a, int b, int c)
{
    SyncObjectClass::unk_slot_22(a, b, c);
}

// SyncEventData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *SyncEventData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(SyncEventClass::s_id, flags);
}

// SyncEventData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *SyncEventData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(SyncEventClass::s_id, handle);
}

// SyncEventData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *SyncEventData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(SyncEventClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// SyncEventData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle SyncEventData::GetNewHandle()
{
    return GetDOClass(SyncEventClass::s_id)->GetNewHandle();
}

// SyncEventData::unk_nothing -- does nothing.
void SyncEventData::unk_nothing()
{
}

// SyncEventData::OnOperation -- asks an operation about each data set. The name is invented.
void SyncEventData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(2)) {
            m_EventQueue.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(2)) {
            m_EventQueue.AfterOperation(operation);
        }
    }
    SyncObject::OnOperation(operation, phase);
}

// SyncEventData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool SyncEventData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_EventQueue.Forget(context);
    }
    if (dataSet == &m_EventQueue) {
        return m_EventQueue.Forget(context);
    }
    return SyncObject::Forget(dataSet, context);
}

// SyncEventClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool SyncEventClass::DispatchCall(CallMethodOperation *operation)
{
    return SyncObjectClass::DispatchCall(operation);
}

// SyncEventClass::DispatchResult -- takes the answer to a call. The name is invented.
bool SyncEventClass::DispatchResult(RMCContext *context)
{
    return SyncObjectClass::DispatchResult(context);
}

// SyncEventData::SyncEventData -- notes the class of the object. The name is invented.
SyncEventData::SyncEventData()
{
    m_handle.SetClass(SyncEventClass::s_id);
}

// SyncEventClass::Register -- makes the description of the class under a number. The name is
// invented.
void SyncEventClass::Register(unsigned int id)
{
    s_id = id;
    SyncEventClass *description = new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\SyncEventDDL.cpp", 0x35) SyncEventClass(id);
    description->DOClass::Register();
}

// SyncEventClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void SyncEventClass::AddDataSets(int remove)
{
    SyncObjectClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(2);
        GetDataSet(2)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\SyncEventDDL.cpp", 0x19) EventQueueOperations);
    }
}

// SyncEventData::WriteDataSets -- writes every data set. The name is invented.
void SyncEventData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(2)->WriteChecked(this, &m_EventQueue, 2, context, message);
    SyncObject::WriteDataSets(message, context);
}

// SyncEventData::ReadDataSets -- reads every data set. The name is invented.
void SyncEventData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(2)->ReadChecked(this, &m_EventQueue, 2, message);
    SyncObject::ReadDataSets(message);
}

// SyncEventData::Update -- sends one data set or all of them. The name is invented.
bool SyncEventData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_EventQueue) {
        GetClass()->GetDataSet(2)->Update(this, &m_EventQueue, 2, time);
        if (dataSet == &m_EventQueue) {
            return true;
        }
    }
    return SyncObject::Update(dataSet, time);
}

// SyncEventData::Read -- reads the data set with a number. The name is invented.
bool SyncEventData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 2:
        GetClass()->GetDataSet(2)->Read(this, &m_EventQueue, 2, message);
        return true;
    }
    return SyncObject::Read(message, id);
}

} // namespace Quazal
