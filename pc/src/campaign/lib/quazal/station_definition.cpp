// station_definition.cpp -- the class description of Station, from StationDDL.cpp
#include "station_definition.h"

namespace Quazal {

// Handles the data set m_dsConnectionInfo of Station. The name is invented.
class StationConnectionInfoOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((StationConnectionInfo *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((StationConnectionInfo *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsIdentification of Station. The name is invented.
class StationIdentificationOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((StationIdentification *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((StationIdentification *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsInfo of Station. The name is invented.
class StationInfoOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((StationInfo *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((StationInfo *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsStationState of Station. The name is invented.
class StationStateOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((StationState *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((StationState *)dataSet)->Read(message);
    }
};

// StationClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *StationClass::Create()
{
    return new (L"StationDDL.cpp", 0xb) Station;
}

// StationClass::Delete -- deletes an object of the class. The name is invented.
void StationClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// StationClass::GetName -- the name of the class. The name is invented.
const wchar_t *StationClass::GetName()
{
    return L"Station";
}

// StationClass::unk_slot_5 -- passes the call on to the object.
bool StationClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// StationClass::unk_slot_6 -- passes the call on to the object.
bool StationClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// StationClass::Trace -- has the object log its state. The name is invented.
void StationClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// StationClass::IsA -- whether the class is or derives from another one. The name is invented.
bool StationClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// StationClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool StationClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member,
    String *text)
{
    if (dataSet->GetName() == L"m_dsConnectionInfo") {
        return ((StationData *)object)->m_dsConnectionInfo.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsIdentification") {
        return ((StationData *)object)->m_dsIdentification.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsInfo") {
        return ((StationData *)object)->m_dsInfo.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsStationState") {
        return ((StationData *)object)->m_dsStationState.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// StationClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool StationClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// StationClass::unk_slot_22 -- only passes the call on.
void StationClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// StationData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *StationData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(StationClass::s_id, flags);
}

// StationData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *StationData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(StationClass::s_id, handle);
}

// StationData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *StationData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(StationClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// StationData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle StationData::GetNewHandle()
{
    return GetDOClass(StationClass::s_id)->GetNewHandle();
}

// StationData::unk_nothing -- does nothing.
void StationData::unk_nothing()
{
}

// StationData::OnOperation -- asks an operation about each data set. The name is invented.
void StationData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(1)) {
            m_dsConnectionInfo.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(1)) {
            m_dsConnectionInfo.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(2)) {
            m_dsIdentification.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(2)) {
            m_dsIdentification.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(3)) {
            m_dsInfo.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(3)) {
            m_dsInfo.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(4)) {
            m_dsStationState.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(4)) {
            m_dsStationState.AfterOperation(operation);
        }
    }
    RootDO::OnOperation(operation, phase);
}

// StationData::Forget -- makes one data set or all of them forget a context. The name is invented.
bool StationData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_dsConnectionInfo.Forget(context);
    }
    if (dataSet == &m_dsConnectionInfo) {
        return m_dsConnectionInfo.Forget(context);
    }
    if (dataSet == 0) {
        m_dsIdentification.Forget(context);
    }
    if (dataSet == &m_dsIdentification) {
        return m_dsIdentification.Forget(context);
    }
    if (dataSet == 0) {
        m_dsInfo.Forget(context);
    }
    if (dataSet == &m_dsInfo) {
        return m_dsInfo.Forget(context);
    }
    if (dataSet == 0) {
        m_dsStationState.Forget(context);
    }
    if (dataSet == &m_dsStationState) {
        return m_dsStationState.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// StationClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool StationClass::DispatchCall(CallMethodOperation *operation)
{
    return RootDOClass::DispatchCall(operation);
}

// StationClass::DispatchResult -- takes the answer to a call. The name is invented.
bool StationClass::DispatchResult(RMCContext *context)
{
    return RootDOClass::DispatchResult(context);
}

// StationData::StationData -- notes the class of the object. The name is invented.
StationData::StationData()
{
    m_handle.SetClass(StationClass::s_id);
}

// StationClass::Register -- makes the description of the class under a number. The name is
// invented.
void StationClass::Register(unsigned int id)
{
    s_id = id;
    StationClass *description = new (L"StationDDL.cpp", 0x3f) StationClass(id);
    description->DOClass::Register();
}

// StationClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void StationClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"StationDDL.cpp", 0x19) StationConnectionInfoOperations);
        AddDataSet(2);
        GetDataSet(2)->SetOperations(new (L"StationDDL.cpp", 0x1a) StationIdentificationOperations);
        GetDataSet(2)->AddUpdateFilter(new (L"StationDDL.cpp", 0x1b) ConstantDataSetFilter);
        AddDataSet(3);
        GetDataSet(3)->SetOperations(new (L"StationDDL.cpp", 0x1c) StationInfoOperations);
        AddDataSet(4);
        GetDataSet(4)->SetOperations(new (L"StationDDL.cpp", 0x1d) StationStateOperations);
    }
}

// StationData::WriteDataSets -- writes every data set. The name is invented.
void StationData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_dsConnectionInfo, 1, context, message);
    GetClass()->GetDataSet(2)->WriteChecked(this, &m_dsIdentification, 2, context, message);
    GetClass()->GetDataSet(3)->WriteChecked(this, &m_dsInfo, 3, context, message);
    GetClass()->GetDataSet(4)->WriteChecked(this, &m_dsStationState, 4, context, message);
    RootDO::WriteDataSets(message, context);
}

// StationData::ReadDataSets -- reads every data set. The name is invented.
void StationData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_dsConnectionInfo, 1, message);
    GetClass()->GetDataSet(2)->ReadChecked(this, &m_dsIdentification, 2, message);
    GetClass()->GetDataSet(3)->ReadChecked(this, &m_dsInfo, 3, message);
    GetClass()->GetDataSet(4)->ReadChecked(this, &m_dsStationState, 4, message);
    RootDO::ReadDataSets(message);
}

// StationData::Update -- sends one data set or all of them. The name is invented.
bool StationData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_dsConnectionInfo) {
        GetClass()->GetDataSet(1)->Update(this, &m_dsConnectionInfo, 1, time);
        if (dataSet == &m_dsConnectionInfo) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsIdentification) {
        GetClass()->GetDataSet(2)->Update(this, &m_dsIdentification, 2, time);
        if (dataSet == &m_dsIdentification) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsInfo) {
        GetClass()->GetDataSet(3)->Update(this, &m_dsInfo, 3, time);
        if (dataSet == &m_dsInfo) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsStationState) {
        GetClass()->GetDataSet(4)->Update(this, &m_dsStationState, 4, time);
        if (dataSet == &m_dsStationState) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// StationData::Read -- reads the data set with a number. The name is invented.
bool StationData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_dsConnectionInfo, 1, message);
        return true;
    case 2:
        GetClass()->GetDataSet(2)->Read(this, &m_dsIdentification, 2, message);
        return true;
    case 3:
        GetClass()->GetDataSet(3)->Read(this, &m_dsInfo, 3, message);
        return true;
    case 4:
        GetClass()->GetDataSet(4)->Read(this, &m_dsStationState, 4, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
