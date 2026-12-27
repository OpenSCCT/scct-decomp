// session_definition.cpp -- the class description of Session, from SessionDDL.cpp
#include "session_definition.h"

namespace Quazal {

// Handles the data set m_dsSessionDiscoveryDescription of Session. The name is invented.
class SessionDiscoveryDescriptionOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SessionDiscoveryDescription *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SessionDiscoveryDescription *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsSessionInfo of Session. The name is invented.
class SessionInfoOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SessionInfo *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SessionInfo *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsSessionState of Session. The name is invented.
class SessionStateOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((SessionState *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((SessionState *)dataSet)->Read(message);
    }
};

// Handles the data set m_dsUserDefinedState of Session. The name is invented.
class UserDefinedStateOperations : public DataSetOperations {
public:
    virtual bool IsBuffered() { return false; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }

    // Write -- appends the data set to a message. The name is invented.
    virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time,
        Message *message, bool complete)
    {
        ((UserDefinedState *)dataSet)->Write(message, time, complete);
    }

    // Read -- takes the data set from a message. The name is invented.
    virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool)
    {
        ((UserDefinedState *)dataSet)->Read(message);
    }
};

// SessionClass::Create -- makes an object of the class. The name is invented.
DuplicatedObject *SessionClass::Create()
{
    return new (L"SessionDDL.cpp", 0xb) Session;
}

// SessionClass::Delete -- deletes an object of the class. The name is invented.
void SessionClass::Delete(DuplicatedObject *object)
{
    delete object;
}

// SessionClass::GetName -- the name of the class. The name is invented.
const wchar_t *SessionClass::GetName()
{
    return L"Session";
}

// SessionClass::unk_slot_5 -- passes the call on to the object.
bool SessionClass::unk_slot_5(DuplicatedObject *object)
{
    return object->unk_slot_2();
}

// SessionClass::unk_slot_6 -- passes the call on to the object.
bool SessionClass::unk_slot_6(DuplicatedObject *object, int value)
{
    return object->unk_slot_3(value);
}

// SessionClass::Trace -- has the object log its state. The name is invented.
void SessionClass::Trace(DuplicatedObject *object, unsigned int flags)
{
    object->Trace(flags);
}

// SessionClass::IsA -- whether the class is or derives from another one. The name is invented.
bool SessionClass::IsA(unsigned int classId)
{
    if (s_id == classId) {
        return true;
    }
    return RootDOClass::IsA(classId);
}

// SessionClass::DescribeMember -- writes a member of a data set as text. The name is invented.
bool SessionClass::DescribeMember(DuplicatedObject *object, NameQuery *dataSet, NameQuery *member,
    String *text)
{
    if (dataSet->GetName() == L"m_dsSessionDiscoveryDescription") {
        return ((SessionData *)object)->m_dsSessionDiscoveryDescription.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsSessionInfo") {
        return ((SessionData *)object)->m_dsSessionInfo.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsSessionState") {
        return ((SessionData *)object)->m_dsSessionState.Describe(member, text);
    }
    if (dataSet->GetName() == L"m_dsUserDefinedState") {
        return ((SessionData *)object)->m_dsUserDefinedState.Describe(member, text);
    }
    return RootDOClass::DescribeMember(object, dataSet, member, text);
}

// SessionClass::DispatchMessage -- calls the method that a message names. The name is invented.
bool SessionClass::DispatchMessage(DuplicatedObject *object, unsigned short method,
    Message *message)
{
    return RootDOClass::DispatchMessage(object, method, message);
}

// SessionClass::unk_slot_22 -- only passes the call on.
void SessionClass::unk_slot_22(int a, int b, int c)
{
    RootDOClass::unk_slot_22(a, b, c);
}

// SessionData::Create -- makes a master of the class. The name is invented.
DuplicatedObject *SessionData::Create(unsigned int flags)
{
    return DuplicatedObject::Create(SessionClass::s_id, flags);
}

// SessionData::Create -- makes a master with a given number. The name is invented.
DuplicatedObject *SessionData::Create(DOHandle handle)
{
    return DuplicatedObject::Create(SessionClass::s_id, handle);
}

// SessionData::Create -- makes the copy that another station asked for. The name is invented.
DuplicatedObject *SessionData::Create(DORequest *request)
{
    if (!request->GetHandle().IsOfClass(SessionClass::s_id)) {
        SignalError(0, 0, 0xe0030007, 0);
        return 0;
    }
    return DuplicatedObject::Create(request);
}

// SessionData::GetNewHandle -- the number for a new object. The name is invented.
DOHandle SessionData::GetNewHandle()
{
    return GetDOClass(SessionClass::s_id)->GetNewHandle();
}

// SessionData::unk_nothing -- does nothing.
void SessionData::unk_nothing()
{
}

// SessionData::OnOperation -- asks an operation about each data set. The name is invented.
void SessionData::OnOperation(Operation *operation, int phase)
{
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(1)) {
            m_dsSessionDiscoveryDescription.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(1)) {
            m_dsSessionDiscoveryDescription.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(2)) {
            m_dsSessionInfo.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(2)) {
            m_dsSessionInfo.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(3)) {
            m_dsSessionState.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(3)) {
            m_dsSessionState.AfterOperation(operation);
        }
    }
    if (phase == Operation::BEFORE) {
        if (operation->Concerns(4)) {
            m_dsUserDefinedState.BeforeOperation(operation);
        }
    } else if (phase == Operation::AFTER) {
        if (operation->Concerns(4)) {
            m_dsUserDefinedState.AfterOperation(operation);
        }
    }
    RootDO::OnOperation(operation, phase);
}

// SessionData::Forget -- makes one data set or all of them forget a context. The name is invented.
bool SessionData::Forget(DataSet *dataSet, void *context)
{
    if (dataSet == 0) {
        m_dsSessionDiscoveryDescription.Forget(context);
    }
    if (dataSet == &m_dsSessionDiscoveryDescription) {
        return m_dsSessionDiscoveryDescription.Forget(context);
    }
    if (dataSet == 0) {
        m_dsSessionInfo.Forget(context);
    }
    if (dataSet == &m_dsSessionInfo) {
        return m_dsSessionInfo.Forget(context);
    }
    if (dataSet == 0) {
        m_dsSessionState.Forget(context);
    }
    if (dataSet == &m_dsSessionState) {
        return m_dsSessionState.Forget(context);
    }
    if (dataSet == 0) {
        m_dsUserDefinedState.Forget(context);
    }
    if (dataSet == &m_dsUserDefinedState) {
        return m_dsUserDefinedState.Forget(context);
    }
    return RootDO::Forget(dataSet, context);
}

// SessionData::CallRetrieveURLs -- calls the method on the master. Its text gives the name.
bool SessionData::CallRetrieveURLs(RMCContext *context, const DOHandle &station,
    List<StationURL> *urls)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("RetrieveURLs"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    *parameters << station.GetValue();
    if (context != 0) {
        context->AddResult(urls);
    }
    return context->Call();
}

// SessionData::DispatchRetrieveURLs -- answers a call of the method. Its text gives the name.
void SessionData::DispatchRetrieveURLs(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    DOHandle station;
    *parameters >> station;
    List<StationURL> urls;
    RetrieveURLs(station, &urls);
    Message *reply = operation->MakeReply();
    *reply << (unsigned int)urls.size();
    List<StationURL>::iterator url = urls.begin();
    List<StationURL>::iterator end = urls.end();
    while (url != end) {
        *reply << *url;
        ++url;
    }
}

// SessionData::ReadRetrieveURLs -- takes the results from the answer. Its text gives the name.
void SessionData::ReadRetrieveURLs(RMCContext *context)
{
    Message *reply = context->GetReply();
    List<StationURL> *urls = (List<StationURL> *)context->GetResult(0);
    if (urls != 0) {
        *reply >> *urls;
    } else {
        List<StationURL> unused;
        *reply >> unused;
    }
}

// SessionData::CallSynchronizeTermination -- calls the method on the master. Its text gives the
// name.
bool SessionData::CallSynchronizeTermination(RMCContext *context, bool *allowed,
    const DOHandle &station)
{
    if (!context->Begin(GetHandle(), MethodIDGenerator::GetID("SynchronizeTermination"))) {
        return false;
    }
    Message *parameters = context->GetMessage();
    if (context != 0) {
        context->AddResult(allowed);
    }
    *parameters << station.GetValue();
    return context->Call();
}

// SessionData::DispatchSynchronizeTermination -- answers a call of the method. Its text gives the
// name.
void SessionData::DispatchSynchronizeTermination(CallMethodOperation *operation)
{
    Message *parameters = operation->GetParameters();
    DOHandle station;
    *parameters >> station;
    bool allowed = SynchronizeTermination(station);
    Message *reply = operation->MakeReply();
    *reply << allowed;
}

// SessionData::ReadSynchronizeTermination -- takes the results from the answer. Its text gives the
// name.
void SessionData::ReadSynchronizeTermination(RMCContext *context)
{
    Message *reply = context->GetReply();
    bool *allowed = (bool *)context->GetResult(0);
    if (allowed != 0) {
        *reply >> *allowed;
    } else {
        bool unused;
        *reply >> unused;
    }
}

// SessionClass::DispatchCall -- calls the method that has been asked for. The name is invented.
bool SessionClass::DispatchCall(CallMethodOperation *operation)
{
    if (operation->GetMethod() == m_retrieveURLs) {
        ((SessionData *)operation->GetTarget())->DispatchRetrieveURLs(operation);
        return true;
    }
    if (operation->GetMethod() == m_synchronizeTermination) {
        ((SessionData *)operation->GetTarget())->DispatchSynchronizeTermination(operation);
        return true;
    }
    return RootDOClass::DispatchCall(operation);
}

// SessionClass::DispatchResult -- takes the answer to a call. The name is invented.
bool SessionClass::DispatchResult(RMCContext *context)
{
    if (context->GetMethod() == m_retrieveURLs) {
        SessionData::ReadRetrieveURLs(context);
        return true;
    }
    if (context->GetMethod() == m_synchronizeTermination) {
        SessionData::ReadSynchronizeTermination(context);
        return true;
    }
    return RootDOClass::DispatchResult(context);
}

// SessionData::SessionData -- notes the class of the object. The name is invented.
SessionData::SessionData()
{
    m_handle.SetClass(SessionClass::s_id);
}

// SessionClass::SessionClass -- numbers the methods that can be called. The name is invented.
SessionClass::SessionClass(unsigned int id) : DOClassOf<SessionData, RootDOClass>(id)
{
    m_retrieveURLs = MethodIDGenerator::AddMethod("RetrieveURLs");
    m_synchronizeTermination = MethodIDGenerator::AddMethod("SynchronizeTermination");
}

// SessionClass::Register -- makes the description of the class under a number. The name is
// invented.
void SessionClass::Register(unsigned int id)
{
    s_id = id;
    SessionClass *description = new (L"SessionDDL.cpp", 0x45) SessionClass(id);
    description->DOClass::Register();
}

// SessionClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void SessionClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"SessionDDL.cpp",
            0x1c) SessionDiscoveryDescriptionOperations);
        AddDataSet(2);
        GetDataSet(2)->SetOperations(new (L"SessionDDL.cpp", 0x1d) SessionInfoOperations);
        AddDataSet(3);
        GetDataSet(3)->SetOperations(new (L"SessionDDL.cpp", 0x1e) SessionStateOperations);
        AddDataSet(4);
        GetDataSet(4)->SetOperations(new (L"SessionDDL.cpp", 0x1f) UserDefinedStateOperations);
    }
}

// SessionData::WriteDataSets -- writes every data set. The name is invented.
void SessionData::WriteDataSets(Message *message, void *context)
{
    GetClass()->GetDataSet(1)->WriteChecked(this, &m_dsSessionDiscoveryDescription, 1, context,
        message);
    GetClass()->GetDataSet(2)->WriteChecked(this, &m_dsSessionInfo, 2, context, message);
    GetClass()->GetDataSet(3)->WriteChecked(this, &m_dsSessionState, 3, context, message);
    GetClass()->GetDataSet(4)->WriteChecked(this, &m_dsUserDefinedState, 4, context, message);
    RootDO::WriteDataSets(message, context);
}

// SessionData::ReadDataSets -- reads every data set. The name is invented.
void SessionData::ReadDataSets(Message *message)
{
    GetClass()->GetDataSet(1)->ReadChecked(this, &m_dsSessionDiscoveryDescription, 1, message);
    GetClass()->GetDataSet(2)->ReadChecked(this, &m_dsSessionInfo, 2, message);
    GetClass()->GetDataSet(3)->ReadChecked(this, &m_dsSessionState, 3, message);
    GetClass()->GetDataSet(4)->ReadChecked(this, &m_dsUserDefinedState, 4, message);
    RootDO::ReadDataSets(message);
}

// SessionData::Update -- sends one data set or all of them. The name is invented.
bool SessionData::Update(DataSet *dataSet, const unsigned __int64 &time)
{
    if (dataSet == 0 || dataSet == &m_dsSessionDiscoveryDescription) {
        GetClass()->GetDataSet(1)->Update(this, &m_dsSessionDiscoveryDescription, 1, time);
        if (dataSet == &m_dsSessionDiscoveryDescription) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsSessionInfo) {
        GetClass()->GetDataSet(2)->Update(this, &m_dsSessionInfo, 2, time);
        if (dataSet == &m_dsSessionInfo) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsSessionState) {
        GetClass()->GetDataSet(3)->Update(this, &m_dsSessionState, 3, time);
        if (dataSet == &m_dsSessionState) {
            return true;
        }
    }
    if (dataSet == 0 || dataSet == &m_dsUserDefinedState) {
        GetClass()->GetDataSet(4)->Update(this, &m_dsUserDefinedState, 4, time);
        if (dataSet == &m_dsUserDefinedState) {
            return true;
        }
    }
    return RootDO::Update(dataSet, time);
}

// SessionData::Read -- reads the data set with a number. The name is invented.
bool SessionData::Read(Message *message, unsigned char id)
{
    switch (id) {
    case 1:
        GetClass()->GetDataSet(1)->Read(this, &m_dsSessionDiscoveryDescription, 1, message);
        return true;
    case 2:
        GetClass()->GetDataSet(2)->Read(this, &m_dsSessionInfo, 2, message);
        return true;
    case 3:
        GetClass()->GetDataSet(3)->Read(this, &m_dsSessionState, 3, message);
        return true;
    case 4:
        GetClass()->GetDataSet(4)->Read(this, &m_dsUserDefinedState, 4, message);
        return true;
    }
    return RootDO::Read(message, id);
}

} // namespace Quazal
