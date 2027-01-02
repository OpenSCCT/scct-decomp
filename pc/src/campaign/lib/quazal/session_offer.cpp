// session_offer.cpp -- what other programs can see of the session, from Session.cpp
#include "session_class_views.h"

#include <wchar.h>

namespace Quazal {

// Session::AddDiscovery -- adds a way to find sessions. The name is invented.
bool Session::AddDiscovery(SessionDiscovery *discovery, bool select)
{
    return GetDiscoveryTable()->Add(discovery, select);
}

// Session::RemoveDiscovery -- removes a way to find sessions. The name is invented.
bool Session::RemoveDiscovery(SessionDiscovery *discovery)
{
    return GetDiscoveryTable()->Remove(discovery);
}

// Session::FindDiscovery -- the way to find sessions with this name. The name is invented.
SessionDiscovery *Session::FindDiscovery(const wchar_t *name)
{
    ScopedLock lock(OfferedSession::Of(GetDiscoveryTable())->GetLock());
    return GetDiscoveryTable()->Find(name);
}

// Session::RemoveObjectMaker -- forgets a function that makes an object of every session. The name is invented.
void Session::RemoveObjectMaker(SessionObjectMaker maker)
{
    List<SessionObjectMaker>::iterator i = s_objectMakers.Get().begin();
    while (i != s_objectMakers.Get().end()) {
        if (*i == maker) {
            i = s_objectMakers.Get().erase(i);
        } else {
            ++i;
        }
    }
}

// Session::GetDescription -- what this station tells about its session. The name is invented.
SessionDescription *Session::GetDescription()
{
    return OfferedSession::Of(GetDiscoveryTable())->GetDescription();
}

// Session::IsSameProduct -- whether a session belongs to this program and a like version. The name is invented.
bool Session::IsSameProduct(const SessionDescription &description)
{
    if (wcscmp(description.GetProduct(), GetDescription()->GetProduct()) != 0) {
        return false;
    }
    return ((GetDescription()->GetLibraryVersion() ^ description.GetLibraryVersion()) & 0xffff0000) ? false : true;
}

// Session::DescribeProgram -- notes the product and the version of the library. The name is invented.
void Session::DescribeProgram()
{
    GetDescription()->SetProduct(AuthenticationInfo::GetProgramName());
    LibraryVersion version;
    GetDescription()->SetVersion(version.GetVersion(), version.GetBuild());
}

// Session::Describe -- notes what other programs can see of the session. The name is invented.
void Session::Describe()
{
    DescribeProgram();
    GetDescription()->SetName(m_dsSessionInfo.GetName());
    OfferedDescription::Of(GetDescription())->SetSessionType(m_dsSessionInfo.GetId());
    StationRef station(GetLocalStation());
    if (station.IsValid()) {
        Station *local = station.GetObject();
        GetDescription()->SetHostUrl(local->GetURL(0));
    }
}

// Session::TakeDescription -- takes what the program has changed in the description. The name is invented.
void Session::TakeDescription()
{
    m_dsSessionInfo.SetId(OfferedDescription::Of(GetDescription())->GetSessionType());
    m_dsSessionDiscoveryDescription.Take();
    DuplicatedObject::Update(&m_dsSessionDiscoveryDescription);
}

// Session::unk_slot_9 -- looks at an operation that has been done.
void Session::unk_slot_9(Operation *operation)
{
    switch (operation->GetKind()) {
    case Operation::KIND_ADD_TO_STORE:
        if (IsADuplicationMaster()) {
            OfferedSession::Of(GetDiscoveryTable())->AllowJoin();
        } else {
            OfferedSession::Of(GetDiscoveryTable())->RefuseJoin();
            m_dsSessionDiscoveryDescription.Publish();
        }
        Describe();
        OfferedDescription::Of(GetDescription())->SetChangeHandler(OnDescriptionChange);
        break;
    case Operation::KIND_CHANGE_MASTER_STATION:
        if (SessionMasterChange::Cast(operation)->ConcernsLocalStation()) {
            if (IsADuplicationMaster()) {
                OfferedSession::Of(GetDiscoveryTable())->AllowJoin();
                Describe();
                GetDiscoveryTable()->Close();
                s_start = Clock::GetNow();
            } else {
                OfferedSession::Of(GetDiscoveryTable())->RefuseJoin();
            }
        }
        break;
    }
}

// Session::AddObjectMaker -- notes a function that makes an object of every session. The name is invented.
void Session::AddObjectMaker(SessionObjectMaker maker)
{
    s_objectMakers.Get().push_back(maker);
}

} // namespace Quazal
