// session_clock_definition.cpp -- the class description of SessionClock, from SessionClockDDL.cpp
#include "session_clock_definition.h"

namespace Quazal {

// SessionClockClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *SessionClockClass::Create()
{
    return new (L"SessionClockDDL.cpp", 0xb) SessionClock;
}

// SessionClockClass::Delete -- deletes an object of the class. The name is invented.
void SessionClockClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// SessionClockClass::GetName -- the name of the class. The name is invented.
const wchar_t *SessionClockClass::GetName()
{
    return L"SessionClock";
}

// SessionClockClass::unk_slot_5 -- passes the call on to the object.
bool SessionClockClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// SessionClockClass::unk_slot_6 -- passes the call on to the object.
bool SessionClockClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// SessionClockClass::Trace -- has the object log its state. The name is invented.
void SessionClockClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// SessionClockClass::IsA -- whether the class is or derives from another one. The name is invented.
bool SessionClockClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// SessionClockClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool SessionClockClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// SessionClockClass::DispatchMessage -- calls the method that a message names. The name is
// invented.
bool SessionClockClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// SessionClockClass::unk_slot_22 -- only passes the call on.
void SessionClockClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// SessionClockData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *SessionClockData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(SessionClockClass::s_id, flags);
}

// SessionClockData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *SessionClockData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(SessionClockClass::s_id, handle);
}

// SessionClockData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *SessionClockData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(SessionClockClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// SessionClockData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle SessionClockData::GetNewHandle()
{
    return GetDOClass(SessionClockClass::s_id)->GetNewHandle();
}

// SessionClockData::unk_nothing -- does nothing.
void SessionClockData::unk_nothing()
{
}

// SessionClockData::OnOperation -- asks an operation about each data set. The name is invented.
void SessionClockData::OnOperation(Operation *operation, int phase)
{
    RootDO::OnOperation(operation, phase);
}

// SessionClockData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool SessionClockData::Forget(DataSet *dataSet, void *context)
{
    return RootDO::Forget(dataSet, context);
}

// SessionClockData::CallAdjustTime -- calls the method on the master. Its text gives the name.
bool SessionClockData::CallAdjustTime(RMCContext *context, const __int64 &adjustment)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("AdjustTime"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << adjustment;
    return context->Call();
}

// SessionClockData::DispatchAdjustTime -- answers a call of the method. Its text gives the name.
void SessionClockData::DispatchAdjustTime(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    __int64 adjustment;
    *parameters >> adjustment;
    AdjustTime(adjustment);
    operation->MakeReply();
}

// SessionClockData::ReadAdjustTime -- takes the results from the answer. Its text gives the name.
void SessionClockData::ReadAdjustTime(RMCContext *context)
{
    context->GetReply();
}

// SessionClockData::CallSyncRequest -- calls the method on the master. Its text gives the name.
bool SessionClockData::CallSyncRequest(RMCContext *context, const unsigned __int64 &sendTime)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("SyncRequest"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << sendTime;
    return context->Call();
}

// SessionClockData::DispatchSyncRequest -- answers a call of the method. Its text gives the name.
void SessionClockData::DispatchSyncRequest(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    unsigned __int64 sendTime;
    *parameters >> sendTime;
    SyncRequest(sendTime);
    operation->MakeReply();
}

// SessionClockData::ReadSyncRequest -- takes the results from the answer. Its text gives the name.
void SessionClockData::ReadSyncRequest(RMCContext *context)
{
    context->GetReply();
}

// SessionClockData::CallSyncResponse -- calls the method on the master. Its text gives the name.
bool SessionClockData::CallSyncResponse(RMCContext *context, const unsigned __int64 &sendTime,
    const unsigned __int64 &receiveTime, const int &offset)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("SyncResponse"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << sendTime;
    *parameters << receiveTime;
    *parameters << offset;
    return context->Call();
}

// SessionClockData::DispatchSyncResponse -- answers a call of the method. Its text gives the name.
void SessionClockData::DispatchSyncResponse(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    unsigned __int64 sendTime;
    *parameters >> sendTime;
    unsigned __int64 receiveTime;
    *parameters >> receiveTime;
    int offset;
    *parameters >> offset;
    SyncResponse(sendTime, receiveTime, offset);
    operation->MakeReply();
}

// SessionClockData::ReadSyncResponse -- takes the results from the answer. Its text gives the name.
void SessionClockData::ReadSyncResponse(RMCContext *context)
{
    context->GetReply();
}

// SessionClockClass::DispatchCall -- calls the method that has been asked for. The name is
// invented.
bool SessionClockClass::DispatchCall(CallMethodOperation *operation)
{
    if (operation->GetMethod() == m_adjustTime) {
        ((SessionClockData *)operation->GetTarget())->DispatchAdjustTime(operation);
        return true;
    }
    if (operation->GetMethod() == m_syncRequest) {
        ((SessionClockData *)operation->GetTarget())->DispatchSyncRequest(operation);
        return true;
    }
    if (operation->GetMethod() == m_syncResponse) {
        ((SessionClockData *)operation->GetTarget())->DispatchSyncResponse(operation);
        return true;
    }
    return RootDOClass::DispatchCall(operation);
}

// SessionClockClass::DispatchResult -- takes the answer to a call. The name is invented.
bool SessionClockClass::DispatchResult(RMCContext *context)
{
    if (context->GetMethod() == m_adjustTime) {
        SessionClockData::ReadAdjustTime(context);
        return true;
    }
    if (context->GetMethod() == m_syncRequest) {
        SessionClockData::ReadSyncRequest(context);
        return true;
    }
    if (context->GetMethod() == m_syncResponse) {
        SessionClockData::ReadSyncResponse(context);
        return true;
    }
    return RootDOClass::DispatchResult(context);
}

// SessionClockData::SessionClockData -- notes the class of the object. The name is invented.
SessionClockData::SessionClockData()
{
    m_handle.SetClass(SessionClockClass::s_id);
}

// SessionClockClass::SessionClockClass -- numbers the methods that can be called. The name is
// invented.
SessionClockClass::SessionClockClass(unsigned int id) : DOClassOf<SessionClockData, RootDOClass>(id)
{
    m_adjustTime = MethodIDGenerator::AddMethod("AdjustTime");
    m_syncRequest = MethodIDGenerator::AddMethod("SyncRequest");
    m_syncResponse = MethodIDGenerator::AddMethod("SyncResponse");
}

// SessionClockClass::Register -- makes the description of the class under a number. The name is
// invented.
void SessionClockClass::Register(unsigned int id)
{
    s_id = id;
    SessionClockClass *description = new (L"SessionClockDDL.cpp", 0x3c) SessionClockClass(id);
    description->DOClass::Register();
}

// SessionClockClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void SessionClockClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
}

// SessionClockData::WriteDataSets -- writes every data set. The name is invented.
void SessionClockData::WriteDataSets(Message *message, void *context)
{
    RootDO::WriteDataSets(message, context);
}

// SessionClockData::ReadDataSets -- reads every data set. The name is invented.
void SessionClockData::ReadDataSets(Message *message)
{
    RootDO::ReadDataSets(message);
}

// SessionClockData::Update -- sends one data set or all of them. The name is invented.
bool SessionClockData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    return RootDO::Update(dataSet, time);
}

// SessionClockData::Read -- reads the data set with a number. The name is invented.
bool SessionClockData::Read(Message *message, unsigned char id)
{
    return RootDO::Read(message, id);
}

} // namespace Quazal
