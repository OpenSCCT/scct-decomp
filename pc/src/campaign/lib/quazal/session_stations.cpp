// session_stations.cpp -- the stations of the session, from Session.cpp
#include "session_class_views.h"

#include <wchar.h>

namespace Quazal {

// Session::CreateLocalStation -- makes the object of this station, the first one of the session. Invented name.
bool Session::CreateLocalStation()
{
    if (s_listener.Get() != 0) {
        s_listener.Get()->Start();
    }
    SessionStation *station = (SessionStation *)StationData::Create(0u);
    station->SetIdentification(Station::s_identification);
    DOHandle handle = station->GetHandle();
    station->m_dsStationState.Set(StationState::CreatingSession);
    station->FindURLs();
    station->Trace(4);
    station->Publish(0xffffffff);
    if (GetLocalStation() == DOHandle(0)) {
        SetLocalStation(handle);
    }
    station->LookForMaster();
    OnStationJoined(handle);
    for (ObjectIterator i(0); !i.IsAtEnd(); i.Advance(false)) {
        DOHandle own = station->GetHandle();
        if (i.GetObject()->GetMaster() == own) {
            i.GetObject()->PollMaster();
        }
    }
    return true;
}

// Session::SynchronizeTermination -- whether a station may leave now. The stations of a session leave in turn.
bool Session::SynchronizeTermination(DOHandle station)
{
    if (!IsADuplicationMaster() || IsMigrating()) {
        return false;
    }
    if (!(m_leavingMaster == DOHandle(0))) {
        StationRef master(m_leavingMaster);
        if (master.IsValid()) {
            return false;
        }
        m_leavingMaster = DOHandle(0);
    }
    if (!(m_lastStation == DOHandle(0))) {
        StationRef last(m_lastStation);
        if (last.IsValid()) {
            return false;
        }
        m_lastStation = DOHandle(0);
    }
    {
        SessionRefereeRef referee(SessionReferee::s_handle);
        SessionReferee *object = referee.GetObject();
        if (!object->IsADuplicationMaster() || object->IsMigrating()) {
            referee.GetObject()->Trace(1);
            Trace(1);
        }
        if (IsSame(station, referee.GetObject()->GetMaster()) && referee.GetObject()->IsElecting()) {
            return false;
        }
    }
    if (station == GetMaster()) {
        List<DOHandle>::iterator i = m_leavingStations.begin();
        while (i != m_leavingStations.end()) {
            StationRef leaving(*i);
            if (leaving.IsValid()) {
                // FAKEMATCH: leaving.GetObject(), which the compiler puts in place here
                Station *object = leaving.IsValid() ? (Station *)leaving.Get() : 0;
                object->Trace(0x1000);
                return false;
            }
            i = m_leavingStations.erase(i);
        }
        m_lastStation = station;
        return true;
    }
    m_leavingStations.push_back(station);
    return true;
}

// Session::RetrieveURLs -- the addresses of a station.
void Session::RetrieveURLs(DOHandle station, List<StationURL> *urls)
{
    StationRef object(station);
    if (object.IsValid()) {
        for (int i = 0; i < StationConnectionInfo::URL_COUNT; i++) {
            StationURL url(object.GetObject()->GetURL(i));
            urls->push_back(url);
        }
    }
}

} // namespace Quazal
