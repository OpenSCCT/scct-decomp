// player_input_definition.cpp -- the class description of PlayerInput, from
// \\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp
#include "player_input_definition.h"

namespace Quazal {

// Handles the data set m_controllerInput of PlayerInput. The name is invented.
class ControllerInputOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((ControllerInput *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((ControllerInput *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsAxis of PlayerInput. The name is invented.
class AxisInputOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((AxisInput *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((AxisInput *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsKeyInputQueues of PlayerInput. The name is invented.
class KeyInputQueuesOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((KeyInputQueues *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((KeyInputQueues *)dataSet)->Read(message);
    }
};

// Handles the data set m_misc of PlayerInput. The name is invented.
class MiscInputOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((MiscInput *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((MiscInput *)dataSet)->Read(message);
    }
};

// Handles the data set m_soundEvents of PlayerInput. The name is invented.
class SoundEventsOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SoundEvents *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SoundEvents *)dataSet)->Read(message);
    }
};

// Handles the data set m_soundInput of PlayerInput. The name is invented.
class SoundInputOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return true; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SoundInput *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SoundInput *)dataSet)->Read(message);
    }
};

// PlayerInputClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *PlayerInputClass::Create()
{
    return new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0xb) PlayerInput;
}

// PlayerInputClass::Delete -- deletes an object of the class. The name is invented.
void PlayerInputClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// PlayerInputClass::GetName -- the name of the class. The name is invented.
const wchar_t *PlayerInputClass::GetName()
{
    return L"PlayerInput";
}

// PlayerInputClass::unk_slot_5 -- passes the call on to the object.
bool PlayerInputClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// PlayerInputClass::unk_slot_6 -- passes the call on to the object.
bool PlayerInputClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// PlayerInputClass::Trace -- has the object log its state. The name is invented.
void PlayerInputClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// PlayerInputClass::IsA -- whether the class is or derives from another one. The name is invented.
bool PlayerInputClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return SyncObjectClass::IsA(classId);
}

// PlayerInputClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool PlayerInputClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet,
    NameQuery *member, String *text)
{
    if (dataSet->GetName() == L"m_controllerInput") {
        return ((PlayerInputData *)object)->m_controllerInput.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsAxis") {
        return ((PlayerInputData *)object)->m_dsAxis.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsKeyInputQueues") {
        return ((PlayerInputData *)object)->m_dsKeyInputQueues.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_misc") {
        return ((PlayerInputData *)object)->m_misc.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_soundEvents") {
        return ((PlayerInputData *)object)->m_soundEvents.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_soundInput") {
        return ((PlayerInputData *)object)->m_soundInput.Describe(member, text);
    }
    return SyncObjectClass::DescribeMember(object, dataSet, member, text);
}

// PlayerInputClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool PlayerInputClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return SyncObjectClass::DispatchMessage(object, method, message);
}

// PlayerInputClass::unk_slot_22 -- only passes the call on.
void PlayerInputClass::unk_slot_22(int a, int b, int c)
{
    SyncObjectClass::unk_slot_22(a, b, c);
}

// PlayerInputData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *PlayerInputData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(PlayerInputClass::s_id, flags);
}

// PlayerInputData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *PlayerInputData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(PlayerInputClass::s_id, handle);
}

// PlayerInputData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *PlayerInputData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(PlayerInputClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// PlayerInputData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle PlayerInputData::GetNewHandle()
{
    return GetDOClass(PlayerInputClass::s_id)->GetNewHandle();
}

// PlayerInputData::unk_nothing -- does nothing.
void PlayerInputData::unk_nothing()
{
}

// PlayerInputData::OnOperation -- asks an operation about each data set. The name is invented.
void PlayerInputData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(2)) {
            m_controllerInput.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(2)) {
            m_controllerInput.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(3)) {
            m_dsAxis.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(3)) {
            m_dsAxis.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(4)) {
            m_dsKeyInputQueues.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(4)) {
            m_dsKeyInputQueues.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(5)) {
            m_misc.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(5)) {
            m_misc.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(6)) {
            m_soundEvents.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(6)) {
            m_soundEvents.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(7)) {
            m_soundInput.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(7)) {
            m_soundInput.AfterOperation(operation);
        }
    }
    SyncObject::OnOperation(operation, phase);
}

// PlayerInputData::Forget -- makes one data set or all of them forget a context. The name is
// invented.
bool PlayerInputData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_controllerInput.Forget(context);
    }
    if (dataSet == &m_controllerInput) {
        return m_controllerInput.Forget(context);
    }
    if (dataSet == 0) {
        m_dsAxis.Forget(context);
    }
    if (dataSet == &m_dsAxis) {
        return m_dsAxis.Forget(context);
    }
    if (dataSet == 0) {
        m_dsKeyInputQueues.Forget(context);
    }
    if (dataSet == &m_dsKeyInputQueues) {
        return m_dsKeyInputQueues.Forget(context);
    }
    if (dataSet == 0) {
        m_misc.Forget(context);
    }
    if (dataSet == &m_misc) {
        return m_misc.Forget(context);
    }
    if (dataSet == 0) {
        m_soundEvents.Forget(context);
    }
    if (dataSet == &m_soundEvents) {
        return m_soundEvents.Forget(context);
    }
    if (dataSet == 0) {
        m_soundInput.Forget(context);
    }
    if (dataSet == &m_soundInput) {
        return m_soundInput.Forget(context);
    }
    return SyncObject::Forget(dataSet, context);
}

// PlayerInputClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool PlayerInputClass::DispatchCall(CallMethodOperation *operation)
{
    return SyncObjectClass::DispatchCall(operation);
}

// PlayerInputClass::DispatchResult -- takes the answer to a call. The name is invented.
bool PlayerInputClass::DispatchResult(RMCContext *context)
{
    return SyncObjectClass::DispatchResult(context);
}

// PlayerInputData::PlayerInputData -- notes the class of the object. The name is invented.
PlayerInputData::PlayerInputData()
{
    m_handle.SetClass(PlayerInputClass::s_id);
}

// PlayerInputClass::Register -- makes the description of the class under a number. The name is
// invented.
void PlayerInputClass::Register(unsigned int id)
{
    s_id = id;
    PlayerInputClass *description = new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0x44) PlayerInputClass(id);
    description->DOClass::Register();
}

// PlayerInputClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void PlayerInputClass::AddDataSets(int remove)
{
    SyncObjectClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(2);
        GetDataSet(2)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0x19) ControllerInputOperations);
        AddDataSet(3);
        GetDataSet(3)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0x1a) AxisInputOperations);
        AddDataSet(4);
        GetDataSet(4)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0x1b) KeyInputQueuesOperations);
        AddDataSet(5);
        GetDataSet(5)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0x1c) MiscInputOperations);
        AddDataSet(6);
        GetDataSet(6)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0x1d) SoundEventsOperations);
        AddDataSet(7);
        GetDataSet(7)->SetOperations(new (L"\\build\\splintercellx-pc\\patch\\SplinterCell2\\Engine\\NetZ\\PlayerInputDDL.cpp", 0x1e) SoundInputOperations);
    }
}

// PlayerInputData::WriteDataSets -- writes every data set. The name is invented.
void PlayerInputData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(2)->WriteChecked(this, &m_controllerInput, 2, context, message);
    GetClass()->GetDataSet(3)->WriteChecked(this, &m_dsAxis, 3, context, message);
    GetClass()->GetDataSet(4)->WriteChecked(this, &m_dsKeyInputQueues, 4, context, message);
    GetClass()->GetDataSet(5)->WriteChecked(this, &m_misc, 5, context, message);
    GetClass()->GetDataSet(6)->WriteChecked(this, &m_soundEvents, 6, context, message);
    GetClass()->GetDataSet(7)->WriteChecked(this, &m_soundInput, 7, context, message);
    SyncObject::WriteDataSets(message, context);
}

// PlayerInputData::ReadDataSets -- reads every data set. The name is invented.
void PlayerInputData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(2)->ReadChecked(this, &m_controllerInput, 2, message);
    GetClass()->GetDataSet(3)->ReadChecked(this, &m_dsAxis, 3, message);
    GetClass()->GetDataSet(4)->ReadChecked(this, &m_dsKeyInputQueues, 4, message);
    GetClass()->GetDataSet(5)->ReadChecked(this, &m_misc, 5, message);
    GetClass()->GetDataSet(6)->ReadChecked(this, &m_soundEvents, 6, message);
    GetClass()->GetDataSet(7)->ReadChecked(this, &m_soundInput, 7, message);
    SyncObject::ReadDataSets(message);
}

// PlayerInputData::Update -- sends one data set or all of them. The name is invented.
bool PlayerInputData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_controllerInput) {
        GetClass()->GetDataSet(2)->Update(this, &m_controllerInput, 2, time);
        if (dataSet == &m_controllerInput) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsAxis) {
        GetClass()->GetDataSet(3)->Update(this, &m_dsAxis, 3, time);
        if (dataSet == &m_dsAxis) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsKeyInputQueues) {
        GetClass()->GetDataSet(4)->Update(this, &m_dsKeyInputQueues, 4, time);
        if (dataSet == &m_dsKeyInputQueues) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_misc) {
        GetClass()->GetDataSet(5)->Update(this, &m_misc, 5, time);
        if (dataSet == &m_misc) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_soundEvents) {
        GetClass()->GetDataSet(6)->Update(this, &m_soundEvents, 6, time);
        if (dataSet == &m_soundEvents) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_soundInput) {
        GetClass()->GetDataSet(7)->Update(this, &m_soundInput, 7, time);
        if (dataSet == &m_soundInput) {
            return true;
        }
    }
    return SyncObject::Update(dataSet, time);
}

// PlayerInputData::Read -- reads the data set with a number. The name is invented.
bool PlayerInputData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 2:
        GetClass()->GetDataSet(2)->Read(this, &m_controllerInput, 2, message);
        return true;
    case 3:
        GetClass()->GetDataSet(3)->Read(this, &m_dsAxis, 3, message);
        return true;
    case 4:
        GetClass()->GetDataSet(4)->Read(this, &m_dsKeyInputQueues, 4, message);
        return true;
    case 5:
        GetClass()->GetDataSet(5)->Read(this, &m_misc, 5, message);
        return true;
    case 6:
        GetClass()->GetDataSet(6)->Read(this, &m_soundEvents, 6, message);
        return true;
    case 7:
        GetClass()->GetDataSet(7)->Read(this, &m_soundInput, 7, message);
        return true;
    }
    return SyncObject::Read(message, id);
}

} // namespace Quazal
