// session_discovery_search.cpp -- looks for sessions in several ways at once, from SessionDiscoveryTable.cpp
#include "session_discovery.h"

#include <wchar.h>

#include "step_sequence_job.h"

namespace Quazal {

// VIEW: the class of delayed_operation_job.cpp that only waits. The names are invented.
class JobWait : public Job {
public:
    JobWait(const String &name, unsigned int milliseconds);                             // 0x4dbdc0
    virtual ~JobWait();
    virtual void Prepare();
};

// Calls a method of an object with an argument when a job is done. The names are invented.
template<class T, class A> class JobMethodHandler : public JobCompletionHandler {
public:
    typedef void (T::*Method)(A argument);

    JobMethodHandler(T *object, Method method, A argument)
        : m_pObject(object), m_method(method), m_argument(argument)
    {
    }
    virtual void OnComplete() { (m_pObject->*m_method)(m_argument); }

private:
    T *m_pObject;                   // +0x04
    Method m_method;                // +0x08
    A m_argument;                   // +0x0c
};

// FAKEMATCH: L"SessionDiscoveryTable.cpp" each time; the original was built without the merging of equal texts
extern const wchar_t g_szSessionDiscoveryTable2[];
// FAKEMATCH: the third L"SessionDiscoveryTable.cpp"
extern const wchar_t g_szSessionDiscoveryTable3[];

// SessionDiscoveryTable::SetCurrent -- the way that offers this session. The name is invented.
bool SessionDiscoveryTable::SetCurrent(SessionDiscovery *discovery)
{
    ScopedLock lock(m_lock);
    m_pCurrent = discovery;
    return true;
}

// SessionDiscoveryTable::SetResults -- where the sessions go that are found. The name is invented.
void SessionDiscoveryTable::SetResults(List<SessionDescription> *results, Filter filter)
{
    ScopedLock lock(m_resultLock);
    m_pResults = results;
    m_filter = filter;
}

// SessionDiscoveryTable::ClearResults -- takes no more sessions. The name is invented.
void SessionDiscoveryTable::ClearResults()
{
    ScopedLock lock(m_resultLock);
    m_pResults = 0;
    m_filter = 0;
}

// SessionDiscoveryTable::CancelSearch -- takes no more sessions. The name is invented.
void SessionDiscoveryTable::CancelSearch(unsigned int)
{
    ScopedLock lock(m_resultLock);
    m_pResults = 0;
    m_filter = 0;
}

// SessionDiscoveryTable::Publish -- offers the session of this program. The name is invented.
void SessionDiscoveryTable::Publish()
{
    ScopedLock lock(m_lock);
    if (m_pCurrent != 0) {
        m_description.SetDiscoveryName(m_pCurrent->GetName());
        m_pCurrent->Publish(&m_description);
    }
}

// SessionDiscoveryTable::Update -- tells of a change of the session. The name is invented.
void SessionDiscoveryTable::Update()
{
    ScopedLock lock(m_lock);
    if (m_pCurrent != 0) {
        m_description.SetDiscoveryName(m_pCurrent->GetName());
        m_pCurrent->Update(&m_description);
    }
}

// SessionDiscoveryTable::Find -- the way with this name, or 0. The name is invented.
SessionDiscovery *SessionDiscoveryTable::Find(const wchar_t *name)
{
    ScopedLock lock(m_lock);
    for (List<SessionDiscovery *>::iterator i = m_discoveries.begin(); i != m_discoveries.end(); ++i) {
        if (_wcsicmp((*i)->GetName(), name) == 0) {
            return *i;
        }
    }
    return 0;
}

// SessionDiscoveryTable::IsBehindNAT -- whether the host of a session has no address of its own. The name is invented.
bool SessionDiscoveryTable::IsBehindNAT(SessionDescription *description)
{
    ScopedLock lock(m_lock);
    wchar_t value[16];
    if (description->GetAttribute(L"BehindNAT", value, 16)) {
        SessionDiscovery *discovery = Find(SessionDescriptionParts::Of(description)->GetDiscoveryName());
        if (discovery != 0) {
            return discovery->IsBehindNAT(SessionDescriptionParts::Of(description)->GetSessionType());
        }
    }
    return false;
}

// SessionDiscoveryTable::Answer -- lets the ways answer a question from the network. The name is invented.
void SessionDiscoveryTable::Answer(EndPoint *endPoint, Buffer *packet, StationURL *sender)
{
    ScopedLock lock(m_lock);
    SessionDiscovery *lan = Find(L"LAN");
    if (lan != 0) {
        lan->Answer(endPoint, packet, sender);
    }
    if (m_pCurrent != 0 && m_pCurrent != lan) {
        m_pCurrent->Answer(endPoint, packet, sender);
    }
}

// SessionDiscoveryTable::~SessionDiscoveryTable -- ends all ways. The name is from the file.
SessionDiscoveryTable::~SessionDiscoveryTable()
{
    List<SessionDiscovery *>::iterator i = m_discoveries.begin();
    while (i != m_discoveries.end()) {
        (*i)->Shutdown();
        ++i;
    }
}

// SessionDiscoveryTable::Select -- chooses a way by its name. The name is invented.
bool SessionDiscoveryTable::Select(const wchar_t *name)
{
    ScopedLock lock(m_lock);
    SessionDiscovery *discovery = Find(name);
    if (discovery != 0) {
        SetCurrent(discovery);
        return true;
    }
    return false;
}

// SessionDiscoveryTable::Remove -- forgets a way. The name is invented.
bool SessionDiscoveryTable::Remove(SessionDiscovery *discovery)
{
    ScopedLock lock(m_lock);
    m_discoveries.remove(discovery);
    return true;
}

// SessionDiscoveryTable::CompleteSearch -- the time is over. The name of the job gives a part of the name.
void SessionDiscoveryTable::CompleteSearch(unsigned int callId)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    CallContext *call = Core::GetInstance()->GetCallContextRegister()->Find(callId);
    if (call != 0 && call->GetState() != CallContext::CallCancelled) {
        List<SessionDiscovery *>::iterator i = m_discoveries.begin();
        while (i != m_discoveries.end()) {
            (*i)->EndSearch();
            ++i;
        }
        ClearResults();
        call->SetState(CallContext::CallSuccess);
    }
}

// SessionDiscoveryTable::Close -- leaves the session. The name is invented.
void SessionDiscoveryTable::Close()
{
    ScopedLock lock(m_lock);
    Select(SessionDescriptionParts::Of(&m_description)->GetDiscoveryName());
    if (m_pCurrent != 0) {
        m_pCurrent->Leave(&m_description);
    }
}

// SessionDiscoveryTable::Search -- looks for sessions for a while. The name of the job gives a part of the name.
bool SessionDiscoveryTable::Search(CallContext *call, List<SessionDescription> *results, Filter filter,
    unsigned int milliseconds)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!call->Begin()) {
        return false;
    }
    call->Register();
    call->SetCancelAction(new (L"SessionDiscoveryTable.cpp", 0x9b) MethodAction<SessionDiscoveryTable, unsigned int>(
        this, &SessionDiscoveryTable::CancelSearch, 0));
    SetResults(results, filter);
    for (List<SessionDiscovery *>::iterator i = m_discoveries.begin(); i != m_discoveries.end(); ++i) {
        (*i)->BeginSearch();
    }
    Job *job = new (g_szSessionDiscoveryTable2, 0x9f) JobWait(L"CompleteFindSession", milliseconds);
    job->SetCompletionHandler(new (g_szSessionDiscoveryTable3, 0xa0)
        JobMethodHandler<SessionDiscoveryTable, unsigned int>(this, &SessionDiscoveryTable::CompleteSearch,
            call->GetRegisterId()));
    Scheduler::GetInstance()->Queue(job, false);
    return true;
}

// SessionDiscoveryTable::SessionDiscoveryTable -- no way is known yet. The name is from the file.
SessionDiscoveryTable::SessionDiscoveryTable()
{
    m_pResults = 0;
    unk_18 = 0;
    m_bJoinAllowed = false;
    m_pCurrent = 0;
    SessionDescriptionParts::Of(&m_description)->SetTable(this);
}

// SessionDiscoveryTable::Add -- takes one more way. The name is invented.
bool SessionDiscoveryTable::Add(SessionDiscovery *discovery, bool select)
{
    ScopedLock lock(m_lock);
    discovery->unk_4dbe80(unk_18);
    discovery->SetTable(this);
    m_discoveries.push_back(discovery);
    if (select) {
        SetCurrent(discovery);
    }
    return true;
}

// SessionDiscoveryTable::OnSessionFound -- keeps a session unless the filter is against it. The name is invented.
void SessionDiscoveryTable::OnSessionFound(const SessionDescription &description)
{
    ScopedLock lock(m_resultLock);
    if (m_pResults != 0) {
        if (m_filter == 0 || m_filter(description)) {
            description.Trace(0x2000);
            m_pResults->push_back(description);
        }
    }
}

} // namespace Quazal
