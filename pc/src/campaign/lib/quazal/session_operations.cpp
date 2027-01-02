// session_operations.cpp -- what the session does when stations come and go, from Session.cpp
#include "session_class_views.h"

#include <wchar.h>

namespace Quazal {

// What the program wants to hear of stations that come and go. The names are invented.
extern void (*g_pJoinHandler)(JoinSessionOperation *operation);
extern void (*g_pBeginHandler)(SessionOperation *operation);
extern void (*g_pEndHandler)(SessionOperation *operation);

// JoinSessionOperation::Decide -- asks the program. Without an answer the station may join. The name is invented.
void JoinSessionOperation::Decide(JoinSessionOperation *operation)
{
    if (g_pJoinHandler != 0) {
        g_pJoinHandler(operation);
    }
    if (operation->GetDecision() == DECISION_NONE) {
        operation->Approve();
    }
}

// OnSessionOperationBegin -- tells the program. The name is invented.
void OnSessionOperationBegin(SessionOperation *operation)
{
    if (g_pBeginHandler != 0) {
        g_pBeginHandler(operation);
    }
}

// OnSessionOperationEnd -- tells the program. The name is invented.
void OnSessionOperationEnd(SessionOperation *operation)
{
    if (g_pEndHandler != 0) {
        g_pEndHandler(operation);
    }
}

// SessionMasterChange::IsFromLocalStation -- whether this station was the master. The name is invented.
bool SessionMasterChange::IsFromLocalStation() const
{
    return GetOldMaster() == GetLocalStation();
}

// SessionMasterChange::ConcernsLocalStation -- whether this station was the master or becomes it. Invented name.
bool SessionMasterChange::ConcernsLocalStation() const
{
    return IsForLocalStation() || IsFromLocalStation();
}

// Session::OnStationJoined -- tells the listener of a new station. The name is invented.
void Session::OnStationJoined(DOHandle station)
{
    if (s_listener.Get() != 0) {
        s_listener.Get()->OnStationJoined(station);
    }
}

// Session::WaitForObjects -- waits until this station and the number generators are there. The name is invented.
void Session::WaitForObjects()
{
    {
        DOHandle handle = GetLocalStation();
        DORef station(handle);
        station.Wait(0xffffffff);
    }
    DOClassesTable *table = DOClassesTable::GetInstance();
    unsigned int highest = table->GetHighest();
    for (unsigned int i = 0; i <= highest; i++) {
        DOClass *description = table->GetAt(i);
        if (description != 0) {
            DOHandle handle = NumberedClass::Of(description)->GetIDGenerator();
            DORef generator(handle);
            generator.Wait(30000);
        }
    }
}

// Session::unk_slot_8 -- looks at an operation that is about to be done.
void Session::unk_slot_8(Operation *operation)
{
    switch (operation->GetKind()) {
    case Operation::KIND_ADD_TO_STORE:
        if (((AddToStoreOperation *)operation)->IsDiscovered()) {
            m_dsSessionDiscoveryDescription.Take();
        }
        break;
    case Operation::KIND_CHANGE_MASTER_STATION:
        if (SessionMasterChange::Cast(operation)->ConcernsLocalStation() && !IsADuplicationMaster()) {
            StationRef master(GetMaster());
            if (master.IsValid() && (master.GetObject()->m_dsStationState.m_state == StationState::Leaving
                || master.GetObject()->m_dsStationState.m_state == StationState::LeavingOnFault)) {
                m_leavingMaster = master.GetHandle();
            }
        }
        break;
    }
}

} // namespace Quazal
