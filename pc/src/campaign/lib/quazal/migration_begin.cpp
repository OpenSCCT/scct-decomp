// migration_begin.cpp -- starts to make another station the master of an object
#include "do_call_context.h"
#include "obj_dup_protocol.h"
#include "object_operation.h"
#include "station_definition.h"

namespace Quazal {

// GetNextGeneration -- the number that follows. The name is invented.
inline Generation GetNextGeneration(Generation generation)
{
    return Generation((unsigned char)(generation.GetValue() + 1));
}

// MigrationContext::unk_slot_8 -- tells the object. The name is invented.
void MigrationContext::unk_slot_8(int value)
{
    m_target.Get()->Trace(value);
    MessageCallContext::unk_slot_8(value);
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
        m_generation = GetNextGeneration(m_target.Get()->GetGeneration());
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

} // namespace Quazal
