// promotion_referee_definition.cpp -- the class description of PromotionReferee, from
// PromotionRefereeDDL.cpp
#include "promotion_referee_definition.h"

namespace Quazal {

// PromotionRefereeClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *PromotionRefereeClass::Create()
{
    return new (L"PromotionRefereeDDL.cpp", 0xb) PromotionReferee;
}

// PromotionRefereeClass::Delete -- deletes an object of the class. The name is invented.
void PromotionRefereeClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// PromotionRefereeClass::GetName -- the name of the class. The name is invented.
const wchar_t *PromotionRefereeClass::GetName()
{
    return L"PromotionReferee";
}

// PromotionRefereeClass::unk_slot_5 -- passes the call on to the object.
bool PromotionRefereeClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// PromotionRefereeClass::unk_slot_6 -- passes the call on to the object.
bool PromotionRefereeClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// PromotionRefereeClass::Trace -- has the object log its state. The name is invented.
void PromotionRefereeClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// PromotionRefereeClass::IsA -- whether the class is or derives from another one. The name is
// invented.
bool PromotionRefereeClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// PromotionRefereeClass::DescribeMember -- writes a member of a data set as text. The name is
// invented.
bool PromotionRefereeClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// PromotionRefereeClass::DispatchMessage -- calls the method that a message names. The name is
// invented.
bool PromotionRefereeClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// PromotionRefereeClass::unk_slot_22 -- only passes the call on.
void PromotionRefereeClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// PromotionRefereeData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *PromotionRefereeData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(PromotionRefereeClass::s_id, flags);
}

// PromotionRefereeData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *PromotionRefereeData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(PromotionRefereeClass::s_id, handle);
}

// PromotionRefereeData::Create -- makes the copy that another station asked for. The name is
// invented.
DuplicatedObject *PromotionRefereeData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(PromotionRefereeClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// PromotionRefereeData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle PromotionRefereeData::GetNewHandle()
{
    return GetDOClass(PromotionRefereeClass::s_id)->GetNewHandle();
}

// PromotionRefereeData::unk_nothing -- does nothing.
void PromotionRefereeData::unk_nothing()
{
}

// PromotionRefereeData::OnOperation -- asks an operation about each data set. The name is invented.
void PromotionRefereeData::OnOperation(Operation *operation, int phase)
{
    RootDO::OnOperation(operation, phase);
}

// PromotionRefereeData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool PromotionRefereeData::Forget(DataSet *dataSet, void *context)
{
    return RootDO::Forget(dataSet, context);
}

// PromotionRefereeData::CallConfirmElection -- calls the method on the master. Its text gives the
// name.
bool PromotionRefereeData::CallConfirmElection(RMCContext *context, const DOHandle &group,
    const DOHandle &candidate, const DOHandle &elector)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("ConfirmElection"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << group.GetValue();
    *parameters << candidate.GetValue();
    *parameters << elector.GetValue();
    return context->Call();
}

// PromotionRefereeData::DispatchConfirmElection -- answers a call of the method. Its text gives
// the name.
void PromotionRefereeData::DispatchConfirmElection(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    DOHandle group;
    *parameters >> group;
    DOHandle candidate;
    *parameters >> candidate;
    DOHandle elector;
    *parameters >> elector;
    ConfirmElection(group, candidate, elector);
    operation->MakeReply();
}

// PromotionRefereeData::ReadConfirmElection -- takes the results from the answer. Its text gives
// the name.
void PromotionRefereeData::ReadConfirmElection(RMCContext *context)
{
    context->GetReply();
}

// PromotionRefereeData::CallDeclinePromotion -- calls the method on the master. Its text gives the
// name.
bool PromotionRefereeData::CallDeclinePromotion(RMCContext *context, const DOHandle &group,
    const DOHandle &candidate)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("DeclinePromotion"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << group.GetValue();
    *parameters << candidate.GetValue();
    return context->Call();
}

// PromotionRefereeData::DispatchDeclinePromotion -- answers a call of the method. Its text gives
// the name.
void PromotionRefereeData::DispatchDeclinePromotion(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    DOHandle group;
    *parameters >> group;
    DOHandle candidate;
    *parameters >> candidate;
    DeclinePromotion(group, candidate);
    operation->MakeReply();
}

// PromotionRefereeData::ReadDeclinePromotion -- takes the results from the answer. Its text gives
// the name.
void PromotionRefereeData::ReadDeclinePromotion(RMCContext *context)
{
    context->GetReply();
}

// PromotionRefereeData::CallElectNewMaster -- calls the method on the master. Its text gives the
// name.
bool PromotionRefereeData::CallElectNewMaster(RMCContext *context, const DOHandle &group,
    const DOHandle &candidate, const unsigned char &reason, const DOHandle &elector,
    const unsigned char &round, const unsigned short &load, DOHandle *master, unsigned char *answer)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("ElectNewMaster"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << group.GetValue();
    *parameters << candidate.GetValue();
    *parameters << reason;
    *parameters << elector.GetValue();
    *parameters << round;
    *parameters << load;
    if (context != 0) {
        context->AddResult(master);
        context->AddResult(answer);
    }
    return context->Call();
}

// PromotionRefereeData::DispatchElectNewMaster -- answers a call of the method. Its text gives the
// name.
void PromotionRefereeData::DispatchElectNewMaster(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    DOHandle group;
    *parameters >> group;
    DOHandle candidate;
    *parameters >> candidate;
    unsigned char reason;
    *parameters >> reason;
    DOHandle elector;
    *parameters >> elector;
    unsigned char round;
    *parameters >> round;
    unsigned short load;
    *parameters >> load;
    DOHandle master;
    unsigned char answer;
    ElectNewMaster(group, candidate, reason, elector, round, load, &master, &answer);
    Message *reply = operation->MakeReply();
    *reply << master.GetValue();
    *reply << answer;
}

// PromotionRefereeData::ReadElectNewMaster -- takes the results from the answer. Its text gives
// the name.
void PromotionRefereeData::ReadElectNewMaster(RMCContext *context)
{
    Message *reply = context->GetReply();
    DOHandle *master = (DOHandle *)context->GetResult(0);
    if (master != 0) {
        *reply >> *master;
    } else {
        DOHandle unused;
        *reply >> unused;
    }
    unsigned char *answer = (unsigned char *)context->GetResult(1);
    if (answer != 0) {
        *reply >> *answer;
    } else {
        unsigned char unused;
        *reply >> unused;
    }
}

// PromotionRefereeClass::DispatchCall -- calls the method that has been asked for. The name is
// invented.
bool PromotionRefereeClass::DispatchCall(CallMethodOperation *operation)
{
    if (operation->GetMethod() == m_confirmElection) {
        ((PromotionRefereeData *)operation->GetTarget())->DispatchConfirmElection(operation);
        return true;
    }
    if (operation->GetMethod() == m_declinePromotion) {
        ((PromotionRefereeData *)operation->GetTarget())->DispatchDeclinePromotion(operation);
        return true;
    }
    if (operation->GetMethod() == m_electNewMaster) {
        ((PromotionRefereeData *)operation->GetTarget())->DispatchElectNewMaster(operation);
        return true;
    }
    return RootDOClass::DispatchCall(operation);
}

// PromotionRefereeClass::DispatchResult -- takes the answer to a call. The name is invented.
bool PromotionRefereeClass::DispatchResult(RMCContext *context)
{
    if (context->GetMethod() == m_confirmElection) {
        PromotionRefereeData::ReadConfirmElection(context);
        return true;
    }
    if (context->GetMethod() == m_declinePromotion) {
        PromotionRefereeData::ReadDeclinePromotion(context);
        return true;
    }
    if (context->GetMethod() == m_electNewMaster) {
        PromotionRefereeData::ReadElectNewMaster(context);
        return true;
    }
    return RootDOClass::DispatchResult(context);
}

// PromotionRefereeData::PromotionRefereeData -- notes the class of the object. The name is
// invented.
PromotionRefereeData::PromotionRefereeData()
{
    m_handle.SetClass(PromotionRefereeClass::s_id);
}

// PromotionRefereeClass::PromotionRefereeClass -- numbers the methods that can be called. The name
// is invented.
PromotionRefereeClass::PromotionRefereeClass(unsigned int id) : DOClassOf<PromotionRefereeData,
    RootDOClass>(id)
{
    m_confirmElection = MethodIDGenerator::AddMethod("ConfirmElection");
    m_declinePromotion = MethodIDGenerator::AddMethod("DeclinePromotion");
    m_electNewMaster = MethodIDGenerator::AddMethod("ElectNewMaster");
}

// PromotionRefereeClass::Register -- makes the description of the class under a number. The name
// is invented.
void PromotionRefereeClass::Register(unsigned int id)
{
    s_id = id;
    PromotionRefereeClass *description = new (L"PromotionRefereeDDL.cpp",
        0x3c) PromotionRefereeClass(id);
    description->DOClass::Register();
}

// PromotionRefereeClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void PromotionRefereeClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
}

// PromotionRefereeData::WriteDataSets -- writes every data set. The name is invented.
void PromotionRefereeData::WriteDataSets(Message *message, void *context)
{
    RootDO::WriteDataSets(message, context);
}

// PromotionRefereeData::ReadDataSets -- reads every data set. The name is invented.
void PromotionRefereeData::ReadDataSets(Message *message)
{
    RootDO::ReadDataSets(message);
}

// PromotionRefereeData::Update -- sends one data set or all of them. The name is invented.
bool PromotionRefereeData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    return RootDO::Update(dataSet, time);
}

// PromotionRefereeData::Read -- reads the data set with a number. The name is invented.
bool PromotionRefereeData::Read(Message *message, unsigned char id)
{
    return RootDO::Read(message, id);
}

} // namespace Quazal
