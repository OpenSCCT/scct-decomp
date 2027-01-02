// session_creation.cpp -- how a program makes a session of its own, from Session.cpp
#include "session_class_views.h"

namespace Quazal {

// Session::Create -- makes a session with this name and the station that the program has in it.
bool Session::Create(const wchar_t *name, bool isWellKnown)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (isWellKnown && !ObjDupProtocol::GetInstance()->OpenWellKnownPort()) {
        ReadLastError(4);
        ObjDupProtocol::GetInstance()->ClosePorts();
        return false;
    }
    DOHandle station(0);
    station.SetClass(StationClass::s_id);
    station.SetInstance(1);
    SetLocalStation(station);

    Session *session = (Session *)SessionData::Create((DORequest *)&s_handle);
    if (session == 0) {
        ReadLastError(4);
        ObjDupProtocol::GetInstance()->ClosePorts();
        return false;
    }
    session->m_dsSessionInfo.SetName(name);
    session->m_dsSessionInfo.MakeId();
    if (!session->Publish(0xffffffff)) {
        ReadLastError(4);
        ObjDupProtocol::GetInstance()->ClosePorts();
        return false;
    }

    DuplicatedObject *referee =
        PromotionRefereeData::Create((DORequest *)&SessionReferee::s_handle);
    referee->Publish(0xffffffff);
    for (List<SessionObjectMaker>::iterator i = s_objectMakers.Get().begin();
         i != s_objectMakers.Get().end(); ++i) {
        (*i)();
    }
    if (!WellKnownHandle::AreAllPresent()) {
        SignalError(0, 0, 0xe003000a, 0);
        ObjDupProtocol::GetInstance()->ClosePorts();
        return false;
    }
    if (!session->CreateLocalStation()) {
        ObjDupProtocol::GetInstance()->ClosePorts();
        return false;
    }

    DOClassesTable::GetInstance()->CreateIDGenerators();
    {
        DOHandle handle = GetLocalStation();
        StationRef local(handle);
        local.GetObject()->SetState(StationState::Participating);
    }
    session->Describe();
    GetDiscoveryTable()->Publish();
    session->TakeDescription();
    CoreComponents::GetComponents()->GetSessionGroup()->Initialize();
    return true;
}

} // namespace Quazal
