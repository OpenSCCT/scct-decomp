// prudp_end_point_traffic.cpp -- sends the packets of a connection and repeats those that get lost
#include "prudp_end_point.h"

#include "log.h"

namespace Quazal {

// PRUDPEndPoint::HandleData -- hands the data of a packet on, or puts the parts of large data together.
// The name is invented.
void PRUDPEndPoint::HandleData(PacketIn *packet, Time time)
{
    if (!packet->HasFlag(Packet::FLAG_R)) {
        if (GetHandler() != 0) {
            Log::GetTraceLog();
            GetHandler()->OnData(this, packet->GetPayload());
        }
        return;
    }
    Buffer *payload = packet->GetPayload();
    if (m_pFragments == 0) {
        m_pFragments = payload;
        payload = 0;
        m_pFragments->AddReference();
    }
    if (packet->GetFragmentId() != 0 && packet->GetFragmentId() != m_fragmentId) {
        if (m_pFragments != 0) {
            m_pFragments->ReleaseReference();
            m_pFragments = 0;
        }
        return;
    }
    if (payload != 0) {
        *m_pFragments = *m_pFragments << *payload;
    }
    if (packet->GetFragmentId() == 0) {
        if (GetHandler() != 0) {
            Log::GetTraceLog();
            GetHandler()->OnData(this, m_pFragments);
        }
        m_fragmentId = 1;
        m_pFragments->ReleaseReference();
        m_pFragments = 0;
    } else {
        m_fragmentId++;
        if (m_fragmentId == 0) {
            m_fragmentId = 1;
        }
    }
}

// PRUDPEndPoint::SetState -- tells the owner of a request when it is over. The name is invented.
void PRUDPEndPoint::SetState(int state)
{
    int previous = m_state;
    Trace(TRACE_OLD_STATE);
    m_state = state;
    if (m_request.IsSet()) {
        Result result(RESULT_CONNECTION_FAILED);
        if (previous == STATE_CONNECTING) {
            Trace(TRACE_CONNECTING);
            result = state == STATE_CONNECTED ? Result(RESULT_SUCCESS) : Result(RESULT_CONNECTION_FAILED);
        } else if (previous == STATE_DISCONNECTING) {
            result = state == STATE_DISCONNECTED ? Result(RESULT_SUCCESS) : Result(RESULT_CONNECTION_FAILED);
        }
        m_request.Call(this, result);
    }
    Trace(TRACE_STATE);
}

// PRUDPEndPoint::Transmit -- sends a packet now and again until an answer comes. The name is invented.
void PRUDPEndPoint::Transmit(PacketOut *packet)
{
    if (packet->GetType() == Packet::TYPE_DISCONNECT && m_pOutgoing->HasData()) {
        StartTimeout(packet);
        return;
    }
    packet->CountResend();
    ResendTimeout *timeout = packet->GetResendTimeout();
    timeout->SetInterval(m_roundTrips.GetTimeout() * packet->GetResendCount());
    StartTimeout(packet);
    m_pTransport->Send(m_port, m_streamId, packet);
}

// PRUDPEndPoint::StartKeepAlive -- begins to ask for the other station. The name is invented.
void PRUDPEndPoint::StartKeepAlive()
{
    if (m_pKeepAlive == 0) {
        m_pKeepAlive = new (L"PRUDPEndPoint.cpp", 0x2cd) PacketOut(this, Packet::TYPE_PING, Packet::FLAG_W, 0);
        m_pKeepAlive->GetResendTimeout()->SetInterval(m_keepAlive);
        StartTimeout(m_pKeepAlive);
    }
}

// PRUDPEndPoint::SendNext -- the next packet, if the other station has room for it. The name is invented.
void PRUDPEndPoint::SendNext()
{
    PacketOut *packet = m_pOutgoing->GetNextToSend();
    if (packet != 0) {
        m_lastSent = Clock::GetNow();
        Transmit(packet);
    }
}

// PRUDPEndPoint::Fail -- gives the connection up. The name is invented.
void PRUDPEndPoint::Fail(int reason)
{
    if (IsConnected() || IsOpen()) {
        Log::GetTraceLog();
        SetState(STATE_FAILED);
        StopKeepAlive();
        if (GetHandler() != 0) {
            GetHandler()->OnFault(this, reason);
        }
        Close();
        m_pTransport->RemoveEndPoint(this);
    } else if (m_state == STATE_CONNECTING) {
        SetState(STATE_DISCONNECTED);
    }
}

// PRUDPEndPoint::HandleAcknowledgement -- the other station has got a packet. The name is invented.
void PRUDPEndPoint::HandleAcknowledgement(PacketIn *packet)
{
    PacketOut *sent = m_pOutgoing->Find(packet->GetSequenceId());
    if (sent != 0) {
        if (sent->GetResendCount() == 1) {
            m_roundTrips.Add((int)(packet->GetTime() - sent->GetTime()));
        }
        m_pTransport->GetTimeoutQueue()->Remove(sent);
        m_pOutgoing->Acknowledge(packet->GetSequenceId());
        SendNext();
    }
}

// PRUDPEndPoint::Send -- queues a packet that needs an acknowledgement and sends another one at once.
// The name is invented.
bool PRUDPEndPoint::Send(PacketOut *packet)
{
    packet->SetAddress(m_address);
    packet->SetSignature(m_signature);
    packet->SetSessionId(m_sessionId);
    if (packet->HasFlag(Packet::FLAG_R)) {
        if (packet->GetResendCount() == 0) {
            m_pOutgoing->Add(packet);
        }
        SendNext();
        return true;
    }
    if (!packet->HasFlag(Packet::FLAG_A) && packet->GetType() == Packet::TYPE_DATA) {
        packet->SetSequenceId(m_outgoingId);
        m_outgoingId++;
    }
    m_pTransport->Send(m_port, m_streamId, packet);
    return true;
}

// PRUDPEndPoint::HandleTimeout -- sends a packet again, or gives up after too many times. The name is invented.
void PRUDPEndPoint::HandleTimeout(PacketOut *packet)
{
    if (packet->GetType() == Packet::TYPE_PING) {
        CheckConnection();
        return;
    }
    unsigned int maximum = m_pTransport->GetSettings()->GetMaximumResends();
    if (packet->GetResendCount() != maximum && !packet->GetResendTimeout()->IsExpired()) {
        Transmit(packet);
        return;
    }
    if (packet->GetType() == Packet::TYPE_DISCONNECT && GetState() == STATE_DISCONNECTING) {
        SetState(STATE_DISCONNECTED);
    }
    if ((packet->GetType() == Packet::TYPE_CONNECT || packet->GetType() == Packet::TYPE_SYN)
        && GetState() == STATE_CONNECTING) {
        SetState(STATE_DISCONNECTED);
    }
}

} // namespace Quazal
