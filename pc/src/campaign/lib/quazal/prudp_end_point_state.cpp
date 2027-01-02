// prudp_end_point_state.cpp -- what a connection of the reliable transport tells about itself
#include "prudp_end_point.h"

namespace Quazal {

// PRUDPEndPoint::SetKeepAlive -- how long to be silent before asking for the other station. The name is invented.
void PRUDPEndPoint::SetKeepAlive(unsigned int milliseconds)
{
    m_keepAlive = milliseconds;
}

// PRUDPEndPoint::SetMaximumSilence -- how long the other station may be silent. The name is invented.
void PRUDPEndPoint::SetMaximumSilence(unsigned int milliseconds)
{
    m_maximumSilence = milliseconds;
}

// PRUDPEndPoint::SetOption -- false for an unknown option. The name is invented.
bool PRUDPEndPoint::SetOption(int option, const unsigned int *value)
{
    switch (option) {
    case StreamSettings::OPTION_KEEP_ALIVE:
        m_keepAlive = *value;
        return true;
    case StreamSettings::OPTION_MAXIMUM_SILENCE:
        m_maximumSilence = *value;
        return true;
    default:
        return false;
    }
}

// PRUDPEndPoint::GetOption -- false for an unknown option. The name is invented.
bool PRUDPEndPoint::GetOption(int option, unsigned int *value)
{
    switch (option) {
    case StreamSettings::OPTION_KEEP_ALIVE:
        *value = m_keepAlive;
        return true;
    case StreamSettings::OPTION_MAXIMUM_SILENCE:
        *value = m_maximumSilence;
        return true;
    default:
        return false;
    }
}

// PRUDPEndPoint::GetWaitingDataCount -- packets with data that wait. The name is invented.
unsigned int PRUDPEndPoint::GetWaitingDataCount()
{
    return m_pOutgoing->GetDataCount();
}

// PRUDPEndPoint::GetRoundTripTime -- of the last answer. The name is invented.
int PRUDPEndPoint::GetRoundTripTime()
{
    return m_roundTrips.GetLast();
}

// PRUDPEndPoint::GetAverageRoundTripTime -- the name is invented.
unsigned int PRUDPEndPoint::GetAverageRoundTripTime()
{
    return m_roundTrips.GetAverage();
}

// PRUDPEndPoint::GetNextPacket -- the packet whose turn it is, or 0. The name is invented.
PacketIn *PRUDPEndPoint::GetNextPacket()
{
    return m_pIncoming->GetNext();
}

// PRUDPEndPoint::HasSentData -- whether no packet with data waits. The name is invented.
bool PRUDPEndPoint::HasSentData()
{
    return !m_pOutgoing->HasData();
}

// PRUDPEndPoint::GetPort -- the name is invented.
unsigned int PRUDPEndPoint::GetPort()
{
    return m_port;
}

// PRUDPEndPoint::GetRoundTripTimes -- the name is invented.
RoundTripTimes *PRUDPEndPoint::GetRoundTripTimes()
{
    return &m_roundTrips;
}

// PRUDPEndPoint::SetPort -- the name is invented.
void PRUDPEndPoint::SetPort(unsigned short port)
{
    m_port = port;
}

// PRUDPEndPoint::HasSentAll -- whether every packet has been acknowledged. The name is invented.
bool PRUDPEndPoint::HasSentAll()
{
    return m_pOutgoing->IsEmpty();
}

// PRUDPEndPoint::IsConnecting -- a text names the function.
bool PRUDPEndPoint::IsConnecting()
{
    return m_state == STATE_CONNECTING;
}

// PRUDPEndPoint::IsDisconnecting -- a text names the function.
bool PRUDPEndPoint::IsDisconnecting()
{
    return m_state == STATE_DISCONNECTING;
}

// PRUDPEndPoint::HasFailed -- the name is invented.
bool PRUDPEndPoint::HasFailed()
{
    return m_state == STATE_FAILED;
}

// PRUDPEndPoint::IsConnected -- the name is invented.
bool PRUDPEndPoint::IsConnected()
{
    return m_state == STATE_CONNECTED;
}

// PRUDPEndPoint::IsClosed -- whether the other station may not send. The name is invented.
bool PRUDPEndPoint::IsClosed()
{
    return !m_bOpen;
}

// PRUDPEndPoint::Open -- lets the other station send. The name is invented.
void PRUDPEndPoint::Open()
{
    m_bOpen = true;
    Trace(TRACE_STATE);
}

} // namespace Quazal
