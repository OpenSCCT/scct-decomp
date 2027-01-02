// object_duplication.cpp -- how an object is copied to other stations, from DuplicatedObject.cpp
#include "call_register.h"
#include "clock.h"
#include "do_class.h"
#include "do_class_list.h"
#include "do_call_context.h"
#include "duplication_protocol.h"
#include "fetch_context.h"
#include "job_scheduler.h"
#include "log.h"
#include "message_sink.h"
#include "network_control.h"
#include "obj_dup_protocol.h"
#include "object_directory.h"
#include "object_factory.h"
#include "object_operation.h"
#include "operation_callbacks.h"
#include "remote_call.h"
#include "result.h"
#include "selection_iterators.h"
#include "session_definition.h"
#include "station_definition.h"
#include "station_manager.h"
#include "timeout.h"

namespace Quazal {

// VIEW: part of Station, to be joined with station_definition.h, which gives these methods a body. The original called
// them, so their bodies lay in Station.cpp.
class StationMethods : public Station {
public:
    void ForgetMaster();                                                                // 0x47d6a0
    void LookForMaster();                                                               // 0x47d6b0
    bool HasConnection();                                                               // 0x47d750
    bool IsRemote();                                                                    // 0x47eac0
};

// VIEW: part of DuplicatedObject, to be joined with duplicated_object.h, where this method returns a DOHandle.
class DuplicatedObjectMethods : public DuplicatedObject {
public:
    unsigned int GetMasterInstance();                                                   // 0x484580
};

unsigned int GetStationInstance(DOHandle station);                                      // 0x47d9f0: invented name

// DuplicatedObject::Weaken -- stops counting the object's own references. The name is invented.
void DuplicatedObject::Weaken()
{
    m_self.MakeWeak();
    m_duplicas.SetKind(1);
}

// DuplicatedObject::IsOfClass -- whether this is the object's own class. The name is invented.
bool DuplicatedObject::IsOfClass(unsigned int classId) const
{
    return m_handle.GetClassId() == classId;
}

// DuplicatedObject::Read -- knows no data set.
bool DuplicatedObject::Read(Message *, unsigned char)
{
    return false;
}

// DuplicatedObject::Forget -- accepts only the request for all data sets.
bool DuplicatedObject::Forget(DataSet *dataSet, void *)
{
    if (dataSet == 0) {
        return true;
    }
    SignalError(0, 0, 0xe0000016, 0);
    return false;
}

// DuplicatedObject::Update -- accepts only the request for all data sets.
bool DuplicatedObject::Update(DataSet *dataSet, unsigned __int64)
{
    if (dataSet == 0) {
        return true;
    }
    SignalError(0, 0, 0xe0000016, 0);
    return false;
}

// GetDOClass -- the class with this number. The name is invented.
DOClass *GetDOClass(unsigned int classId)
{
    DOClass *found = DOClassesTable::GetInstance()->Get(classId);
    if (found == 0) {
        Log::Printf(LOG_CRITICAL, L"DOClass for class ID %x cannot be found.", classId);
    }
    return found;
}

// DuplicatedObject::CreateCallMessage -- starts the message for a call. The name is invented.
Message *DuplicatedObject::CreateCallMessage(const unsigned short &method)
{
    return ObjDupProtocol::GetInstance()->MakeCall(m_handle, method);
}

// DuplicatedObject::DenyOperation -- ends the calls that wait for the object. The name is invented.
void DuplicatedObject::DenyOperation(Operation *operation)
{
    if (operation->GetKind() == Operation::KIND_ADD_TO_STORE) {
        CallRegister::GetInstance()->EndFetches(GetHandle(), RESULT_ACCESS_DENIED);
    }
}

// Fetch -- asks for an object. The name is invented.
bool Fetch(FetchContext *context, DOHandle object)
{
    return context->Fetch(object);
}

// DuplicatedObject::FailCallsOfStation -- ends the calls that wait for a station. The name is invented.
void DuplicatedObject::FailCallsOfStation(DOHandle station)
{
    CallRegister::GetInstance()->EndMigrations(station, DOHandle(0));
}

// DuplicatedObject::FailCalls -- ends the calls that wait for an object of a station. The name is invented.
void DuplicatedObject::FailCalls(DOHandle station, DOHandle object)
{
    CallRegister::GetInstance()->EndMigrations(station, object);
}

// DuplicatedObject::Migrate -- makes another station the master.
bool DuplicatedObject::Migrate(MigrationContext *context, DOHandle station)
{
    return context->Migrate(GetHandle(), station);
}

// DuplicatedObject::IsMigrating -- whether another station is about to become the master. The name is invented.
bool DuplicatedObject::IsMigrating()
{
    return CallRegister::GetInstance()->HasMigration(GetHandle(), DOHandle(0));
}

// DuplicatedObject::Migrate -- makes another station the master and waits for the end.
bool DuplicatedObject::Migrate(unsigned int station)
{
    MigrationContext context(true);
    DOHandle master = GetStationHandle(station);
    return context.Migrate(GetHandle(), master);
}

// DuplicatedObject::StartMigration -- makes another station the master and does not wait. The name is invented.
bool DuplicatedObject::StartMigration(DOHandle station)
{
    MigrationContext *context = new (L"DuplicatedObject.cpp", 0x480) MigrationContext(false);
    context->SetFlag(CallContext::FLAG_RELEASE_WHEN_COMPLETE);
    return context->Migrate(GetHandle(), station);
}

// DuplicatedObject::IsWellKnownHandle -- whether the number of the object is fixed. The name is invented.
bool DuplicatedObject::IsWellKnownHandle() const
{
    return m_handle.IsWellKnown();
}

// DuplicatedObject::SetFlag -- turns flags on. The name is invented.
void DuplicatedObject::SetFlag(unsigned short flag)
{
    m_flags |= flag;
}

// DuplicatedObject::ClearFlag -- turns flags off. The name is invented.
void DuplicatedObject::ClearFlag(unsigned short flag)
{
    m_flags &= ~flag;
}

// DuplicatedObject::IsAlwaysKept -- guess: whether an object of the class may stay. The name is invented.
bool DuplicatedObject::IsAlwaysKept(unsigned int classId, DuplicatedObject *object)
{
    if (!GetDOClass(classId)->HasRemoteIDGenerator()) {
        return false;
    }
    bool exists = object != 0;
    return exists;
}

// DuplicatedObject::IsComplete -- whether the object has been added to the store. The name is invented.
bool DuplicatedObject::IsComplete() const
{
    return HasFlag(FLAG_COMPLETE);
}

// DuplicatedObject::GetDuplicas -- the stations that have a copy. The name is invented.
ObjectSet *DuplicatedObject::GetDuplicas()
{
    return &m_duplicas;
}

// DuplicatedObject::ReleaseMaster -- drops the reference to the master station. The name is invented.
void DuplicatedObject::ReleaseMaster()
{
    m_self.Release();
}

// DuplicatedObject::PollMaster -- looks for the master station. The name is invented.
void DuplicatedObject::PollMaster()
{
    m_self.Poll();
}

// DuplicatedObject::IsCachedDuplica -- whether a station is known to have a copy. The name is invented.
bool DuplicatedObject::IsCachedDuplica(DOHandle station)
{
    return m_cachedDuplicas.Contains(station);
}

// DuplicatedObject::AddCachedDuplica -- notes that a station has a copy. The name is invented.
bool DuplicatedObject::AddCachedDuplica(DuplicatedObject *station)
{
    return m_cachedDuplicas.Add(station);
}

// DuplicatedObject::RemoveFromCachedDuplicationSet -- notes that a station has no copy.
void DuplicatedObject::RemoveFromCachedDuplicationSet(DOHandle station)
{
    m_cachedDuplicas.Remove(station);
}

// DuplicatedObject::HasDuplica -- whether a station has a copy. The name is invented.
bool DuplicatedObject::HasDuplica(DOHandle station)
{
    return m_duplicas.Contains(station);
}

// DuplicatedObject::AddDuplica -- counts a station among those with a copy. The name is invented.
bool DuplicatedObject::AddDuplica(DuplicatedObject *station)
{
    return m_duplicas.Add(station);
}

// DuplicatedObject::RemoveDuplica -- a station has no copy any more. The name is invented.
bool DuplicatedObject::RemoveDuplica(DOHandle station)
{
    return m_duplicas.Remove(station);
}

// DuplicatedObject::~DuplicatedObject -- forgets the master station.
DuplicatedObject::~DuplicatedObject()
{
    DORef nobody(DOHandle(0));
    m_self = nobody;
}

// DuplicatedObject::IsA -- whether the object's class is or comes from the class with this number.
bool DuplicatedObject::IsA(unsigned int classId)
{
    unsigned int id = m_handle.GetClassId();
    if (id == classId) {
        return true;
    }
    return GetDOClass(id)->IsA(classId);
}

// DuplicatedObject::GetClassName -- the name of the object's class. The name is invented.
const wchar_t *DuplicatedObject::GetClassName()
{
    return GetClass()->GetName();
}

// DuplicatedObject::DescribeMember -- the value of a member as a text.
bool DuplicatedObject::DescribeMember(NameQuery *dataSet, NameQuery *member, String *text)
{
    return GetClass()->DescribeMember(this, dataSet, member, text);
}

// DuplicatedObject::IsWellKnownOrSlot2 -- guess: whether every station keeps the object. The name is invented.
bool DuplicatedObject::IsWellKnownOrSlot2()
{
    if (m_handle.IsWellKnown()) {
        return true;
    }
    return unk_slot_2();
}

// DuplicatedObject::IsWellKnownOrSlot3 -- guess: whether the object outlives its master. The name is invented.
bool DuplicatedObject::IsWellKnownOrSlot3(int value)
{
    if (value == 0 && m_handle.IsWellKnown()) {
        return true;
    }
    return unk_slot_3(value);
}

// DuplicatedObject::HasWellKnownHandle -- whether the number of the object is fixed. The name is invented.
bool DuplicatedObject::HasWellKnownHandle()
{
    return m_handle.IsWellKnown();
}

// DuplicatedObject::ExecuteCallMethod -- calls a method. The name is invented.
bool DuplicatedObject::ExecuteCallMethod(Operation *operation)
{
    return GetClass()->DispatchCall(CallMethodOperation::Cast(operation));
}

// DuplicatedObject::ExecuteUpdateDataSet -- takes new data. The name is invented.
bool DuplicatedObject::ExecuteUpdateDataSet(Operation *operation)
{
    UpdateDataSetOperation *update = UpdateDataSetOperation::Cast(operation);
    bool result = true;
    if (update->IsForAll()) {
        GetClass()->ReadDataSets(this, update->GetMessage());
    } else {
        result = GetClass()->Read(this, update->GetMessage(), update->GetDataSet());
        if (!result) {
            Log::Printf(LOG_CRITICAL, L"Received an update message for an invalid DataSet (%d)",
                update->GetDataSet());
        }
    }
    return result;
}

// DuplicatedObject::GetDuplicationKind -- 1 for an object that every station knows. The name is invented.
unsigned int DuplicatedObject::GetDuplicationKind()
{
    if (m_handle.IsWellKnown() || IsWellKnown()) {
        return 1;
    }
    return 0;
}

// DuplicatedObject::StartMigration -- makes another station the master and does not wait. The name is invented.
bool DuplicatedObject::StartMigration(unsigned int station)
{
    return StartMigration(GetStationHandle(station));
}

// DuplicatedObject::IsADuplicationMaster -- whether this station decides about the object. A text names it.
bool DuplicatedObject::IsADuplicationMaster()
{
    bool isFree = GetMaster() == DOHandle(0);
    if (isFree) {
        return false;
    }
    bool isAlone = GetLocalStation() == DOHandle(0);
    if (isAlone) {
        return true;
    }
    bool isLocal = GetMaster() == GetLocalStation();
    return isLocal;
}

// DuplicatedObject::TakeInstance -- numbers the object. The name is invented.
bool DuplicatedObject::TakeInstance(unsigned int milliseconds)
{
    unsigned int instance;
    if (!GetClass()->GetNewInstance(&instance, milliseconds)) {
        return false;
    }
    m_handle.SetInstance(instance);
    return true;
}

// DuplicatedObjectMethods::GetMasterInstance -- the number of the master station within its class. The name is invented.
unsigned int DuplicatedObjectMethods::GetMasterInstance()
{
    return GetStationInstance(GetMaster());
}

// DuplicatedObject::IsADuplica -- whether another station decides about the object. A text names the function.
bool DuplicatedObject::IsADuplica()
{
    if (GetMaster() == DOHandle(0)) {
        return false;
    }
    return !IsLocalMaster();
}

// DuplicatedObject::HasMaster -- whether the master station is here. The name is invented.
bool DuplicatedObject::HasMaster()
{
    return ((DORefOf<Station, StationClass> &)m_self).IsValid();
}

// DuplicatedObject::Fetch -- asks the master for a copy. The name is invented.
bool DuplicatedObject::Fetch(bool notify)
{
    {
        DORefOf<Station, StationClass> master(GetMaster());
        DORefOf<Station, StationClass> local(GetLocalStation());
        if ((master.IsValid() && master.GetObject()->GetState() == 4)
            || (local.IsValid() && local.GetObject()->GetState() == 4)) {
            return false;
        }
    }
    FetchContext *context = new (L"DuplicatedObject.cpp", 0x564) FetchContext(GetMaster(), false);
    context->SetTimeLimit(30000);
    context->SetFlag(CallContext::FLAG_RELEASE_WHEN_COMPLETE);
    if (notify && !m_handle.IsWellKnown()) {
        context->RemoveOnFailure();
    }
    DOHandle object;
    object = GetHandle();
    return context->Fetch(object);
}

// DuplicatedObject::DuplicatedObject -- makes an object that belongs to nobody.
DuplicatedObject::DuplicatedObject()
    : m_generation(0), m_duplicas(3), m_handle(0), m_cachedDuplicas(0)
{
    {
        DORef nobody(DOHandle(0));
        m_self = nobody;
    }
    m_referenceCount = 0;
    m_strongReferenceCount = 0;
    m_flags = 0;
    {
        ScopedLock lock(Scheduler::GetDispatchLock());
        EnterStore();
    }
    m_self.MakeStrong();
}

// DuplicatedObject::SetMasterStation -- notes who decides about the object from now on. A text names it.
void DuplicatedObject::SetMasterStation(DOHandle station, Generation generation)
{
    if (m_generation >= generation) {
        Trace(1);
        Log::Printf(LOG_CRITICAL, L"Incorrect call to SetMasterStation: %d (%x) is not higher than %d (%x)",
            generation.GetValue(), station.GetValue(), m_generation.GetValue(), GetMaster().GetValue());
    }
    {
        DORef master(station);
        m_self = master;
    }
    m_generation = generation;
}

// DuplicatedObject::Update -- sends the data to the copies.
bool DuplicatedObject::Update(DataSet *dataSet, unsigned __int64 *time)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!IsADuplicationMaster()) {
        SignalError(0, 0, 0xe0030000, 0);
        return false;
    }
    if (!GetClass()->Update(this, dataSet, *time)) {
        SignalError(0, 0, 0xe0000016, 0);
        return false;
    }
    return true;
}

// DuplicatedObject::Refresh -- brings the data of a copy up to a time. The name is invented.
bool DuplicatedObject::Refresh(DataSet *dataSet, unsigned __int64 *time)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (GetMaster() != DOHandle(0) && IsLocalMaster()) {
        SignalError(0, 0, 0xe0030001, 0);
        return false;
    }
    return GetClass()->Forget(this, dataSet, time);
}

// DuplicatedObject::Trace -- writes the numbers of the stations into a text that nobody reads.
void DuplicatedObject::Trace(unsigned int)
{
    if (IsADuplicationMaster()) {
        SelectionIterator station(&m_duplicas, 0);
        station.Start(false);
        wchar_t text[0x400];
        text[0] = 0;
        while (!station.IsAtEnd()) {
            swprintf(text + wcslen(text), L"%x ", station.GetObject()->GetHandle().GetValue());
            station.Advance(false);
        }
    }
    {
        SelectionIterator station(&m_cachedDuplicas, 0);
        station.Start(false);
        wchar_t text[0x400];
        text[0] = 0;
        while (!station.IsAtEnd()) {
            swprintf(text + wcslen(text), L"%x ", station.GetObject()->GetHandle().GetValue());
            station.Advance(false);
        }
    }
}

// DuplicatedObject::RemoveFromStore -- forgets the object. The name is invented.
bool DuplicatedObject::RemoveFromStore(DOHandle station, bool a, bool notify)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!HasFlag(FLAG_IN_STORE)) {
        return false;
    }
    RemoveFromStoreOperation operation(station, this, a, notify);
    return PerformOperation(&operation);
}

// DuplicatedObject::ChangeMasterStation -- lets another station decide about the object. The name is invented.
bool DuplicatedObject::ChangeMasterStation(DOHandle station, DOHandle from, DOHandle to, Generation generation,
    List<DOHandle> *duplicas, unsigned int origin)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!HasFlag(FLAG_IN_STORE)) {
        return false;
    }
    ChangeMasterStationOperation operation(station, this, from, to, generation, duplicas, origin);
    return PerformOperation(&operation);
}

// DuplicatedObject::TraceOperations -- writes all operations that go on to the trace log. The name is invented.
void DuplicatedObject::TraceOperations(unsigned int kinds)
{
    GetOperationCallbacks()->TraceAll(kinds);
}

// DuplicatedObject::GetCurrentOperation -- what goes on at the moment. The name is invented.
Operation *DuplicatedObject::GetCurrentOperation()
{
    return NetworkControl::GetCurrent()->GetOperationCallbacks()->GetCurrent();
}

// DuplicatedObject::GetOperationCallbacks -- who is told about operations. The name is invented.
OperationCallbacks *DuplicatedObject::GetOperationCallbacks()
{
    return NetworkControl::GetCurrent()->GetOperationCallbacks();
}

// DuplicatedObject::ExecuteChangeMasterStation -- lets another station decide about the object. The name is
// invented.
void DuplicatedObject::ExecuteChangeMasterStation(Operation *operation)
{
    ChangeMasterStationOperation *change = ChangeMasterStationOperation::Cast(operation);
    Generation generation = change->GetGeneration();
    DOHandle from = change->GetOldMaster();
    DOHandle to = change->GetNewMaster();
    if (m_generation >= generation) {
        if (change->GetOrigin() != 0) {
            return;
        }
        generation = m_generation + 1;
    }
    bool isMaster = GetMaster() == to;
    if (isMaster) {
        if (!(m_generation == Generation(1))) {
            Trace(1);
        }
        m_generation = generation;
        return;
    }
    DOHandle local = GetLocalStation();
    if (local == from) {
        if (!IsADuplicationMaster()) {
            Log::Printf(LOG_CRITICAL, L"System check occured during the migration from %x to %x",
                from.GetValue(), to.GetValue());
            Trace(1);
        }
        m_duplicas.Clear();
        ObjectDirectory::GetInstance()->MoveToDuplicas(this);
        SetMasterStation(to, generation);
    } else if (local == to) {
        ObjectDirectory::GetInstance()->MoveToMasters(this);
        Station *master = ((DORefOf<Station, StationClass> &)m_self).GetObject();
        bool keepOld = master->HasFlag(FLAG_IN_STORE) != false;
        if (change->GetOrigin() == 0) {
            keepOld = false;
        }
        SetMasterStation(to, generation);
        if (keepOld) {
            DORefOf<Station, StationClass> old(from);
            m_duplicas.Add(old.GetObject());
        }
        if (change->GetDuplicas() != 0) {
            List<DOHandle>::iterator i = change->GetDuplicas()->begin();
            while (i != change->GetDuplicas()->end()) {
                DOHandle station = *i;
                bool isOther = !(station == GetLocalStation());
                if (isOther) {
                    switch (StationManager::GetInstance()->GetState(station)) {
                    case StationManager::STATE_JOINED: {
                        DORefOf<Station, StationClass> duplica(station);
                        m_duplicas.Add(duplica.GetObject());
                        break;
                    }
                    case StationManager::STATE_JOINING: {
                        StationEntry *entry = StationManager::GetInstance()->Find(station);
                        entry->AddOperation(new (L"DuplicatedObject.cpp", 0x363)
                            ChangeDupSetOperation(GetLocalStation(), this, station, true, 1));
                        break;
                    }
                    }
                }
                ++i;
            }
        }
        m_cachedDuplicas.Clear();
        m_flags &= ~FLAG_10;
    } else {
        SetMasterStation(to, generation);
        if (change->GetOrigin() == 0) {
            m_flags |= FLAG_10;
            Fetch(true);
        }
    }
    m_duplicas.Remove(to);
}

// DuplicatedObject::AddToDuplicationSet -- gives a station a copy. The name is invented.
bool DuplicatedObject::AddToDuplicationSet(DOHandle station)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return ((RootDO *)this)->AddDuplicaLocation(GetLocalStation(), station, true, DOHandle(0));
}

// DuplicatedObject::Send -- sends a message to a set of stations. The name is invented.
void DuplicatedObject::Send(ObjectSet *stations, Message *message, unsigned int reliable)
{
    if (MessageSink::GetInstance() != 0) {
        SelectionIterator station(stations, 0);
        MessageSink::GetInstance()->Send(message, &station, this, reliable);
        return;
    }
    ObjectSet::ObjectMap::iterator i = stations->Begin();
    while (i != stations->End()) {
        ((Station *)(*i).second)->Send(message, reliable);
        ++i;
    }
}

// DuplicatedObject::OnLastReference -- deletes the object. The name is invented.
void DuplicatedObject::OnLastReference()
{
    if (IsComplete()) {
        ObjectDirectory::GetInstance()->Remove(this);
    }
    ObjectFactory::Delete(this);
}

// DuplicatedObject::Create -- makes the copy that a station has asked for.
DuplicatedObject *DuplicatedObject::Create(DORequest *request)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (request->IsUsed()) {
        SignalError(0, 0, 0xe003000d, 0);
        return 0;
    }
    DuplicatedObject *object = ObjectFactory::Create(*request);
    request->SetUsed();
    return object;
}

// DuplicatedObject::unk_slot_7 -- guess: refuses what may not happen while the station leaves.
void DuplicatedObject::unk_slot_7(Operation *operation)
{
    ((DOOperation *)operation)->SetHandled();
    if (!ObjectDirectory::GetInstance()->IsShutDown()) {
        return;
    }
    switch (operation->GetKind()) {
    case Operation::KIND_FAULT_RECOVERY:
        operation->Deny();
        break;
    case Operation::KIND_ADD_TO_STORE:
        operation->Deny();
        break;
    case Operation::KIND_CHANGE_MASTER_STATION:
        if (ChangeMasterStationOperation::Cast(operation)->GetNewMaster() == GetLocalStation()) {
            operation->Deny();
        }
        break;
    }
}

// DuplicatedObject::HasDuplicaAt -- whether a station has a copy. The name is invented.
bool DuplicatedObject::HasDuplicaAt(DOHandle station)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (IsADuplicationMaster()) {
        return m_duplicas.Contains(station);
    }
    return m_cachedDuplicas.Contains(station);
}

// DuplicatedObject::Update -- sends all data to the copies.
bool DuplicatedObject::Update()
{
    unsigned __int64 now = SharedTime::GetNow();
    return Update(0, &now);
}

// DuplicatedObject::Update -- sends all data to the copies.
bool DuplicatedObject::Update(unsigned __int64 *time)
{
    return Update(0, time);
}

// DuplicatedObject::Update -- sends one data set to the copies.
bool DuplicatedObject::Update(DataSet *dataSet)
{
    unsigned __int64 now = SharedTime::GetNow();
    return Update(dataSet, &now);
}

// DuplicatedObject::Refresh -- brings all data of a copy up to now. The name is invented.
bool DuplicatedObject::Refresh()
{
    unsigned __int64 now = SharedTime::GetNow();
    return Refresh(0, &now);
}

// DuplicatedObject::Refresh -- brings all data of a copy up to a time. The name is invented.
bool DuplicatedObject::Refresh(unsigned __int64 *time)
{
    return Refresh(0, time);
}

// DuplicatedObject::Refresh -- brings one data set of a copy up to now. The name is invented.
bool DuplicatedObject::Refresh(DataSet *dataSet)
{
    unsigned __int64 now = SharedTime::GetNow();
    return Refresh(dataSet, &now);
}

// DuplicatedObject::ExecuteAddToStore -- makes the object known here. The name is invented.
void DuplicatedObject::ExecuteAddToStore(Operation *operation)
{
    AddToStoreOperation *add = AddToStoreOperation::Cast(operation);
    if (add->GetMessage() != 0) {
        GetClass()->ReadDataSets(this, add->GetMessage());
    }
    if (add->IsNew()) {
        Refresh();
    }
    if (!HasFlag(FLAG_IN_STORE)) {
        AddReference();
        m_flags |= FLAG_IN_STORE;
        bool isOwn = add->GetStation() == GetLocalStation();
        if (isOwn) {
            Fetch(true);
        }
    } else {
        unk_slot_4();
        ObjectDirectory::GetInstance()->Add(this);
    }
    bool isStation = GetHandle() == GetMaster();
    if (isStation) {
        ObjectCast<StationMethods, StationClass>(this)->LookForMaster();
    }
    if (add->IsNew()) {
        CallRegister::GetInstance()->EndFetches(GetHandle(), RESULT_CALL_SUCCESS);
        if (!(add->GetStation() == GetLocalStation())) {
            m_flags &= ~FLAG_10;
        }
    }
    m_flags |= FLAG_COMPLETE;
}

// DuplicatedObject::SendToDuplicas -- sends a message to all stations that have a copy. The name is invented.
void DuplicatedObject::SendToDuplicas(Message *message, unsigned int flags)
{
    Send(&m_duplicas, message, flags);
}

// DuplicatedObject::FindNewMaster -- a station that can decide about the object. The name is invented.
DOHandle DuplicatedObject::FindNewMaster(int)
{
    StationIterator i(1);
    while (!i.IsAtEnd()) {
        if (((StationMethods *)i.GetObject())->IsRemote() && ((StationMethods *)i.GetObject())->HasConnection()
            && ((Station *)i.GetObject())->GetState() == 3
            && ((Station *)i.GetObject())->GetProcessType() != 4) {
            return i.GetObject()->GetHandle();
        }
        i.Advance(false);
    }
    SignalError(0, 0, 0xe0030006, 0);
    return DOHandle(0);
}

// DuplicatedObject::DestroyReference -- drops the last reference. The name is invented.
void DuplicatedObject::DestroyReference()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (CountDown()) {
        OnLastReference();
    }
}

// DuplicatedObject::DropReference -- drops a reference. The name is invented.
void DuplicatedObject::DropReference(bool strong)
{
    bool remains = true;
    {
        ScopedLock lock(s_referenceLock);
        if (strong) {
            m_strongReferenceCount--;
        }
        m_referenceCount--;
        if (m_referenceCount == 0) {
            m_referenceCount = 1;
            remains = false;
        }
    }
    if (!remains) {
        DestroyReference();
    }
}

// DuplicatedObject::ReleaseReference -- drops a reference.
void DuplicatedObject::ReleaseReference()
{
    bool remains = true;
    {
        ScopedLock lock(s_referenceLock);
        m_referenceCount--;
        if (m_referenceCount == 0) {
            m_referenceCount = 1;
            remains = false;
        }
    }
    if (!remains) {
        DestroyReference();
    }
}

// DuplicatedObject::LeaveStore -- the object is not in the store any more. The name is invented.
void DuplicatedObject::LeaveStore()
{
    m_flags &= ~FLAG_IN_STORE;
    ReleaseReference();
}

// DuplicatedObject::SendCall -- sends a call to the master or to all copies. The name is invented.
bool DuplicatedObject::SendCall(bool toDuplicas, Message *message)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (toDuplicas) {
        if (IsADuplica()) {
            delete message;
            SignalError(0, 0, 0xe0030000, 0);
            return false;
        }
        Send(&m_duplicas, message, 1);
        delete message;
    } else {
        if (IsADuplicationMaster()) {
            delete message;
            SignalError(0, 0, 0xe0030001, 0);
            return false;
        }
        DORefOf<Station, StationClass> master(GetMaster());
        master.GetObject()->Send(message, 1);
        delete message;
    }
    return true;
}

// DuplicatedObject::ExecuteRemoveFromStore -- forgets the object. The name is invented.
void DuplicatedObject::ExecuteRemoveFromStore(Operation *operation)
{
    RemoveFromStoreOperation *remove = RemoveFromStoreOperation::Cast(operation);
    if (remove->MustNotify()) {
        DORefOf<Session, SessionClass> session(Session::s_handle);
        if (session.IsValid() && session.GetObject()->GetState() != 3) {
            Message *message = ObjDupProtocol::GetInstance()->MakeDelete(GetHandle());
            Send(&m_duplicas, message, 1);
            delete message;
        }
        m_duplicas.Clear();
    }
    LeaveStore();
    if (m_handle.GetClassId() == StationClass::s_id) {
        ((StationMethods *)this)->ForgetMaster();
    }
}

// DuplicatedObject::RemoveOwn -- forgets the object. The name is invented.
bool DuplicatedObject::RemoveOwn()
{
    DORef self(this);
    if (HasFlag(FLAG_COMPLETE)) {
        RemoveFromStore(DOHandle(0), true, true);
    } else {
        DORef other(this);
        LeaveStore();
        if (m_handle.GetClassId() == StationClass::s_id) {
            ((StationMethods *)this)->ForgetMaster();
        }
    }
    return true;
}

// DuplicatedObject::RemoveAsMaster -- forgets the object if this station may do so. The name is invented.
bool DuplicatedObject::RemoveAsMaster()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (IsADuplica()) {
        SignalError(0, 0, 0xe0030000, 0);
        return false;
    }
    return RemoveOwn();
}

// DuplicatedObject::Remove -- forgets the object. The name is invented.
bool DuplicatedObject::Remove()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return RemoveOwn();
}

// DuplicatedObject::Create -- makes an object and numbers it.
DuplicatedObject *DuplicatedObject::Create(unsigned int classId, DOHandle handle, unsigned int milliseconds)
{
    bool isRemote = handle == DOHandle(0) && GetDOClass(classId)->HasRemoteIDGenerator();
    if (isRemote && milliseconds != 0
        && !Scheduler::IsWorkedByOthers()) {
        if (Scheduler::GetInstance()->IsDispatching()) {
            SignalError(0, 0, 0xe000001a, 0);
            return 0;
        }
        Timeout timeout(10, milliseconds);
        timeout.FailWhenExceeded();
        DuplicatedObject *vResult;
        while ((vResult = Create(classId, DOHandle(0), 0)) == 0) {
            Scheduler::DispatchAll(timeout.GetRemaining());
            if (!timeout.Wait(L"DuplicatedObject.cpp", 0x5e3, L"(vResult=CreateImpl(idDOClass, diDOID, 0))==0")) {
                SignalError(0, 0, 0xe000000c, 0);
                break;
            }
        }
        return vResult;
    }
    DuplicatedObject *object;
    {
        ScopedLock lock(Scheduler::GetDispatchLock());
        object = ObjectFactory::Create(classId);
    }
    unsigned int instance = handle.GetValue();
    bool isMissing = instance == 0 && Session::GetRole() != 0;
    if (isMissing) {
        if (!object->GetClass()->GetNewInstance(&instance, milliseconds)) {
            ScopedLock lock(Scheduler::GetDispatchLock());
            object->RemoveAsMaster();
            SignalError(0, 0, 0xe000000c, 0);
            return 0;
        }
    }
    if (Session::GetRole() != 0) {
        ScopedLock lock(Scheduler::GetDispatchLock());
        object->m_handle.SetInstance(instance);
        object->SetMasterStation(GetLocalStation(), Generation(2));
    }
    return object;
}

// DuplicatedObject::ExecuteFaultRecovery -- follows the station that has taken over. The name is invented.
bool DuplicatedObject::ExecuteFaultRecovery(Operation *operation)
{
    FaultRecoveryOperation *recovery = FaultRecoveryOperation::Cast(operation);
    DOHandle master = recovery->GetMaster();
    bool isMaster = GetMaster() == master;
    if (isMaster) {
        if (m_generation < recovery->GetGeneration()) {
            m_generation = recovery->GetGeneration();
        }
        return true;
    }
    if (!ChangeMasterStation(DOHandle(0), GetMaster(), master, recovery->GetGeneration(), 0, 0)) {
        return false;
    }
    if (master == GetLocalStation()) {
        if (GetMaster() != master) {
            Trace(1);
        }
        if (!m_handle.IsWellKnown() && !unk_slot_2()) {
            RemoveAsMaster();
        }
    }
    return true;
}

// DuplicatedObject::OnMasterLost -- finds a new master or forgets the object. The name is invented.
void DuplicatedObject::OnMasterLost()
{
    DORefOf<Session, SessionClass> session(Session::s_handle);
    bool survives;
    if (session.IsValid() && session.GetObject()->GetState() != 3) {
        survives = IsWellKnownOrSlot3(0);
    } else {
        survives = false;
    }
    bool migrating = IsMigrating();
    if (survives) {
        if (!migrating) {
            DOHandle master = FindNewMaster(0);
            if (master != DOHandle(0)) {
                migrating = StartMigration(master);
            }
        }
    }
    if (!migrating) {
        RemoveAsMaster();
    }
}

// DuplicatedObject::CreateWellKnown -- makes the object with a fixed number. The name is invented.
DuplicatedObject *DuplicatedObject::CreateWellKnown(const DOHandle &handle)
{
    return Create(handle.GetClassId(), DOHandle(handle.GetInstance()), 0);
}

// DuplicatedObject::Create -- makes an object and waits for its number.
DuplicatedObject *DuplicatedObject::Create(unsigned int classId, unsigned int milliseconds)
{
    return Create(classId, DOHandle(0), milliseconds);
}

// DuplicatedObject::Create -- makes an object with a given number.
DuplicatedObject *DuplicatedObject::Create(unsigned int classId, DOHandle handle)
{
    return Create(classId, handle, 0);
}

// DuplicatedObject::GetDuplicaHandles -- the numbers of the stations that have a copy. The name is invented.
void DuplicatedObject::GetDuplicaHandles(List<DOHandle> *handles)
{
    SelectionIterator station(&m_duplicas, 0);
    while (!station.IsAtEnd()) {
        DOHandle handle = station.GetHandle();
        handles->push_back(handle);
        station.Advance(false);
    }
}

// DuplicatedObject::ExecuteChangeDupSet -- gives a station a copy or takes it away. The name is invented.
void DuplicatedObject::ExecuteChangeDupSet(Operation *operation)
{
    ChangeDupSetOperation *change = ChangeDupSetOperation::Cast(operation);
    DOHandle duplica = change->GetDuplica();
    if (change->IsRemoval()) {
        m_duplicas.Remove(duplica);
        if (change->GetFlags() != 0) {
            SendRemoveFromCachedDuplicationSet(duplica);
        }
        return;
    }
    DORefOf<Station, StationClass> station(duplica);
    Message data;
    GetClass()->WriteDataSets(this, station.GetObject(), &data);
    Message *message = ObjDupProtocol::GetInstance()->MakeCreation();
    DuplicationProtocol context;
    if (change->GetCallId() == 0) {
        unsigned char generation = m_generation.GetValue();
        DOHandle master = GetMaster();
        DOHandle object = GetHandle();
        DuplicationProtocol::WriteCreation(&context, message, object, master, generation, data.GetBuffer());
    } else {
        List<DOHandle> duplicas;
        GetDuplicaHandles(&duplicas);
        unsigned char generation = m_generation.GetValue();
        DOHandle master = GetMaster();
        unsigned short callId = change->GetCallId();
        DOHandle object = GetHandle();
        DuplicationProtocol::WriteCreationForMigration(&context, message, callId, object, master, generation,
            data.GetBuffer(), &duplicas);
    }
    station.GetObject()->Send(message, 1);
    delete message;
    m_duplicas.Add(station.GetObject());
}

// DuplicatedObject::ExecuteOperation -- does what the operation says. The name is invented.
bool DuplicatedObject::ExecuteOperation(Operation *operation)
{
    bool result = true;
    switch (operation->GetKind()) {
    case Operation::KIND_REMOVE_FROM_STORE:
        ExecuteRemoveFromStore(operation);
        break;
    case Operation::KIND_ADD_TO_STORE:
        ExecuteAddToStore(operation);
        break;
    case Operation::KIND_CHANGE_MASTER_STATION:
        ExecuteChangeMasterStation(operation);
        break;
    case Operation::KIND_CHANGE_DUP_SET:
        ExecuteChangeDupSet(operation);
        break;
    case Operation::KIND_FAULT_RECOVERY:
        result = ExecuteFaultRecovery(operation);
        break;
    case Operation::KIND_CALL_METHOD:
        result = ExecuteCallMethod(operation);
        break;
    case Operation::KIND_UPDATE_DATA_SET:
        result = ExecuteUpdateDataSet(operation);
        break;
    }
    return result;
}

// DuplicatedObject::PerformOperation -- asks and tells everybody and does what the operation says. The name is
// invented.
bool DuplicatedObject::PerformOperation(Operation *operation)
{
    if (!OperationFilter::GetInstance()->Accepts(operation)) {
        DenyOperation(operation);
        SignalError(0, 0, 0xe000001b, 0);
        return false;
    }
    unk_slot_7(operation);
    if (operation->IsDenied()) {
        DenyOperation(operation);
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    DOHandle station = operation->GetNewStation();
    if (station != DOHandle(0)) {
        StationManager::State state = StationManager::GetInstance()->GetState(station);
        if (state == StationManager::STATE_JOINING) {
            StationEntry *entry = StationManager::GetInstance()->Find(station);
            entry->AddOperation(operation->Copy());
            return true;
        }
        if (state == StationManager::STATE_LEFT) {
            return false;
        }
    }
    GetOperationCallbacks()->Begin(operation);
    GetOperationCallbacks()->Call(OperationCallbacks::BEFORE_FIRST, OperationCallbacks::BEFORE_LAST, operation);
    if (operation->ChangesObject()) {
        OnOperation(operation, Operation::BEFORE);
    }
    unk_slot_8(operation);
    operation->TraceEvent(Operation::EVENT_BEGIN);
    GetOperationCallbacks()->Call(OperationCallbacks::EXECUTE_FIRST, OperationCallbacks::EXECUTE_LAST, operation);
    bool result = ExecuteOperation(operation);
    GetOperationCallbacks()->Call(OperationCallbacks::DONE_FIRST, OperationCallbacks::DONE_LAST, operation);
    if (operation->ChangesObject()) {
        OnOperation(operation, Operation::AFTER);
    }
    unk_slot_12(operation);
    unk_slot_9(operation);
    operation->TraceEvent(Operation::EVENT_END);
    GetOperationCallbacks()->Call(OperationCallbacks::AFTER_FIRST, OperationCallbacks::AFTER_LAST, operation);
    GetOperationCallbacks()->End(operation);
    return result;
}

// DuplicatedObject::RecoverFromFault -- follows the station that has taken over. The name is invented.
bool DuplicatedObject::RecoverFromFault(DOHandle master, Generation generation)
{
    if (!HasFlag(FLAG_IN_STORE)) {
        return false;
    }
    FaultRecoveryOperation operation(this, master, generation);
    return PerformOperation(&operation);
}

// DuplicatedObject::RemoveStation -- a station has gone and has no copies any more. The name is invented.
void DuplicatedObject::RemoveStation(DOHandle station)
{
    ObjectIterator i;
    while (!i.IsAtEnd()) {
        if (i.GetObject()->IsADuplicationMaster() && i.GetObject()->MayMigrate()) {
            ChangeDupSetOperation operation(station, i.GetObject(), station, false, 0);
            i.GetObject()->PerformOperation(&operation);
        } else {
            i.GetObject()->RemoveFromCachedDuplicationSet(station);
        }
        i.Advance(false);
    }
}

// DuplicatedObject::AddNew -- adds an object to the store that this station has made. The name is invented.
bool DuplicatedObject::AddNew()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (ObjectDirectory::GetInstance()->GetObjects()->Contains(GetHandle())) {
        SignalError(0, 0, 0xe0030008, 0);
        return false;
    }
    AddToStoreOperation operation(GetLocalStation(), this, true, 0);
    return PerformOperation(&operation);
}

// DuplicatedObject::AddDiscovered -- adds an object to the store that another station has made. The name is
// invented.
bool DuplicatedObject::AddDiscovered(Message *message, DOHandle station)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (HasFlag(FLAG_IN_STORE) && ObjectDirectory::GetInstance()->GetObjects()->Contains(GetHandle())) {
        SignalError(0, 0, 0xe0030008, 0);
        return false;
    }
    AddToStoreOperation operation(station, this, false, message);
    return PerformOperation(&operation);
}

// DuplicatedObject::AddAgain -- adds an object to the store that has left it. The name is invented.
bool DuplicatedObject::AddAgain()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (HasFlag(FLAG_IN_STORE)) {
        return false;
    }
    if (HasFlag(FLAG_COMPLETE)) {
        AddToStoreOperation operation(GetLocalStation(), this, IsADuplicationMaster(), 0);
        return PerformOperation(&operation);
    }
    AddReference();
    m_flags |= FLAG_IN_STORE;
    return true;
}

// DuplicatedObject::ReceiveDataSet -- takes new data from a message. The name is invented.
void DuplicatedObject::ReceiveDataSet(Message *message, DOHandle handle, unsigned char dataSet)
{
    DORefOf<DuplicatedObject, RootClassNumber> object(handle);
    if (!object.IsValid()) {
        return;
    }
    if (object.GetObject()->IsADuplicationMaster()) {
        return;
    }
    DOHandle station(message->GetSource());
    UpdateDataSetOperation operation(station, object.GetObject(), dataSet, message);
    object.GetObject()->PerformOperation(&operation);
}

// DuplicatedObject::Publish -- numbers the object and adds it to the store. The text of a wait loop names it.
bool DuplicatedObject::Publish(unsigned int milliseconds)
{
    bool isRemote = m_handle.GetInstance() == 0 && GetClass()->HasRemoteIDGenerator();
    if (isRemote && milliseconds != 0
        && !Scheduler::IsWorkedByOthers()) {
        if (Scheduler::GetInstance()->IsDispatching()) {
            SignalError(0, 0, 0xe000001a, 0);
            return false;
        }
        Timeout timeout(10, milliseconds);
        timeout.FailWhenExceeded();
        bool vResult;
        while ((vResult = Publish(0)) == false) {
            Scheduler::DispatchAll(timeout.GetRemaining());
            if (!timeout.Wait(L"DuplicatedObject.cpp", 0x597, L"(vResult=Publish(0))==false")) {
                break;
            }
        }
        if (!vResult) {
            SignalError(0, 0, 0xe000000c, 0);
        }
        return vResult;
    }
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!HasFlag(FLAG_IN_STORE)) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    if (!m_handle.IsWellKnown() && Session::GetRole() == Session::ROLE_NONE) {
        SignalError(0, 0, 0xe0030015, 0);
        return false;
    }
    if (!HasFlag(FLAG_CREATED)) {
        SignalError(0, 0, 0xe0030007, 0);
        return false;
    }
    if (m_handle.GetInstance() == 0) {
        if (!TakeInstance(milliseconds)) {
            SignalError(0, 0, 0xe000000c, 0);
            return false;
        }
        SetMasterStation(GetLocalStation(), Generation(2));
    }
    if (!AddNew()) {
        return false;
    }
    return true;
}

} // namespace Quazal
