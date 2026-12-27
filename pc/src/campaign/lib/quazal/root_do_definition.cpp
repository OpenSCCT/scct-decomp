// root_do_definition.cpp -- the class description of RootDO, from RootDODDL.cpp
#include "remote_call.h"
#include "root_do.h"

namespace Quazal {

// RootDOClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *RootDOClass::Create()
{
    return new (L"RootDODDL.cpp", 0xb) RootDO;
}

// RootDOClass::Delete -- deletes an object of the class. The name is invented.
void RootDOClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// RootDOClass::GetName -- the name of the class. The name is invented.
const wchar_t *RootDOClass::GetName()
{
    return L"RootDO";
}

// RootDOClass::unk_slot_5 -- passes the call on to the object.
bool RootDOClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// RootDOClass::unk_slot_6 -- passes the call on to the object.
bool RootDOClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// RootDOClass::Trace -- has the object log its state. The name is invented.
void RootDOClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// RootDOClass::IsA -- whether the class is or derives from another one. The name is invented.
bool RootDOClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return DOClass::IsA(classId);
}

// RootDOClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool RootDOClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    return DOClass::DescribeMember(object, dataSet, member, text);
}

// RootDOClass::DispatchCall -- the class has no such methods. The name is invented.
bool RootDOClass::DispatchCall(CallMethodOperation *operation)
{
    return DOClass::DispatchCall(operation);
}

// RootDOClass::DispatchResult -- the class has no such methods. The name is invented.
bool RootDOClass::DispatchResult(RMCContext *context)
{
    return DOClass::DispatchResult(context);
}

// RootDOClass::unk_slot_22 -- only passes the call on.
void RootDOClass::unk_slot_22(int a, int b, int c)
{
    DOClass::unk_slot_22(a, b, c);
}

// RootDOData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *RootDOData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(RootDOClass::s_id, flags);
}

// RootDOData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *RootDOData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(RootDOClass::s_id, handle);
}

// RootDOData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *RootDOData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(RootDOClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// RootDOData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle RootDOData::GetNewHandle()
{
    return GetDOClass(RootDOClass::s_id)->GetNewHandle();
}

// RootDOData::unk_nothing -- does nothing.
void RootDOData::unk_nothing()
{
}

// RootDOData::OnOperation -- asks an operation about each data set. The name is invented.
void RootDOData::OnOperation(Operation *operation, int phase)
{
    DuplicatedObject::OnOperation(operation, phase);
}

// RootDOData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool RootDOData::Forget(DataSet *dataSet, void *context)
{
    return DuplicatedObject::Forget(dataSet, context);
}

// RootDOData::SendAddDuplicaLocation -- asks the master for the method that its text names. The verb is invented.
void RootDOData::SendAddDuplicaLocation(DOHandle station, DOHandle sender, bool known, DOHandle location)
{
    unsigned short method = MethodIDGenerator::GetID("AddDuplicaLocation");
    Message *message = CreateCallMessage(method);
    *message << station.GetValue();
    *message << sender.GetValue();
    *message << known;
    *message << location.GetValue();
    SendCall(false, message);
}

// RootDOData::ForwardAddDuplicaLocation -- passes the call of the method on that its text names. The verb is invented.
void RootDOData::ForwardAddDuplicaLocation(DOHandle station, DOHandle sender, bool known, DOHandle location)
{
    unsigned short method = MethodIDGenerator::GetID("AddDuplicaLocation");
    Message *message = CreateCallMessage(method);
    *message << station.GetValue();
    *message << sender.GetValue();
    *message << known;
    *message << location.GetValue();
    SendCall(true, message);
}

// RootDOData::DispatchAddDuplicaLocation -- answers a call of the method. Its text gives the name.
void RootDOData::DispatchAddDuplicaLocation(Message *message)
{
    DOHandle station;
    *message >> station;
    DOHandle sender;
    *message >> sender;
    bool known;
    *message >> known;
    DOHandle location;
    *message >> location;
    AddDuplicaLocation(station, sender, known, location);
}

// RootDOData::SendDeleteDuplica -- asks the master for the method that its text names. The verb is invented.
void RootDOData::SendDeleteDuplica(DOHandle station)
{
    unsigned short method = MethodIDGenerator::GetID("DeleteDuplica");
    Message *message = CreateCallMessage(method);
    *message << station.GetValue();
    SendCall(false, message);
}

// RootDOData::ForwardDeleteDuplica -- passes the call of the method on that its text names. The verb is invented.
void RootDOData::ForwardDeleteDuplica(DOHandle station)
{
    unsigned short method = MethodIDGenerator::GetID("DeleteDuplica");
    Message *message = CreateCallMessage(method);
    *message << station.GetValue();
    SendCall(true, message);
}

// RootDOData::DispatchDeleteDuplica -- answers a call of the method. Its text gives the name.
void RootDOData::DispatchDeleteDuplica(Message *message)
{
    DOHandle station;
    *message >> station;
    DeleteDuplica(station);
}

// RootDOData::SendRemoveFromCachedDuplicationSet -- asks the master for the method that its text names. The verb is invented.
void RootDOData::SendRemoveFromCachedDuplicationSet(DOHandle station)
{
    unsigned short method = MethodIDGenerator::GetID("RemoveFromCachedDuplicationSet");
    Message *message = CreateCallMessage(method);
    *message << station.GetValue();
    SendCall(false, message);
}

// RootDOData::ForwardRemoveFromCachedDuplicationSet -- passes the call of the method on that its text names. The verb is invented.
void RootDOData::ForwardRemoveFromCachedDuplicationSet(DOHandle station)
{
    unsigned short method = MethodIDGenerator::GetID("RemoveFromCachedDuplicationSet");
    Message *message = CreateCallMessage(method);
    *message << station.GetValue();
    SendCall(true, message);
}

// RootDOData::DispatchRemoveFromCachedDuplicationSet -- answers a call of the method. Its text gives the name.
void RootDOData::DispatchRemoveFromCachedDuplicationSet(Message *message)
{
    DOHandle station;
    *message >> station;
    RemoveFromCachedDuplicationSet(station);
}

// RootDOData::RootDOData -- notes the class of the object. The name is invented.
RootDOData::RootDOData()
{
    m_handle.SetClass(RootDOClass::s_id);
}

// RootDOClass::RootDOClass -- numbers the methods that can be called. The name is invented.
RootDOClass::RootDOClass(unsigned int id) : DOClassOf<RootDOData, DOClass>(id)
{
    m_addDuplicaLocation = MethodIDGenerator::AddMethod("AddDuplicaLocation");
    m_deleteDuplica = MethodIDGenerator::AddMethod("DeleteDuplica");
    m_removeFromCachedDuplicationSet = MethodIDGenerator::AddMethod("RemoveFromCachedDuplicationSet");
}

// RootDOClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool RootDOClass::DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message)
{
    if (method == m_addDuplicaLocation) {
        ((RootDOData *)object)->DispatchAddDuplicaLocation(message);
        return true;
    }
    if (method == m_deleteDuplica) {
        ((RootDOData *)object)->DispatchDeleteDuplica(message);
        return true;
    }
    if (method == m_removeFromCachedDuplicationSet) {
        ((RootDOData *)object)->DispatchRemoveFromCachedDuplicationSet(message);
        return true;
    }
    return false;
}

// RootDOClass::Register -- makes the description of the class under a number. The name is
// invented.
void RootDOClass::Register(unsigned int id)
{
    s_id = id;
    RootDOClass *description = new (L"RootDODDL.cpp", 0x37) RootDOClass(id);
    description->DOClass::Register();
}

// RootDOClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void RootDOClass::AddDataSets(int remove)
{
    DOClass::AddDataSets(remove);
}

// RootDOData::WriteDataSets -- writes every data set. The name is invented.
void RootDOData::WriteDataSets(Message *message, void *context)
{
    DuplicatedObject::WriteDataSets(message, context);
}

// RootDOData::ReadDataSets -- reads every data set. The name is invented.
void RootDOData::ReadDataSets(Message *message)
{
    DuplicatedObject::ReadDataSets(message);
}

// RootDOData::Update -- sends one data set or all of them. The name is invented.
bool RootDOData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    return DuplicatedObject::Update(dataSet, time);
}

// RootDOData::Read -- reads the data set with a number. The name is invented.
bool RootDOData::Read(Message *message, unsigned char id)
{
    return DuplicatedObject::Read(message, id);
}

} // namespace Quazal
