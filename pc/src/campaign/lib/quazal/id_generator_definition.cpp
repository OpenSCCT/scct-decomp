// id_generator_definition.cpp -- the class description of IDGenerator, from IDGeneratorDDL.cpp
#include "id_generator.h"

namespace Quazal {

// Handles the data set m_rngMaster of IDGenerator. The name is invented.
class RngMasterOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time, Message *message, bool complete)
    {
        ((IDRange *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        IDRange *range = (IDRange *)dataSet;
        *message >> range->m_uiFirst;
        *message >> range->m_uiLast;
    }
};

// IDGeneratorClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *IDGeneratorClass::Create()
{
    return new (L"IDGeneratorDDL.cpp", 0xb) IDGenerator;
}

// IDGeneratorClass::Delete -- deletes an object of the class. The name is invented.
void IDGeneratorClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// IDGeneratorClass::GetName -- the name of the class. The name is invented.
const wchar_t *IDGeneratorClass::GetName()
{
    return L"IDGenerator";
}

// IDGeneratorClass::unk_slot_5 -- passes the call on to the object.
bool IDGeneratorClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// IDGeneratorClass::unk_slot_6 -- passes the call on to the object.
bool IDGeneratorClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// IDGeneratorClass::Trace -- has the object log its state. The name is invented.
void IDGeneratorClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// IDGeneratorClass::IsA -- whether the class is or derives from another one. The name is invented.
bool IDGeneratorClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// IDGeneratorClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool IDGeneratorClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_rngMaster") {
        return ((IDGeneratorData *)object)->m_rngMaster.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// IDGeneratorClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool IDGeneratorClass::DispatchMessage(DuplicatedObject *object, unsigned short method, Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// IDGeneratorClass::unk_slot_22 -- only passes the call on.
void IDGeneratorClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// IDGeneratorData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *IDGeneratorData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(IDGeneratorClass::s_id, flags);
}

// IDGeneratorData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *IDGeneratorData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(IDGeneratorClass::s_id, handle);
}

// IDGeneratorData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *IDGeneratorData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(IDGeneratorClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// IDGeneratorData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle IDGeneratorData::GetNewHandle()
{
    return GetDOClass(IDGeneratorClass::s_id)->GetNewHandle();
}

// IDGeneratorData::unk_10dd2b00 -- does nothing.
void IDGeneratorData::unk_10dd2b00()
{
}

// IDGeneratorData::OnOperation -- asks an operation about each data set. The name is invented.
void IDGeneratorData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        operation->Concerns(1);
    } else if (phase == Operation::AFTER) {
        operation->Concerns(1);
    }
    RootDO::OnOperation(operation, phase);
}

// IDGeneratorData::Forget -- makes one data set or all of them forget a context. The name is invented.
bool IDGeneratorData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_rngMaster.Forget(context);
    }
    if (dataSet == &m_rngMaster) {
        return m_rngMaster.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// IDGeneratorData::CallRequestIDRangeFromMaster -- calls the method on the master. Its text gives the name.
bool IDGeneratorData::CallRequestIDRangeFromMaster(RMCContext *context, const unsigned int &count,
    unsigned int *first, unsigned int *last)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("RequestIDRangeFromMaster"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << count;
    if (context != 0) {
        context->AddResult(first);
        context->AddResult(last);
    }
    return context->Call();
}

// IDGeneratorData::DispatchRequestIDRangeFromMaster -- answers a call of the method. Its text gives the name.
void IDGeneratorData::DispatchRequestIDRangeFromMaster(CallMethodOperation *operation)
{
    unsigned int count;
    unsigned int first;
    unsigned int last;
    Message *parameters = operation->GetParameters();
    *parameters >> count;
    RequestIDRangeFromMaster(count, &first, &last);
    Message *reply = operation->MakeReply();
    *reply << first;
    *reply << last;
}

// IDGeneratorData::ReadRequestIDRangeFromMaster -- takes the results from the answer. Its text gives the name.
void IDGeneratorData::ReadRequestIDRangeFromMaster(RMCContext *context)
{
    Message *reply = context->GetReply();
    unsigned int unused;
    unsigned int *first = (unsigned int *)context->GetResult(0);
    if (first != 0) {
        *reply >> *first;
    } else {
        *reply >> unused;
    }
    unsigned int *last = (unsigned int *)context->GetResult(1);
    if (last != 0) {
        *reply >> *last;
    } else {
        *reply >> unused;
    }
}

// IDGeneratorClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool IDGeneratorClass::DispatchCall(CallMethodOperation *operation)
{
    if (operation->GetMethod() == m_requestIDRangeFromMaster) {
        ((IDGeneratorData *)operation->GetTarget())->DispatchRequestIDRangeFromMaster(operation);
        return true;
    }
    return RootDOClass::DispatchCall(operation);
}

// IDGeneratorClass::DispatchResult -- takes the answer to a call. The name is invented.
bool IDGeneratorClass::DispatchResult(RMCContext *context)
{
    if (context->GetMethod() == m_requestIDRangeFromMaster) {
        IDGeneratorData::ReadRequestIDRangeFromMaster(context);
        return true;
    }
    return RootDOClass::DispatchResult(context);
}

// IDGeneratorData::IDGeneratorData -- notes the class of the object. The name is invented.
IDGeneratorData::IDGeneratorData()
{
    m_handle.SetClass(IDGeneratorClass::s_id);
}

// IDGeneratorClass::IDGeneratorClass -- numbers the method that can be called. The name is invented.
IDGeneratorClass::IDGeneratorClass(unsigned int id) : DOClassOf<IDGeneratorData, RootDOClass>(id)
{
    m_requestIDRangeFromMaster = MethodIDGenerator::AddMethod("RequestIDRangeFromMaster");
}

// IDGeneratorClass::Register -- makes the description of the class under a number. The name is invented.
void IDGeneratorClass::Register(unsigned int id)
{
    s_id = id;
    IDGeneratorClass *description = new (L"IDGeneratorDDL.cpp", 0x39) IDGeneratorClass(id);
    description->DOClass::Register();
}

// IDGeneratorClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void IDGeneratorClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"IDGeneratorDDL.cpp", 0x1b) RngMasterOperations);
    }
}

// IDGeneratorData::WriteDataSets -- writes every data set. The name is invented.
void IDGeneratorData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_rngMaster, 1, context, message);
    RootDO::WriteDataSets(message, context);
}

// IDGeneratorData::ReadDataSets -- reads every data set. The name is invented.
void IDGeneratorData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_rngMaster, 1, message);
    RootDO::ReadDataSets(message);
}

// IDGeneratorData::Update -- sends one data set or all of them. The name is invented.
bool IDGeneratorData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_rngMaster) {
        GetClass()->GetDataSet(1)->Update(this, &m_rngMaster, 1, time);
        if (dataSet == &m_rngMaster) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// IDGeneratorData::Read -- reads the data set with a number. The name is invented.
bool IDGeneratorData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_rngMaster, 1, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
