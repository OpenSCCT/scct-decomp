// object_duplication_protocol.cpp -- the messages about duplicated objects, from ObjDupProtocol.cpp
#include <stdio.h>

#include "authentication_info.h"
#include "bundling_policy.h"
#include "clock.h"
#include "duplication_protocol.h"
#include "fetch_context.h"
#include "job_join_session.h"
#include "job_process_join_request.h"
#include "job_process_message.h"
#include "job_scheduler.h"
#include "log.h"
#include "message_sink.h"
#include "network_control.h"
#include "obj_dup_protocol.h"
#include "object_directory.h"
#include "protocol.h"
#include "remote_call.h"
#include "root_transport.h"
#include "session_definition.h"
#include "selection.h"
#include "station_definition.h"
#include "station_manager.h"
#include "transport_protocol.h"

namespace Quazal {

// ObjDupProtocol::ObjDupProtocol -- starts without a port.
ObjDupProtocol::ObjDupProtocol()
{
    m_bHasBackupPort = false;
    m_bHasWellKnownPort = false;
    m_context = Context::GetCurrent();
    unk_28 = 0;
    m_flags = 0;
    m_pJoinJob = 0;
    m_wellKnownPort = 0;
    m_backupPort = 0;
    m_requiredFlags = 7;
}

// ObjDupProtocol::OnFault -- deals with a connection that has failed. The name is a guess.
void ObjDupProtocol::OnFault(EndPoint *endPoint, int)
{
    Context::SetCurrent(m_context);
    m_participants.Remove(endPoint);
    if (endPoint->GetStation() != DOHandle(0)) {
        ProcessFault(endPoint->GetStation());
    }
}

// ObjDupProtocol::OnConnected -- does nothing but switch to the context. The name is a guess.
void ObjDupProtocol::OnConnected(EndPoint *)
{
    Context::SetCurrent(m_context);
}

// ObjDupProtocol::OnDisconnected -- forgets a station that took part. The name is a guess.
void ObjDupProtocol::OnDisconnected(EndPoint *endPoint)
{
    Context::SetCurrent(m_context);
    m_participants.Remove(endPoint);
}

// ObjDupProtocol::ProcessParticipants -- passes the list of the participants on to the job that joins. The name
// is invented.
void ObjDupProtocol::ProcessParticipants(Message *message)
{
    if (m_pJoinJob != 0) {
        bool known;
        *message >> known;
        m_pJoinJob->OnParticipants(message, known);
    }
}

// ObjDupProtocol::ReceiveUpdate -- a data set of an object has changed. The name is invented.
bool ObjDupProtocol::ReceiveUpdate(Message *message, bool dispatch, bool trace, String *text)
{
    unsigned int value;
    *message >> value;
    DOHandle handle(value);
    unsigned char dataSet;
    message->Extract(&dataSet, 1);
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"UPDATE message for object %s %x, dataset %d", handle.GetClassName(), handle.GetValue(),
            dataSet);
        *text = buffer;
    }
    if (dispatch) {
        DuplicatedObject::ReceiveDataSet(message, value, dataSet);
    }
    return true;
}

// Runs a remote call again that its method has put off. The name of the job names the class.
class ExecuteDelayedRMC : public Job {
public:
    ExecuteDelayedRMC(CallMethodOperation *operation, Message *message)                 // 0x4a77e0
        : Job(L"ExecuteDelayedRMC")
    {
        m_pOperation = operation;
        m_pMessage = message;
    }
    virtual ~ExecuteDelayedRMC()                                                        // slot 0: 0x4a78a0
    {
        delete m_pOperation;
        delete m_pMessage;
    }
    virtual void Prepare();                                                             // slot 3: 0x4a7830
    virtual void Execute() { SetState(Complete); }                                      // slot 6
    virtual bool IsReady() { return false; }                                            // slot 7

private:
    CallMethodOperation *m_pOperation;      // +0x64
    Message *m_pMessage;            // +0x68
};

// ExecuteDelayedRMC::Prepare -- runs the call and waits again if it is put off once more.
void ExecuteDelayedRMC::Prepare()
{
    unsigned int position = m_pMessage->GetPosition();
    m_pOperation->Execute();
    if (!m_pOperation->IsPostponed()) {
        m_pOperation->SendReply();
        return;
    }
    m_pMessage->SetPosition(position);
    m_pOperation->DeleteReply();
    SetState(Waiting);
    SetDelay(m_pOperation->GetPostponement());
}

// ObjDupProtocol::HasPort -- whether this station can be reached. The name is invented.
bool ObjDupProtocol::HasPort() const
{
    return m_bHasWellKnownPort || m_bHasBackupPort;
}

// ObjDupProtocol::GetTypeName -- the name of a kind of message for the trace. The name is invented.
String ObjDupProtocol::GetTypeName(unsigned int type)
{
    String name;
    switch (type) {
    case JOIN_REQUEST:
        name = L"JOIN_REQUEST";
        break;
    case JOIN_RESPONSE:
        name = L"JOIN_RESPONSE";
        break;
    case UPDATE:
        name = L"UPDATE";
        break;
    case DELETE_OBJECT:
        name = L"DELETE";
        break;
    case ACTION:
        name = L"ACTION";
        break;
    case CALL_OUTCOME:
        name = L"CALL_OUTCOME";
        break;
    case RMC_CALL:
        name = L"RMC_CALL";
        break;
    case RMC_RESPONSE:
        name = L"RMC_RESPONSE";
        break;
    case ROUTE:
        name = L"ROUTE";
        break;
    case FETCH:
        name = L"FETCH";
        break;
    case IGNORE_MESSAGE:
        name = L"IGNORE";
        break;
    case END_OF_STREAM:
        name = L"EOS";
        break;
    case BUNDLE:
        name = L"BUNDLE";
        break;
    case DO_PROTOCOL:
        name = L"DOPROTOCOL";
        break;
    case GET_PARTICIPANTS_REQUEST:
        name = L"GET_PARTICIPANTS_REQUEST";
        break;
    case GET_PARTICIPANTS_RESPONSE:
        name = L"GET_PARTICIPANTS_REQUEST";
        break;
    default:
        name = L"UNDEFINED";
        break;
    }
    return name;
}

// ObjDupProtocol::Process -- reads the kind of a message and deals with it. The name is invented.
bool ObjDupProtocol::Process(Message *message, bool dispatch, String *text)
{
    unsigned char type = 0;
    message->Rewind();
    *message >> type;
    return Process(message, type, dispatch, text);
}

// ObjDupProtocol::ReceiveParticipants -- the answer to the question who takes part. The name is invented.
bool ObjDupProtocol::ReceiveParticipants(Message *message, bool dispatch, bool trace, String *text)
{
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"GET_PARTICIPANTS_RESPONSE message.");
        *text = buffer;
    }
    if (dispatch) {
        ProcessParticipants(message);
    }
    return true;
}

// ObjDupProtocol::ProcessJoinResponse -- tells the job that joins what the master has decided. The name is
// invented.
void ObjDupProtocol::ProcessJoinResponse(Message *message, const unsigned char &answer)
{
    if (m_pJoinJob != 0) {
        if (answer == 1) {
            DOHandle station;
            DOHandle master;
            *message >> station;
            *message >> master;
            StationManager::GetInstance()->ReadStations(message);
            if ((m_flags & 4) != 0) {
                MessageSink::GetInstance()->OnJoined(message);
            }
            m_pJoinJob->OnAccepted(answer, station, master);
        } else {
            m_pJoinJob->OnRefused(answer);
        }
    }
}

// ObjDupProtocol::Describe -- the name of the kind of a message. The name is invented.
String ObjDupProtocol::Describe(Message *message)
{
    unsigned int position = message->GetPosition();
    message->Rewind();
    unsigned char type = 0;
    *message >> type;
    message->SetPosition(position);
    return GetTypeName(type);
}

// ObjDupProtocol::ReceiveJoinResponse -- the answer to the question of this station to join. The name is
// invented.
bool ObjDupProtocol::ReceiveJoinResponse(Message *message, bool dispatch, bool trace, String *text)
{
    unsigned char answer;
    *message >> answer;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"JOIN_RESPONSE message. Response is %d", answer);
        *text = buffer;
    }
    if (dispatch) {
        ProcessJoinResponse(message, answer);
    }
    return true;
}

// ObjDupProtocol::ProcessAction -- calls a method of an object. The name is invented.
void ObjDupProtocol::ProcessAction(Message *message, const RootRef &object, const unsigned short &method)
{
    DOClass *objectClass = object.GetObject()->GetClass();
    objectClass->DispatchMessage(object.GetObject(), method, message);
}

// ObjDupProtocol::ProcessEndOfStream -- notes that a station sends nothing more. The name is invented.
void ObjDupProtocol::ProcessEndOfStream(const DOHandle &handle)
{
    StationRef station(handle);
    if (station.IsValid()) {
        station.GetObject()->SetEndOfStream();
    }
}

// ObjDupProtocol::ReceiveAction -- a method of an object is to be called. The name is invented.
bool ObjDupProtocol::ReceiveAction(Message *message, bool dispatch, bool trace, String *text)
{
    unsigned int value;
    *message >> value;
    DOHandle handle(value);
    RootRef object(handle);
    bool found = dispatch;
    if (!object.IsValid()) {
        found = false;
    } else if (object.Get() == 0) {
        found = false;
    }
    unsigned short method;
    message->Extract(&method, 1);
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"ACTION message for object %s %x. MethodID: %d", handle.GetClassName(),
            handle.GetValue(), method);
        *text = buffer;
    }
    if (found) {
        ProcessAction(message, object, method);
    }
    return true;
}

// ObjDupProtocol::ReceiveEndOfStream -- a station sends nothing more. The name is invented.
bool ObjDupProtocol::ReceiveEndOfStream(Message *message, bool dispatch, bool trace, String *text)
{
    DOHandle station;
    *message >> station;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"EOS message for station %x", station.GetValue());
        *text = buffer;
    }
    if (dispatch) {
        ProcessEndOfStream(station);
    }
    return true;
}

// ObjDupProtocol::MakeMessage -- a message of a kind. The name is invented.
Message *ObjDupProtocol::MakeMessage(unsigned char type)
{
    Message *message = NetworkControl::GetCurrent()->GetTransportProtocol()->NewMessage();
    *message << type;
    return message;
}

// ObjDupProtocol::DeleteMessage -- deletes a message of the transport layer. The name is invented.
void ObjDupProtocol::DeleteMessage(Message *message)
{
    NetworkControl::GetCurrent()->GetTransportProtocol()->DeleteMessage(message);
}

// ObjDupProtocol::QueueMessage -- has a job deal with a message. The name is invented.
void ObjDupProtocol::QueueMessage(Message *message, unsigned int source, EndPoint *endPoint, bool first)
{
    Time now = Clock::GetLocalTime();
    message->SetTime(now);
    message->SetSourceStation(source);
    message->SetSource(endPoint);
    JobProcessMessage *job = new (L"ObjDupProtocol.cpp", 0xae) JobProcessMessage(this, message);
    Scheduler::GetInstance()->Queue(job, first);
}

// ObjDupProtocol::Send -- sends a message to the other end of a connection.
Result ObjDupProtocol::Send(EndPoint *endPoint, Message *message, unsigned int flags)
{
    Buffer *packet = NetworkControl::GetCurrent()->GetTransportProtocol()->MakePacket(message);
    Result result = endPoint->Send(packet, flags);
    NetworkControl::GetCurrent()->GetTransportProtocol()->ReleasePacket(packet);
    return result;
}

// ObjDupProtocol::MakeCreation -- a message with a new object. The name is invented.
Message *ObjDupProtocol::MakeCreation()
{
    return MakeMessage(DO_PROTOCOL);
}

// ObjDupProtocol::ReceiveDOProtocol -- passes a message on to the protocols of the program. The name is
// invented.
bool ObjDupProtocol::ReceiveDOProtocol(Message *message)
{
    EndPoint *endPoint = (EndPoint *)message->GetMessageSource();
    Message reply;
    ProtocolRequestBroker *broker = NetworkControl::GetCurrent()->GetProtocolBroker();
    ProtocolOperation operation;
    ProtocolScope scope(broker->GetCallbacks(), &operation);
    bool handled;
    broker->Dispatch(NetworkControl::GetCurrent()->GetServerProtocol(), message, &reply, &handled, endPoint);
    return true;
}

// ObjDupProtocol::MakeGetParticipantsRequest -- asks who takes part. The name is invented.
Message *ObjDupProtocol::MakeGetParticipantsRequest()
{
    return MakeMessage(GET_PARTICIPANTS_REQUEST);
}

// ObjDupProtocol::MakeGetParticipantsResponse -- begins the list of who takes part. The name is invented.
Message *ObjDupProtocol::MakeGetParticipantsResponse()
{
    return MakeMessage(GET_PARTICIPANTS_RESPONSE);
}

// ObjDupProtocol::MakeJoinRequest -- asks to be let into the session. The name is invented.
Message *ObjDupProtocol::MakeJoinRequest()
{
    Message *message = MakeMessage(JOIN_REQUEST);
    AuthenticationInfo info;
    info.Write(message);
    Station::s_identification.Write(message, 0, true);
    return message;
}

// ObjDupProtocol::ProcessJoinRequest -- has a job decide about a station that wants to join. The name is
// invented.
void ObjDupProtocol::ProcessJoinRequest(EndPoint *endPoint, AuthenticationInfo *info,
    StationIdentification *identification)
{
    JobProcessJoinRequest *job = new (L"ObjDupProtocol.cpp", 0x1b9) JobProcessJoinRequest(endPoint, info,
        identification);
    Scheduler::GetInstance()->Queue(job, false);
}

// ObjDupProtocol::MakeJoinResponse -- the answer to a station that wants to join. The name is invented.
Message *ObjDupProtocol::MakeJoinResponse(unsigned char answer)
{
    Message *message = MakeMessage(JOIN_RESPONSE);
    *message << answer;
    return message;
}

// ObjDupProtocol::MakeUpdate -- begins a message with a changed data set. The name is invented.
Message *ObjDupProtocol::MakeUpdate(const DOHandle &handle, const unsigned char &dataSet)
{
    Message *message = MakeMessage(UPDATE);
    message->Append((const unsigned int *)&handle, 1);
    message->Append(&dataSet, 1);
    return message;
}

// ObjDupProtocol::MakeDelete -- a message about an object that no longer exists. The name is invented.
Message *ObjDupProtocol::MakeDelete(DOHandle object)
{
    Message *message = MakeMessage(DELETE_OBJECT);
    *message << object;
    return message;
}

// ObjDupProtocol::ProcessDelete -- removes the copy of an object that no longer exists. The name is invented.
void ObjDupProtocol::ProcessDelete(DOHandle source, DOHandle handle)
{
    RootRef object(handle);
    if (object.IsValid()) {
        ScopedLock lock(Scheduler::GetDispatchLock());
        if (object.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
            if (!object.GetObject()->IsADuplicationMaster()) {
                object.GetObject()->RemoveFromStore(source, true, false);
            }
        }
    }
}

// ObjDupProtocol::MakeCall -- begins the call of a method of an object. The name is invented.
Message *ObjDupProtocol::MakeCall(const DOHandle &handle, const unsigned short &method)
{
    Message *message = MakeMessage(ACTION);
    handle.Write(message, 0);
    message->Append(&method, 1);
    return message;
}

// ObjDupProtocol::MakeMethodCall -- begins a remote call and notes that its answer is awaited. The name is
// invented.
Message *ObjDupProtocol::MakeMethodCall(RMCContext *context)
{
    m_callRegister.Add(context);
    Message *message = MakeMessage(RMC_CALL);
    context->unk_slot_8(0x100000);
    *message << context->GetId();
    *message << context->GetFlags();
    AppendHandle(message, context->GetCaller());
    AppendHandle(message, context->DOCallContext::GetTarget());
    *message << context->GetMethod();
    return message;
}

// ObjDupProtocol::ProcessMethodCall -- carries out a remote call. The name is invented.
bool ObjDupProtocol::ProcessMethodCall(Message *message, const unsigned short &callId, const DOHandle &caller,
    const unsigned int &flags, const DOHandle &target, const unsigned short &method)
{
    CallMethodOperation *operation = new (L"ObjDupProtocol.cpp", 0x2a0) CallMethodOperation(callId, caller, flags,
        target, method, message);
    unsigned int position = message->GetPosition();
    operation->Execute();
    if (!operation->IsPostponed()) {
        if ((flags & DOCallContext::FLAG_ONE_WAY) != 0) {
            operation->DeleteReply();
        } else {
            operation->SendReply();
        }
        delete operation;
        return true;
    }
    operation->DeleteReply();
    message->SetPosition(position);
    ExecuteDelayedRMC *job = new (L"ObjDupProtocol.cpp", 0x2ae) ExecuteDelayedRMC(operation, message);
    Scheduler::GetInstance()->Queue(job, false);
    return false;
}

// ObjDupProtocol::MakeReply -- begins the answer to a remote call. The name is invented.
Message *ObjDupProtocol::MakeReply(CallMethodOperation *operation)
{
    Message *message = MakeMessage(RMC_RESPONSE);
    operation->unk_4a22b0(0x100000);
    *message << operation->GetCallId();
    return message;
}

// ObjDupProtocol::MakeRoute -- wraps a message that another station is to pass on. The name is invented.
Message *ObjDupProtocol::MakeRoute(DOHandle target, const Message &content)
{
    Message *message = MakeMessage(ROUTE);
    DOHandle source = GetLocalStation();
    *message << target;
    *message << source;
    *message << content;
    return message;
}

// ObjDupProtocol::ProcessRoute -- passes a message on to the station it is meant for. The name is invented.
void ObjDupProtocol::ProcessRoute(const DOHandle &target, const DOHandle &source, Message *message)
{
    StationRef station;
    if (Session::GetRole() == Session::ROLE_MASTER) {
        station = StationRef(target);
    } else {
        station = StationRef(target);
        StationManager::GetInstance()->unk_4ae4d0(&station, DOHandle(0));
    }
    if (station.IsValid() && station.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
        station.GetObject()->Send(message, 1);
        return;
    }
    if (Session::GetRole() == Session::ROLE_MASTER) {
        StationRef sender(source);
        if (sender.IsValid()) {
            Message *reply = MakeDelete(target);
            sender.GetObject()->Send(reply, 1);
            delete reply;
        }
    }
}

// ObjDupProtocol::MakeFetch -- asks for a copy of an object. The name is invented.
Message *ObjDupProtocol::MakeFetch(FetchContext *context)
{
    Message *message = MakeMessage(FETCH);
    context->unk_slot_8(0x100000);
    *message << context->GetId();
    AppendHandle(message, context->GetTarget());
    *message << GetLocalStation().GetValue();
    return message;
}

// ObjDupProtocol::MakeOutcome -- tells how a call has ended. The name is invented.
Message *ObjDupProtocol::MakeOutcome(unsigned short callId, ResultCode code)
{
    Message *message = MakeMessage(CALL_OUTCOME);
    *message << callId;
    *message << (int)code;
    return message;
}

// ObjDupProtocol::MakeEndOfStream -- tells that a station sends nothing more. The name is invented.
Message *ObjDupProtocol::MakeEndOfStream(DOHandle station)
{
    Message *message = MakeMessage(END_OF_STREAM);
    *message << station;
    return message;
}

// ObjDupProtocol::QueueEndOfStream -- acts as if a station had told that it sends nothing more. The name is
// invented.
void ObjDupProtocol::QueueEndOfStream(DOHandle station)
{
    Message *message = MakeEndOfStream(station);
    QueueMessage(message, GetLocalStation().GetValue(), 0, false);
}

// ObjDupProtocol::GetInstance -- the protocol of the current context. The name is invented.
ObjDupProtocol *ObjDupProtocol::GetInstance()
{
    return NetworkControl::GetCurrent()->GetObjDupProtocol();
}

// ObjDupProtocol::OpenWellKnownPort -- makes this station reachable at the port that all know. The name is
// invented.
bool ObjDupProtocol::OpenWellKnownPort()
{
    RootTransport::GetInstance();
    Transport *transport = RootTransport::GetTransport();
    if (transport->Open(RootTransport::GetWellKnownPort(), 0, true, 0)) {
        m_wellKnownPort = RootTransport::GetInstance()->GetWellKnownPort();
        if (!NetworkControl::GetCurrent()->GetTransportProtocol()->GetConnectionManager()->IsOpen()) {
            NetworkControl::GetCurrent()->GetTransportProtocol()->GetConnectionManager()->Open(1, 0);
        }
        m_bHasWellKnownPort = true;
    }
    return m_bHasWellKnownPort;
}

// ObjDupProtocol::OpenBackupPort -- makes this station reachable at any free port. The name is invented.
bool ObjDupProtocol::OpenBackupPort()
{
    if (RootTransport::GetTransport()->Open(0, &m_backupPort, true, 0)) {
        if (!NetworkControl::GetCurrent()->GetTransportProtocol()->GetConnectionManager()->IsOpen()) {
            NetworkControl::GetCurrent()->GetTransportProtocol()->GetConnectionManager()->Open(1, 0);
        }
        m_bHasBackupPort = true;
    }
    if (!m_bHasBackupPort) {
        SignalError(0, 0, 0xe0030019, 0);
    }
    return m_bHasBackupPort;
}

// ObjDupProtocol::ClosePorts -- makes this station unreachable. The name is invented.
void ObjDupProtocol::ClosePorts()
{
    if (NetworkControl::GetCurrent()->GetTransportProtocol()->GetConnectionManager()->IsOpen()) {
        NetworkControl::GetCurrent()->GetTransportProtocol()->GetConnectionManager()->Close();
    }
    if (m_bHasWellKnownPort) {
        RootTransport::GetTransport()->Close(m_wellKnownPort);
        m_bHasWellKnownPort = false;
    }
    if (m_bHasBackupPort) {
        RootTransport::GetTransport()->Close(m_backupPort);
        m_bHasBackupPort = false;
    }
    m_callRegister.Cancel();
}

// ObjDupProtocol::GetTransportProtocol -- what sends the messages of the current context. The name is invented.
TransportProtocol *ObjDupProtocol::GetTransportProtocol()
{
    return NetworkControl::GetCurrent()->GetTransportProtocol();
}

// ObjDupProtocol::Receive -- has a job deal with the message in a packet. The name is invented.
void ObjDupProtocol::Receive(EndPoint *endPoint, Buffer *packet)
{
    Context::SetCurrent(m_context);
    Message *message = NetworkControl::GetCurrent()->GetTransportProtocol()->OpenPacket(packet);
    if (message != 0) {
        QueueMessage(message, (endPoint != 0 ? endPoint->GetStation() : GetLocalStation()).GetValue(), endPoint,
            false);
    }
}

// ObjDupProtocol::Send -- sends a message to a station, maybe together with others.
Result ObjDupProtocol::Send(Station *station, Message *message, unsigned int flags)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (BundlingPolicy::GetInstance()->IsActive()) {
        return BundlingPolicy::GetInstance()->Send(station, message, flags);
    }
    EndPoint *endPoint = station->GetEndPoint();
    return Send(endPoint, message, flags);
}

// ObjDupProtocol::SendParticipants -- answers the question who takes part. The name is invented.
void ObjDupProtocol::SendParticipants(EndPoint *endPoint, Message *request)
{
    Message *message = MakeMessage(GET_PARTICIPANTS_RESPONSE);
    if (Session::IsOpen()) {
        *message << true;
        m_participants.Write(message);
        m_participants.Add(endPoint, request);
    } else {
        *message << false;
    }
    Send(endPoint, message, 1);
    delete message;
}

// ObjDupProtocol::ReceiveJoinRequest -- a station wants to join. The name is invented.
bool ObjDupProtocol::ReceiveJoinRequest(Message *message, bool dispatch, bool trace, String *text)
{
    EndPoint *endPoint = (EndPoint *)message->GetMessageSource();
    String description;
    AuthenticationInfo *info = new (L"ObjDupProtocol.cpp", 0x1a4) AuthenticationInfo;
    info->Read(message, trace, &description);
    StationIdentification *identification = new (L"ObjDupProtocol.cpp", 0x1a7) StationIdentification;
    identification->Read(message);
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"JOIN_REQUEST message. %s", description.GetText());
        *text = buffer;
    }
    if (dispatch) {
        ProcessJoinRequest(endPoint, info, identification);
    } else {
        delete identification;
        delete info;
    }
    return true;
}

// ObjDupProtocol::ReceiveDelete -- an object no longer exists. The name is invented.
bool ObjDupProtocol::ReceiveDelete(Message *message, bool dispatch, bool trace, String *text)
{
    DOHandle handle;
    *message >> handle;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"DELETE message for object %s %x", handle.GetClassName(), handle.GetValue());
        *text = buffer;
    }
    if (dispatch) {
        ProcessDelete(message->GetSource(), handle);
    }
    return true;
}

// ObjDupProtocol::ReceiveMethodCall -- another station calls a method of an object. The name is invented.
bool ObjDupProtocol::ReceiveMethodCall(Message *message, bool dispatch, bool trace, String *text)
{
    unsigned short callId;
    unsigned int flags = 0;
    DOHandle caller;
    DOHandle target;
    unsigned short method;
    *message >> callId;
    *message >> flags;
    *message >> caller;
    *message >> target;
    *message >> method;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"RMC_CALL message RMC_ID: %d, Flags: %d, Source: %x, TargetObject: %x, MethodID: %d",
            callId, flags, caller.GetValue(), target.GetValue(), method);
        *text = buffer;
    }
    if (dispatch) {
        return ProcessMethodCall(message, callId, caller, flags, target, method);
    }
    return true;
}

// ObjDupProtocol::ReceiveRoute -- a message that is meant for another station. The name is invented.
bool ObjDupProtocol::ReceiveRoute(Message *message, bool dispatch, bool trace, String *text)
{
    DOHandle target;
    DOHandle source;
    Message content;
    *message >> target;
    *message >> source;
    *message >> content;
    if (trace) {
        String description;
        unsigned char type = 0;
        content.Rewind();
        content >> type;
        Process(&content, type, false, &description);
        wchar_t buffer[300];
        swprintf(buffer, L"ROUTE message. TargetStation: %x. SourceStation: %x.  OriginalMessage: %s",
            target.GetValue(), source.GetValue(), description.GetText());
        *text = buffer;
    }
    if (dispatch) {
        ProcessRoute(target, source, &content);
    }
    return true;
}

// ObjDupProtocol::ProcessFetch -- gives another station a copy of an object. The name is invented.
void ObjDupProtocol::ProcessFetch(const DOHandle &handle, const DOHandle &station, const unsigned short &callId)
{
    DORefOf<RootDO, RootDOClass> object(handle);
    ResultCode code;
    if (object.IsValid() && object.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
        RootDO *found = object.GetObject();
        if (found->AddDuplicaLocation(station, station, 1, DOHandle(0))) {
            return;
        }
        code = RESULT_ACCESS_DENIED;
    } else {
        code = RESULT_OBJECT_NOT_FOUND;
    }
    StationRef asker(station);
    Message *message = MakeOutcome(callId, code);
    asker.GetObject()->Send(message, 1);
    delete message;
}

// ObjDupProtocol::MakeMigration -- begins the message that makes another station the master of an object.
Message *ObjDupProtocol::MakeMigration(MigrationContext *context)
{
    m_callRegister.Add(context);
    Message *message = MakeCreation();
    DuplicationProtocol protocol;
    List<DOHandle> duplicas;
    context->GetObject()->GetDuplicaHandles(&duplicas);
    unsigned short callId = context->GetId();
    unsigned char generation = context->GetGeneration();
    DOHandle station = context->GetStation();
    DOHandle object = context->GetTarget();
    DuplicationProtocol::WriteMigration(&protocol, message, callId, GetLocalStation(), object, station, generation,
        &duplicas);
    return message;
}

// ObjDupProtocol::MayUseWellKnownPort -- whether no other station of this machine has a lower number. The name
// is a guess.
bool ObjDupProtocol::MayUseWellKnownPort()
{
    if (m_bHasWellKnownPort) {
        return false;
    }
    StationRef local(GetLocalStation());
    if (!local.IsValid()) {
        return false;
    }
    StationIterator station(1);
    while (!station.IsAtEnd()) {
        if (((Station *)station.GetObject())->GetMachineUID() == local.GetObject()->GetMachineUID()
            && station.GetObject()->GetHandle().GetValue() < local.GetObject()->GetHandle().GetValue()) {
            return false;
        }
        station.Advance(false);
    }
    return true;
}

// ObjDupProtocol::OpenPort -- makes this station reachable. The name is invented.
bool ObjDupProtocol::OpenPort()
{
    if (HasPort()) {
        return true;
    }
    if (OpenWellKnownPort()) {
        return true;
    }
    return OpenBackupPort();
}

// CallTable::Find -- the call with this number, which the caller has to release. The name is invented.
DOCallContext *CallTable::Find(unsigned short id)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    DOCallContext *call = Get(id);
    if (call != 0) {
        call->AddReference();
    }
    return call;
}

// ObjDupProtocol::ReceiveGetParticipants -- a station asks who takes part. The name is invented.
bool ObjDupProtocol::ReceiveGetParticipants(Message *message, bool dispatch, bool trace, String *text)
{
    EndPoint *endPoint = (EndPoint *)message->GetMessageSource();
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"GET_PARTICIPANTS_REQUEST message.");
        *text = buffer;
    }
    if (dispatch) {
        SendParticipants(endPoint, message);
    }
    return true;
}

// ObjDupProtocol::ProcessReply -- gives the answer to the call that waits for it. The name is invented.
void ObjDupProtocol::ProcessReply(Message *message, const unsigned short &callId)
{
    DOCallContext *call = m_callRegister.Find(callId);
    if (call != 0) {
        call->unk_slot_8(0x100000);
        DOCallContext::Response response;
        response.message = message;
        call->ProcessResponse(response);
        call->ReleaseReference();
    }
}

// ObjDupProtocol::ReceiveFetch -- a station wants a copy of an object. The name is invented.
bool ObjDupProtocol::ReceiveFetch(Message *message, bool dispatch, bool trace, String *text)
{
    unsigned short callId;
    DOHandle object;
    DOHandle station;
    *message >> callId;
    *message >> object;
    *message >> station;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"FETCH message for object %s %x, SourceStation: %x", object.GetClassName(),
            object.GetValue(), station.GetValue());
        *text = buffer;
    }
    if (dispatch) {
        ProcessFetch(object, station, callId);
    }
    return true;
}

// ObjDupProtocol::ProcessOutcome -- ends the call that waits for a station. The name is invented.
void ObjDupProtocol::ProcessOutcome(DOHandle source, unsigned short callId, ResultCode code)
{
    DOCallContext *call = m_callRegister.Find(callId);
    if (call != 0) {
        call->Complete(source, code);
        call->ReleaseReference();
    }
}

// ObjDupProtocol::ReceiveReply -- the answer to a remote call. The name is invented.
bool ObjDupProtocol::ReceiveReply(Message *message, bool dispatch, bool trace, String *text)
{
    unsigned short callId;
    *message >> callId;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"RMC_RESPONSE message RMC_ID: %d", callId);
        *text = buffer;
    }
    if (dispatch) {
        ProcessReply(message, callId);
    }
    return true;
}

// ObjDupProtocol::ReceiveOutcome -- a call has ended. The name is invented.
bool ObjDupProtocol::ReceiveOutcome(Message *message, bool dispatch, bool trace, String *text)
{
    unsigned short callId;
    int value;
    *message >> callId;
    *message >> value;
    ResultCode code = (ResultCode)value;
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"CALL_OUTCOME message for call %d. Outcome is %s", callId,
            DOCallContext::GetResultName(code));
        *text = buffer;
    }
    if (dispatch) {
        ProcessOutcome(message->GetSource(), callId, code);
    }
    return true;
}

// ObjDupProtocol::ReceiveBundle -- several messages in one. The name is invented.
bool ObjDupProtocol::ReceiveBundle(Message *message, bool dispatch, bool trace, String *text)
{
    if (trace) {
        wchar_t buffer[300];
        swprintf(buffer, L"MESSAGE_BUNDLE message. Size: %d", message->GetWrittenLength());
        *text = buffer;
    }
    if (dispatch) {
        List<Message *> messages;
        bool isMore = true;
        while (isMore) {
            Message *content = NetworkControl::GetCurrent()->GetTransportProtocol()->NewMessage();
            *message >> *content;
            if (content->GetWrittenLength() > 0) {
                messages.push_back(content);
            } else {
                NetworkControl::GetCurrent()->GetTransportProtocol()->DeleteMessage(content);
                isMore = false;
            }
        }
        while (!messages.empty()) {
            QueueMessage(messages.front(), message->GetSource(), (EndPoint *)message->GetMessageSource(), true);
            messages.pop_front();
        }
    }
    return true;
}

// ObjDupProtocol::Process -- deals with a message of a kind, or only describes it. The name is invented.
bool ObjDupProtocol::Process(Message *message, unsigned int type, bool dispatch, String *text)
{
    bool trace = text != 0;
    bool isDone = false;
    switch (type) {
    case JOIN_REQUEST:
        isDone = ReceiveJoinRequest(message, dispatch, trace, text);
        break;
    case JOIN_RESPONSE:
        isDone = ReceiveJoinResponse(message, dispatch, trace, text);
        break;
    case UPDATE:
        isDone = ReceiveUpdate(message, dispatch, trace, text);
        break;
    case DELETE_OBJECT:
        isDone = ReceiveDelete(message, dispatch, trace, text);
        break;
    case ACTION:
        isDone = ReceiveAction(message, dispatch, trace, text);
        break;
    case CALL_OUTCOME:
        isDone = ReceiveOutcome(message, dispatch, trace, text);
        break;
    case RMC_CALL:
        isDone = ReceiveMethodCall(message, dispatch, trace, text);
        break;
    case RMC_RESPONSE:
        isDone = ReceiveReply(message, dispatch, trace, text);
        break;
    case ROUTE:
        isDone = ReceiveRoute(message, dispatch, trace, text);
        break;
    case FETCH:
        isDone = ReceiveFetch(message, dispatch, trace, text);
        break;
    case IGNORE_MESSAGE:
        isDone = true;
        break;
    case END_OF_STREAM:
        isDone = ReceiveEndOfStream(message, dispatch, trace, text);
        break;
    case BUNDLE:
        isDone = ReceiveBundle(message, dispatch, trace, text);
        break;
    case DO_PROTOCOL:
        isDone = true;
        if (trace) {
            wchar_t buffer[300];
            swprintf(buffer, L"DOPROTOCOL message");
            *text = buffer;
        }
        if (dispatch) {
            isDone = ReceiveDOProtocol(message);
        }
        break;
    case GET_PARTICIPANTS_REQUEST:
        isDone = ReceiveGetParticipants(message, dispatch, trace, text);
        break;
    case GET_PARTICIPANTS_RESPONSE:
        isDone = ReceiveParticipants(message, dispatch, trace, text);
        break;
    }
    return isDone;
}

// ObjDupProtocol::Process -- the work of the job of a message. The name is invented.
void ObjDupProtocol::Process(JobProcessMessage *job, Message *message)
{
    Context::SetCurrent(m_context);
    if (ObjectDirectory::GetInstance()->IsStarted()) {
        return;
    }
    if (message->GetSource() != 0) {
        StationRef source(DOHandle(message->GetSource()));
        if (source.IsValid() && source.GetObject()->HasLostConnection()) {
            return;
        }
    }
    unsigned char type = 0;
    *message >> type;
    if (ObjectDirectory::GetInstance()->IsShutDown()) {
        switch (type) {
        case CALL_OUTCOME:
        case RMC_CALL:
        case RMC_RESPONSE:
        case BUNDLE:
        case DO_PROTOCOL:
        case END_OF_STREAM:
            break;
        default:
            type = IGNORE_MESSAGE;
            break;
        }
    }
    if (Log::GetTraceLog()->IsTraced(0x200)) {
        String text;
        Process(message, type, false, &text);
        message->Rewind();
        unsigned char again = 0;
        *message >> again;
    }
    bool mustWait = true;
    switch (type) {
    case JOIN_REQUEST:
    case JOIN_RESPONSE:
    case BUNDLE:
    case GET_PARTICIPANTS_REQUEST:
    case GET_PARTICIPANTS_RESPONSE:
    case IGNORE_MESSAGE:
    case END_OF_STREAM:
        mustWait = false;
        break;
    }
    DOHandle handle(message->GetSource());
    if (handle != DOHandle(0)) {
        StationRef source(handle);
        if (mustWait && StationManager::GetInstance()->GetState(handle) == StationManager::STATE_JOINING) {
            StationEntry *entry = StationManager::GetInstance()->Find(handle);
            message->Rewind();
            job->SetState(Job::Suspended);
            entry->AddJob(job);
            return;
        }
    }
    if (!Process(message, type, true, 0)) {
        job->ForgetMessage();
    }
}

} // namespace Quazal
