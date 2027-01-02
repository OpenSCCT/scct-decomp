// session_joining.cpp -- how a program finds and joins a session, from Session.cpp
#include "session_class_views.h"

#include <wchar.h>

namespace Quazal {

// Results of the job that joins a session.
enum JoinResult { JOIN_FAILED = 2, JOIN_DENIED = 3 };

// Is -- whether a result has this code. The name is invented.
inline bool Is(const Result &result, const JoinResult &code)                            // 0x4806f0
{
    return result == (ResultCode)code;
}

// Session::Join -- starts to join a session and says how it ended, or goes on in the background with a context.
bool Session::Join(CallContext *context, const List<StationURL> &urls)
{
    if (context == 0) {
        CallContext call;
        if (!Join(&call, urls)) {
            return false;
        }
        call.Wait(CallContext::FOREVER);
        if (Is(call.GetResult(), JOIN_DENIED)) {
            SignalError(0, 0, 0xe0030011, 0);
            return false;
        }
        if (Is(call.GetResult(), JOIN_FAILED)) {
            SignalError(0, 0, 0xe0030012, 0);
            return false;
        }
        return true;
    }
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (context->Begin()) {
        context->Register();
        if (WellKnownHandle::IsAnyPresent()) {
            SignalError(0, 0, 0xe003000b, 0);
            context->SetState(CallContext::CallFailure);
        } else if (!ObjDupProtocol::GetInstance()->OpenPort()) {
            Log::Printf(LOG_CRITICAL, L"JoinSession - The ObjDupProtocol cannot be started");
            context->SetState(CallContext::CallFailure);
        } else {
            Scheduler::GetInstance()->Queue(new (L"Session.cpp", 0x19a) JobJoinSession(urls, context->GetRegisterId()),
                false);
            return true;
        }
    }
    return false;
}

// Session::Join -- joins the session with these addresses and waits for the end.
bool Session::Join(const List<StationURL> &urls)
{
    return Join(0, urls);
}

// Session::Join -- joins the session with this address and waits for the end.
bool Session::Join(const StationURL &url)
{
    List<StationURL> urls;
    urls.push_back(url);
    return Join(0, urls);
}

// Session::Join -- joins the session with this address in the background.
bool Session::Join(CallContext *context, const StationURL &url)
{
    List<StationURL> urls;
    urls.push_back(url);
    return Join(context, urls);
}

// Session::Join -- joins a session that was found and waits for the end.
bool Session::Join(SessionDescription *description)
{
    if (description == 0) {
        SignalError(0, 0, 0xe0000016, 0);
        return false;
    }
    if (ObjDupProtocol::GetInstance() == 0) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    List<StationURL> urls;
    {
        StationURL url(description->GetHostUrl());
        urls.push_back(url);
    }
    if (GetDiscoveryTable()->IsBehindNAT(description)) {
        SessionTransport *transport = SessionTransports::GetCurrent()->Find(L"prudp");
        transport->SetOption(SessionTransport::OPTION_CONNECT_DIRECTLY, false);
    }
    return Join(0, urls);
}

// Session::Join -- joins the session of the computer with this address.
bool Session::Join(const wchar_t *address)
{
    if (ObjDupProtocol::GetInstance() == 0) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    StationURL url;
    url.SetKind(StationURL::KIND_PRUDP);
    url.SetAddress(address);
    url.SetPort(WellKnownPort::GetInstance()->Get());
    url.SetStream(1);
    url.SetStreamID(1);
    List<StationURL> urls;
    urls.push_back(url);
    return Join(0, urls);
}

// Session::SetWellKnownPort -- the port that other programs know. The name is invented.
void Session::SetWellKnownPort(unsigned short port)
{
    WellKnownPort::GetInstance()->Set(port);
}

// Session::Search -- looks for sessions in the background. The name is invented.
bool Session::Search(CallContext *context, List<SessionDescription> *results, bool onlySameProduct,
    unsigned int milliseconds)
{
    if (GetRole() != ROLE_NONE) {
        SignalError(0, 0, 0xe0030018, 0);
        return false;
    }
    if (results == 0) {
        SignalError(0, 0, 0xe0000016, 0);
        return false;
    }
    if (!ObjDupProtocol::GetInstance()->HasPort()) {
        ObjDupProtocol::GetInstance()->OpenPort();
        context->AddAction(new (L"Session.cpp", 0x27a) MethodAction<SessionProtocol, int>(SessionProtocol::GetInstance(),
            &SessionProtocol::OnSearchEnd, 0), false, true);
    }
    return GetDiscoveryTable()->Search(context, results, onlySameProduct ? IsSameProduct : 0, milliseconds);
}

// Session::Search -- looks for sessions and waits for the end. Gives the number of sessions. The name is invented.
unsigned int Session::Search(List<SessionDescription> *results, bool onlySameProduct, unsigned int milliseconds)
{
    CallContext call;
    if (!Search(&call, results, onlySameProduct, milliseconds)) {
        return 0;
    }
    call.Wait(CallContext::FOREVER);
    return results->size();
}

// Session::Create -- makes a session that other programs find at this port. The name is invented.
bool Session::Create(const wchar_t *name, unsigned short port)
{
    if (port == 0) {
        SignalError(0, 0, 0xe0000016, 0);
        return false;
    }
    SetWellKnownPort(port);
    return Create(name, true);
}

// Session::Find -- looks for a session with this name. The name is invented.
bool Session::Find(const wchar_t *name, SessionDescription *description, unsigned int milliseconds)
{
    List<SessionDescription> sessions;
    Search(&sessions, true, milliseconds);
    for (List<SessionDescription>::iterator i = sessions.begin(); i != sessions.end(); ++i) {
        if (wcscmp((*i).GetName(), name) == 0) {
            *description = *i;
            return true;
        }
    }
    return false;
}

// Session::GetFirst -- the session that was found first. The name is invented.
SessionDescription *Session::GetFirst(List<SessionDescription> *descriptions)
{
    return &descriptions->front();
}

// Session::JoinOrCreate -- joins a session in the network, or makes one where there is none. The name is invented.
bool Session::JoinOrCreate(void (*beforeCreation)(), DescriptionChoice choose)
{
    List<SessionDescription> sessions;
    SessionDescription *description = 0;
    if (Search(&sessions, true, 1000) != 0) {
        description = choose != 0 ? choose(&sessions) : GetFirst(&sessions);
    }
    if (description == 0) {
        if (beforeCreation != 0) {
            beforeCreation();
        }
        if (!Create(0, true)) {
            return false;
        }
    } else if (!Join(description)) {
        return false;
    }
    return true;
}

} // namespace Quazal
