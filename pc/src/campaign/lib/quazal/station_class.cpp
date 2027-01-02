// station_class.cpp -- a station of a session, from Station.cpp
#include "station_class.h"

#include "call_register.h"
#include "clock.h"
#include "end_point.h"
#include "job_scheduler.h"
#include "join_session_operation.h"
#include "last_error.h"
#include "log.h"
#include "network_control.h"
#include "obj_dup_protocol.h"
#include "object_factory.h"
#include "promotion_referee_definition.h"
#include "selection_iterators.h"
#include "station_manager.h"
#include "station_url_class.h"
#include "system_component.h"
#include "transport_protocol.h"

#include <stdio.h>
#include <wchar.h>

namespace Quazal {

// An address as Windows takes it.
// VIEW: part of InetAddress, to be joined with inet_address.h
class InetAddress {
public:
    InetAddress(const wchar_t *text, unsigned short port);                              // 0x4ad300
    ~InetAddress();                                                                     // 0x4acf90
    bool GetText(wchar_t *text, int length) const;                                      // 0x4ad090
    unsigned int GetHost() const;                                                       // 0x4ad080

private:
    unsigned int m_address[0x20];   // +0x00
};

// What sends packets to an address.
// VIEW: part of Transport, to be joined with root_transport.h. The names are invented.
class AddressTransport {
public:
    virtual void unk_slot_0();
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual void unk_slot_4();
    virtual void unk_slot_5();
    virtual void unk_slot_6();
    virtual void unk_slot_7();
    virtual void unk_slot_8();
    virtual void unk_slot_9();
    virtual void unk_slot_10();
    virtual void unk_slot_11();
    virtual void unk_slot_12();
    virtual void unk_slot_13();
    virtual void unk_slot_14();
    virtual void unk_slot_15();
    virtual void unk_slot_16();
    virtual void unk_slot_17();
    virtual void unk_slot_18();
    virtual void unk_slot_19();
    virtual void unk_slot_20();
    virtual void unk_slot_21();
    virtual void unk_slot_22();
    virtual void unk_slot_23();
    virtual Result FindAddress(StationURL *url, wchar_t *text, int length, unsigned short *port);    // slot 24
};

// The transports that the program has.
// VIEW: part of TransportProtocol, to be joined with transport_protocol.h. The names are invented.
class TransportDirectory {
public:
    static TransportDirectory *GetCurrent();                                            // 0x49cd90
    AddressTransport *FindTransport(StationURL *url);                                   // 0x49cf10
};

// Two members whose numbers are plain ones.
// VIEW: part of DuplicatedObject, to be joined with duplicated_object.h. The name is invented.
class MasterNumber {
public:
    unsigned int GetMasterInstance();                                                   // 0x484580
};

// VIEW: part of Operation, to be joined with object_operation.h. The name is invented.
class OperationNote {
public:
    void SetUserValue(unsigned int value);                                              // 0x4a4800
};

// VIEW: part of ObjDupProtocol, to be joined with obj_dup_protocol.h: the member is static. The name is invented.
class SharedTransport {
public:
    static TransportProtocol *GetTransportProtocol();                                   // 0x4a9360
};

// LockedValue::Exchange -- stores a number and gives the old one back. The name is invented.
int LockedValue::Exchange(int value)
{
    if (!g_bLockingDisabled) {
        m_lock.Enter();
    }
    int old = m_value;
    m_value = value;
    if (!g_bLockingDisabled) {
        m_lock.Leave();
    }
    return old;
}

// LockedValue::Raise -- stores 1 and gives the old number back. The name is invented.
int LockedValue::Raise()
{
    if (!g_bLockingDisabled) {
        m_lock.Enter();
    }
    int old = m_value;
    m_value = 1;
    if (!g_bLockingDisabled) {
        m_lock.Leave();
    }
    return old;
}

// Station::GetState -- how far the station has come. The name is invented.
StationState::State Station::GetState() const
{
    return (StationState::State)m_dsStationState.m_state;
}

// Station::IsLocal -- whether the station is the one of this program. The name is invented.
bool Station::IsLocal() const
{
    return GetLocalStation() == GetHandle();
}

// Station::IsRemote -- whether the station is not the one of this program. The name is invented.
bool Station::IsRemote() const
{
    return !IsSame(GetLocalStation(), GetHandle());
}

// Station::IsEndOfStream -- whether the station sends no more. The name is invented.
bool Station::IsEndOfStream()
{
    return m_endOfStream.Get() != 0;
}

// Station::GetName -- the name of the computer. The name is invented.
const String &Station::GetName() const
{
    return m_dsIdentification.m_name;
}

// Station::GetIdentification -- what the station says of itself. The name is invented.
const StationIdentification &Station::GetIdentification() const
{
    return m_dsIdentification;
}

// Station::GetURL -- an address of the station as a text. The name is invented.
const wchar_t *Station::GetURL(int index) const
{
    return m_dsConnectionInfo.GetURL(index);
}

// Station::GetLastFlush -- when the messages of all stations were sent. The name is invented.
Time Station::GetLastFlush()
{
    return s_lastFlush.Get();
}

// Station::FindAddress -- the address and the port of an entry of the list. The name is invented.
bool Station::FindAddress(int index, wchar_t *text, int length, unsigned short *port)
{
    if (m_dsConnectionInfo.GetURL(index) == 0) {
        return false;
    }
    StationURL url(m_dsConnectionInfo.GetURL(index));
    AddressTransport *transport = TransportDirectory::GetCurrent()->FindTransport(&url);
    return Is(transport->FindAddress(&url, text, length, port), true);
}

// Station::GetAddress -- the address of an entry of the list as numbers. The name is invented.
bool Station::GetAddress(int index, wchar_t *text, int length)
{
    wchar_t host[0x80];
    if (FindAddress(index, host, 0x80, 0)) {
        InetAddress address(host, 0);
        return address.GetText(text, length);
    }
    return false;
}

// Station::GetHost -- the address of an entry of the list as one number. The name is invented.
unsigned int Station::GetHost(int index)
{
    wchar_t host[0x80];
    if (FindAddress(index, host, 0x80, 0)) {
        InetAddress address(host, 0);
        return address.GetHost();
    }
    return 0;
}

// Station::GetPort -- the port of an entry of the list. The name is invented.
unsigned short Station::GetPort(int index)
{
    unsigned short port = 0;
    FindAddress(index, 0, 0, &port);
    return port;
}

// Station::HasConnection -- whether messages reach the station. The name is invented.
bool Station::HasConnection()
{
    return !(GetConnectionKind() == CONNECTION_NONE);
}

// GetLocalStation -- the number of the station of the current context. The name is invented.
DOHandle GetLocalStation()
{
    return Station::s_localStation.Get();
}

// SetLocalStation -- notes the number of the station of the current context. The name is invented.
void SetLocalStation(DOHandle station)
{
    Station::s_localStation = station;
}

// Station::MayPublish -- whether the station may have an object in its present state. The name is invented.
bool Station::MayPublish(DuplicatedObject *object)
{
    switch (m_dsStationState.m_state) {
    case StationState::JoiningSession:
        return object->IsWellKnownHandle() || object->unk_slot_14();
    case StationState::Participating:
        return true;
    default:
        return false;
    }
}

// Station::unk_slot_8 -- notes the station that decides about this one in an operation of the first kind.
void Station::unk_slot_8(Operation *operation)
{
    switch (operation->GetKind()) {
    case Operation::KIND_FAULT_RECOVERY:
        ((OperationNote *)operation)->SetUserValue(((MasterNumber *)this)->GetMasterInstance());
        break;
    }
}

// Station::GetObserverDistance -- how far an object is from the one that watches. The name is invented.
float Station::GetObserverDistance(DOHandle object)
{
    return m_distance.Get(m_dsInfo.m_observer, object);
}

// Station::SetOutputLimits -- what the connection can send. The name is invented.
bool Station::SetOutputLimits(unsigned int bandwidth, unsigned int latency)
{
    if (IsADuplica()) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    m_dsConnectionInfo.m_inputLatency = bandwidth;
    m_dsConnectionInfo.m_outputLatency = latency;
    DuplicatedObject::Update(&m_dsConnectionInfo);
    return true;
}

// Station::SetInputLimits -- what the connection can receive. The name is invented.
bool Station::SetInputLimits(unsigned int bandwidth, unsigned int latency)
{
    if (IsADuplica()) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    m_dsConnectionInfo.m_inputBandwidth = bandwidth;
    m_dsConnectionInfo.m_outputBandwidth = latency;
    DuplicatedObject::Update(&m_dsConnectionInfo);
    return true;
}

// Station::SetEndOfStream -- the station sends no more. Gives true if that was known. The name is invented.
bool Station::SetEndOfStream()
{
    CallRegister::GetInstance()->QueueCancelCallToStation(GetHandle());
    PromotionReferee::ForgetStation(GetHandle());
    return m_endOfStream.Raise() != 0;
}

// Station::GetProcessType -- the kind of the program. The name is invented.
int Station::GetProcessType()
{
    return m_dsIdentification.m_processType;
}

// Station::SetIdentification -- what this program tells the others about itself. The name is invented.
void Station::SetIdentification(unsigned int processType, const String &name, unsigned int productVersion)
{
    s_identification.m_processType = processType;
    s_identification.m_name = name;
    s_identification.m_productVersion = productVersion;
}

// Station::FindURLs -- fills in the addresses and the number of this computer. The name is invented.
void Station::FindURLs()
{
    ObjDupProtocol::GetInstance()->AddURLs(this);
    m_dsInfo.DetectMachineUID();
}

// Station::GetMachineUID -- the number of the computer. The name is invented.
unsigned int Station::GetMachineUID()
{
    return m_dsInfo.GetMachineUID();
}

// Station::GetEndPoint -- the connection to the station, or 0. The name is invented.
EndPoint *Station::GetEndPoint()
{
    return m_pEndPoint;
}

// Station::Station -- a station without a connection.
Station::Station() : unk_138(0)
{
    m_dsStationState.m_pStation = this;
    m_dsInfo.m_observer = DOHandle(0);
    m_pEndPoint = 0;
    unk_b8 = false;
    m_dsIdentification.m_processType = 0;
    m_dsIdentification.m_productVersion = 0;
    Weaken();
}

// Station::SetIdentification -- takes over who the station is. The name is invented.
void Station::SetIdentification(const StationIdentification &identification)
{
    m_dsIdentification = identification;
}

// Station::SendTo -- sends a message that this station passes on. The name is invented.
bool Station::SendTo(DOHandle target, Message *message, unsigned int flags)
{
    Message *route = ObjDupProtocol::GetInstance()->MakeRoute(target, *message);
    bool sent = Send(route, flags);
    delete route;
    return sent;
}

// Station::GetObserver -- the object that watches on this station, or 0. The name is invented.
DOHandle Station::GetObserver()
{
    StationRef local(GetLocalStation());
    if (local.IsValid()) {
        return local.GetObject()->m_dsInfo.m_observer;
    }
    return DOHandle(0);
}

// Station::SetObserver -- says which object watches on this station. The name is invented.
bool Station::SetObserver(DOHandle observer)
{
    StationRef local(GetLocalStation());
    if (local.IsValid()) {
        local.GetObject()->m_dsInfo.m_observer = observer;
        if (!local.GetObject()->DuplicatedObject::Update(&local.GetObject()->m_dsInfo)) {
            local.GetObject()->m_dsInfo.m_observer = DOHandle(0);
            return false;
        }
        return true;
    }
    return false;
}

// Station::ClearObserver -- nothing watches on this station any more. The name is invented.
bool Station::ClearObserver()
{
    return SetObserver(DOHandle(0));
}

// Station::Trace -- writes the station with its addresses to the log. The name is invented.
void Station::Trace(unsigned int kinds)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (Log::GetTraceLog()->HasLevel(kinds)) {
        DuplicatedObject::Trace(kinds);
        TraceIndent indent(2);
        wchar_t *text = (wchar_t *)AllocateBlock(0x400 * sizeof(wchar_t), L"Station.cpp", 0x6a, ALLOC_TABLE);
        text[0] = 0;
        for (int i = 0; i < StationConnectionInfo::URL_COUNT; i++) {
            if (*m_dsConnectionInfo.GetURL(i) != 0) {
                swprintf(text + wcslen(text), L"%s ", m_dsConnectionInfo.GetURL(i));
            }
        }
        MemoryManager::Release(MemoryManager::GetDefault(), text, ALLOC_TABLE);
        if (m_pEndPoint != 0) {
            m_pEndPoint->Trace(kinds);
        }
        if (m_relay.IsValid()) {
            m_relay.GetObject()->GetConnectionKind();
        }
    }
}

// Station::SetState -- goes on to another state and tells the other stations. The name is invented.
void Station::SetState(StationState::State state)
{
    m_dsStationState.Set(state);
    if (state == StationState::Participating) {
        NetworkControl::GetCurrent()->GetJoinComponent()->Initialize();
    }
    DuplicatedObject::Update(&m_dsStationState);
}

// Station::Leave -- leaves the session. The name is invented.
void Station::Leave(bool onFault)
{
    if (onFault) {
        m_dsStationState.Set(StationState::LeavingOnFault);
        DuplicatedObject::Update(&m_dsStationState);
        RemoveAsMaster();
    } else {
        m_dsStationState.Set(StationState::Leaving);
        DuplicatedObject::Update(&m_dsStationState);
    }
}

// Station::HasLostConnection -- whether the connection has failed. The name is invented.
bool Station::HasLostConnection()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (m_pEndPoint != 0 && m_pEndPoint->HasFailed()) {
        return true;
    }
    return false;
}

// Station::GetConnectionKind -- whether messages go straight to the station or through another one. Invented name.
Station::ConnectionKind Station::GetConnectionKind()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (m_pEndPoint != 0 && m_pEndPoint->IsConnected()) {
        return CONNECTION_DIRECT;
    }
    if (m_relay.IsValid() && m_relay.GetObject()->GetConnectionKind() != CONNECTION_NONE) {
        return CONNECTION_INDIRECT;
    }
    return CONNECTION_NONE;
}

// Station::GetConnectionKindName -- the text for the log. The name is invented.
const wchar_t *Station::GetConnectionKindName()
{
    switch (GetConnectionKind()) {
    case CONNECTION_NONE:
        return L"no connection";
    case CONNECTION_DIRECT:
        return L"direct connection";
    case CONNECTION_INDIRECT:
        return L"indirect connection";
    }
    return L"unknown connection type";
}

// Station::SetRelay -- messages go through another station from now on. The name is invented.
bool Station::SetRelay(DOHandle station)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    m_relay = station;
    return GetConnectionKind() == CONNECTION_INDIRECT;
}

// Station::unk_slot_9 -- looks at an operation that has been done.
void Station::unk_slot_9(Operation *operation)
{
    switch (operation->GetKind()) {
    case Operation::KIND_FAULT_RECOVERY:
        if (IsADuplicationMaster()) {
            Leave(true);
        }
        break;
    case Operation::KIND_CHANGE_MASTER_STATION:
        if (((ChangeMasterStationOperation *)operation)->IsForLocalStation() && IsLocal()) {
            FindURLs();
            DuplicatedObject::Update();
        }
        break;
    case Operation::KIND_ADD_TO_STORE:
        IsADuplica();
        IsRemote();
        break;
    case Operation::KIND_REMOVE_FROM_STORE: {
        if (HasFlag(FLAG_10) && !IsLeaving()) {
            Leave(false);
        }
        LeaveSessionOperation *leaving = 0;
        if (IsADuplicationMaster()) {
            leaving = new (L"Station.cpp", 0x19b) LeaveSessionOperation(this);
            leaving->Begin();
        }
        if (IsRemote()) {
            StationManager::GetInstance()->OnStationRemoved(this);
        }
        if (leaving != 0) {
            leaving->End();
            delete leaving;
        }
        break;
    }
    }
}

// Station::GetRoundTripTime -- what the connection has measured, or -1. The name is a guess.
int Station::GetRoundTripTime()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (m_pEndPoint != 0) {
        return m_pEndPoint->GetRoundTripTime();
    }
    return -1;
}

// Station::GetLossRate -- what the connection has counted, or -1. The name is a guess.
int Station::GetLossRate()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (m_pEndPoint != 0) {
        return m_pEndPoint->GetLossRate();
    }
    return -1;
}

// Station::Flush -- sends the messages that wait. The name is invented.
void Station::Flush()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (m_pEndPoint != 0) {
        m_bundle.Flush(this);
    }
}

// Station::~Station -- says that the station has gone.
Station::~Station()
{
    if (GetConnectionKind() != CONNECTION_NONE) {
        Trace(1);
        StationManager::GetInstance()->EndOperations(GetHandle(), true);
    }
    ObjDupProtocol::ListenOnWellKnownPort();
    if (GetHandle() != GetLocalStation() && IsLeaving()) {
        StationManager::GetInstance()->NoteFault(GetHandle());
    }
}

// Station::DetachEndPoint -- sends what waits and gives the connection back. The name is invented.
EndPoint *Station::DetachEndPoint()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Flush();
    ClearRelay();
    EndPoint *endPoint = m_pEndPoint;
    if (endPoint != 0) {
        m_pEndPoint = 0;
    }
    return endPoint;
}

// Station::Disconnect -- forgets everything that waits for the station. The name is invented.
void Station::Disconnect()
{
    CallRegister::GetInstance()->QueueCancelCallToStation(GetHandle());
    {
        StationIterator i(1);
        while (!i.IsAtEnd()) {
            if (i.GetObject()->GetRelay() == GetHandle()) {
                i.GetObject()->ClearRelay();
            }
            i.Advance(false);
        }
    }
    PromotionReferee::ForgetStation(GetHandle());
    DuplicatedObject::RemoveStation(GetHandle());
    if (IsSame(StationManager::GetInstance()->GetMaster(), GetHandle())) {
        StationManager::GetInstance()->ForgetMaster();
    }
}

// Station::FlushAll -- sends the messages that wait for all stations. The name is invented.
void Station::FlushAll()
{
    s_lastFlush = Clock::GetNow();
    StationIterator i;
    while (!i.IsAtEnd()) {
        i.GetObject()->Flush();
        i.Advance(false);
    }
}

// Station::GetStationCount -- how many stations are known. The name is invented.
unsigned int Station::GetStationCount()
{
    StationIterator i;
    return i.Count();
}

// Station::GetURLs -- lists the addresses of the station. The name is invented.
void Station::GetURLs(List<StationURL> *urls)
{
    urls->clear();
    int i = 0;
    bool done = false;
    for (; !done; i++) {
        const wchar_t *text = GetURL(i);
        if (wcslen(text) > 0) {
            urls->push_back(StationURL(text));
        } else {
            done = true;
        }
    }
}

} // namespace Quazal
