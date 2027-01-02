// migration_context.cpp -- makes another station the master of an object
#include "do_call_context.h"
#include "obj_dup_protocol.h"
#include "object_operation.h"
#include "station_definition.h"

namespace Quazal {


// MigrationContext::unk_slot_8 -- tells the object. The name is invented.
void MigrationContext::unk_slot_8(int value)
{
    m_target.Get()->Trace(value);
    MessageCallContext::unk_slot_8(value);
}

// MigrationContext::MigrationContext -- makes a call that has to be finished.
MigrationContext::MigrationContext(bool synchronous)
    : MessageCallContext(DOHandle(0), synchronous), m_generation(0)
{
    SetFlag(FLAG_FINISH_FIRST);
}

// MigrationContext::~MigrationContext -- waits for the end of the call.
MigrationContext::~MigrationContext()
{
    Finish();
}

// MigrationContext::OnResult -- notes the new master of the object. The name is invented.
void MigrationContext::OnResult(DOHandle station, ResultCode code)
{
    if (code != RESULT_CALL_SUCCESS) {
        return;
    }
    bool changed = m_target.Get()->GetMaster() != m_station.GetHandle();
    if (changed) {
        m_target.Get()->ChangeMasterStation(station, m_caller, m_station.GetHandle(), m_generation, 0, 4);
    }
}

// MigrationContext::Begin -- asks a station to become the master. The name is invented.
bool MigrationContext::Begin(DOHandle object, DOHandle station)
{
    bool sent;
    {
        ScopedLock lock(Scheduler::GetDispatchLock());
        if (!CallContext::Begin()) {
            SignalError(0, 0, 0xe000000e, 0);
            return false;
        }
        m_target = object;
        m_generation = m_target.Get()->GetGeneration().Next();
        if (station == GetLocalStation()) {
            SignalError(0, 0, 0xe0030006, 0);
            SetFailure(RESULT_STATION_NOT_REACHED);
            return false;
        }
        if (m_target.Get()->IsADuplica()) {
            SignalError(0, 0, 0xe0030000, 0);
            SetFailure(RESULT_STATION_NOT_REACHED);
            return false;
        }
        if (m_target.Get()->IsMigrating()) {
            SignalError(0, 0, 0xe000000e, 0);
            SetFailure(RESULT_MIGRATION_IN_PROGRESS);
            return false;
        }
        SetTargetStation(station);
        m_pMessage = ObjDupProtocol::GetInstance()->MakeMigration(this);
        sent = MessageCallContext::Send();
    }
    if (sent && HasFlag(FLAG_SYNCHRONOUS)) {
        Wait(FOREVER);
        return GetState() == CallSuccess ? true : false;
    }
    return sent;
}

// MigrationContext::Send -- makes sure that the station has a copy, then tells all copies. The name is invented.
bool MigrationContext::Send(Message *message)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    DORefOf<Station, StationClass> station(m_station);
    if (!station.IsValid()) {
        return false;
    }
    if (!station.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
        return false;
    }
    DuplicatedObject *object = m_target.Get();
    if (!object->HasDuplicaAt(m_station.GetHandle())) {
        ChangeDupSetOperation operation(GetLocalStation(), object, m_station.GetHandle(), true, 1);
        operation.unk_clear_34();
        operation.SetCallId(m_id);
        if (!object->PerformOperation(&operation)) {
            return false;
        }
    }
    m_target.Get()->SendToDuplicas(message, 1);
    return true;
}

// MigrationContext::Migrate -- makes another station the master of an object. The name is invented.
bool MigrationContext::Migrate(DOHandle object, DOHandle station)
{
    AddReference();
    bool result = Begin(object, station);
    ReleaseReference();
    return result;
}

} // namespace Quazal
