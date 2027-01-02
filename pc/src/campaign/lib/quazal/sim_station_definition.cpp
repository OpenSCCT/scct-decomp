// sim_station_definition.cpp -- the class description of SimStation, from SimStationDDL.cpp
#include "sim_station_definition.h"

namespace Quazal {

// Handles the data set m_dsStateChecksum of SimStation. The name is invented.
class StateChecksumOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((StateChecksum *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((StateChecksum *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsStationInfo of SimStation. The name is invented.
class SimStationInfoOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SimStationInfo *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SimStationInfo *)dataSet)->Read(message);
    }
};

// SimStationClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *SimStationClass::Create()
{
    return new (L"SimStationDDL.cpp", 0xb) SimStation;
}

// SimStationClass::Delete -- deletes an object of the class. The name is invented.
void SimStationClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// SimStationClass::GetName -- the name of the class. The name is invented.
const wchar_t *SimStationClass::GetName()
{
    return L"SimStation";
}

// SimStationClass::unk_slot_5 -- passes the call on to the object.
bool SimStationClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// SimStationClass::unk_slot_6 -- passes the call on to the object.
bool SimStationClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// SimStationClass::Trace -- has the object log its state. The name is invented.
void SimStationClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// SimStationClass::IsA -- whether the class is or derives from another one. The name is invented.
bool SimStationClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return SyncObjectClass::IsA(classId);
}

// SimStationClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool SimStationClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_dsStateChecksum") {
        return ((SimStationData *)object)->m_dsStateChecksum.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsStationInfo") {
        return ((SimStationData *)object)->m_dsStationInfo.Describe(member, text);
    }
    return SyncObjectClass::DescribeMember(object, dataSet, member, text);
}

// SimStationClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool SimStationClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return SyncObjectClass::DispatchMessage(object, method, message);
}

// SimStationClass::unk_slot_22 -- only passes the call on.
void SimStationClass::unk_slot_22(int a, int b, int c)
{
    SyncObjectClass::unk_slot_22(a, b, c);
}

// SimStationData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *SimStationData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(SimStationClass::s_id, flags);
}

// SimStationData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *SimStationData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(SimStationClass::s_id, handle);
}

// SimStationData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *SimStationData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(SimStationClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// SimStationData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle SimStationData::GetNewHandle()
{
    return GetDOClass(SimStationClass::s_id)->GetNewHandle();
}

// SimStationData::unk_nothing -- does nothing.
void SimStationData::unk_nothing()
{
}

// SimStationData::OnOperation -- asks an operation about each data set. The name is invented.
void SimStationData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(2)) {
            m_dsStateChecksum.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(2)) {
            m_dsStateChecksum.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(3)) {
            m_dsStationInfo.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(3)) {
            m_dsStationInfo.AfterOperation(operation);
        }
    }
    SyncObject::OnOperation(operation, phase);
}

// SimStationData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool SimStationData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_dsStateChecksum.Forget(context);
    }
    if (dataSet == &m_dsStateChecksum) {
        return m_dsStateChecksum.Forget(context);
    }
    if (dataSet == 0) {
        m_dsStationInfo.Forget(context);
    }
    if (dataSet == &m_dsStationInfo) {
        return m_dsStationInfo.Forget(context);
    }
    return SyncObject::Forget(dataSet, context);
}

// SimStationData::CallQueueSteps -- calls the method on the master. Its text gives the name.
bool SimStationData::CallQueueSteps(RMCContext *context, const unsigned int &station,
    const unsigned int &first, const unsigned int &last, const Buffer &steps)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("QueueSteps"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << station;
    *parameters << first;
    *parameters << last;
    *parameters << steps.GetSize();
    parameters->Append(steps.GetData(), steps.GetSize());
    return context->Call();
}

// SimStationData::DispatchQueueSteps -- answers a call of the method. Its text gives the name.
void SimStationData::DispatchQueueSteps(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    unsigned int station;
    *parameters >> station;
    unsigned int first;
    *parameters >> first;
    unsigned int last;
    *parameters >> last;
    Buffer steps(0x400);
    unsigned int size;
    *parameters >> size;
    unsigned char *data = parameters->GetBuffer()->GetData() + parameters->GetPosition();
    steps.Append(data, size, (unsigned int)-1);
    parameters->Skip(size);
    QueueSteps(station, first, last, steps);
    operation->MakeReply();
}

// SimStationData::ReadQueueSteps -- takes the results from the answer. Its text gives the name.
void SimStationData::ReadQueueSteps(RMCContext *context)
{
    context->GetReply();
}

// SimStationClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool SimStationClass::DispatchCall(CallMethodOperation *operation)
{
    if (operation->GetMethod() == m_queueSteps) {
        ((SimStationData *)operation->GetTarget())->DispatchQueueSteps(operation);
        return true;
    }
    return SyncObjectClass::DispatchCall(operation);
}

// SimStationClass::DispatchResult -- takes the answer to a call. The name is invented.
bool SimStationClass::DispatchResult(RMCContext *context)
{
    if (context->GetMethod() == m_queueSteps) {
        SimStationData::ReadQueueSteps(context);
        return true;
    }
    return SyncObjectClass::DispatchResult(context);
}

// SimStationData::SimStationData -- notes the class of the object. The name is invented.
SimStationData::SimStationData()
{
    m_handle.SetClass(SimStationClass::s_id);
}

// SimStationClass::SimStationClass -- numbers the methods that can be called. The name is invented.
SimStationClass::SimStationClass(unsigned int id) : DOClassOf<SimStationData, SyncObjectClass>(id)
{
    m_queueSteps = MethodIDGenerator::AddMethod("QueueSteps");
}

// SimStationClass::Register -- makes the description of the class under a number. The name is
// invented.
void SimStationClass::Register(unsigned int id)
{
    s_id = id;
    SimStationClass *description = new (L"SimStationDDL.cpp", 0x3b) SimStationClass(id);
    description->DOClass::Register();
}

// SimStationClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void SimStationClass::AddDataSets(int remove)
{
    SyncObjectClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(2);
        GetDataSet(2)->SetOperations(new (L"SimStationDDL.cpp", 0x1a) StateChecksumOperations);
        AddDataSet(3);
        GetDataSet(3)->SetOperations(new (L"SimStationDDL.cpp", 0x1b) SimStationInfoOperations);
    }
}

// SimStationData::WriteDataSets -- writes every data set. The name is invented.
void SimStationData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(2)->WriteChecked(this, &m_dsStateChecksum, 2, context, message);
    GetClass()->GetDataSet(3)->WriteChecked(this, &m_dsStationInfo, 3, context, message);
    SyncObject::WriteDataSets(message, context);
}

// SimStationData::ReadDataSets -- reads every data set. The name is invented.
void SimStationData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(2)->ReadChecked(this, &m_dsStateChecksum, 2, message);
    GetClass()->GetDataSet(3)->ReadChecked(this, &m_dsStationInfo, 3, message);
    SyncObject::ReadDataSets(message);
}

// SimStationData::Update -- sends one data set or all of them. The name is invented.
bool SimStationData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_dsStateChecksum) {
        GetClass()->GetDataSet(2)->Update(this, &m_dsStateChecksum, 2, time);
        if (dataSet == &m_dsStateChecksum) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsStationInfo) {
        GetClass()->GetDataSet(3)->Update(this, &m_dsStationInfo, 3, time);
        if (dataSet == &m_dsStationInfo) {
            return true;
        }
    }
    return SyncObject::Update(dataSet, time);
}

// SimStationData::Read -- reads the data set with a number. The name is invented.
bool SimStationData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 2:
        GetClass()->GetDataSet(2)->Read(this, &m_dsStateChecksum, 2, message);
        return true;
    case 3:
        GetClass()->GetDataSet(3)->Read(this, &m_dsStationInfo, 3, message);
        return true;
    }
    return SyncObject::Read(message, id);
}

} // namespace Quazal
