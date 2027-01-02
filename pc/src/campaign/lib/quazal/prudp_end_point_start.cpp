// prudp_end_point_start.cpp -- makes an end point of the reliable transport
#include "prudp_end_point.h"

namespace Quazal {

// PRUDPEndPoint::PRUDPEndPoint -- not connected yet.
PRUDPEndPoint::PRUDPEndPoint(PRUDPTransport *transport, const StationURL &url)
    : EndPoint(transport, url), m_sendProfile(L"Send", 1000)
{
    url.GetInetAddress(&m_address);
    m_streamId = (unsigned char)url.GetStreamID();
    m_state = STATE_DISCONNECTED;
    Close();
    m_pIncoming = new (L"PRUDPEndPoint.cpp", 0x32) IncomingWindow;
    m_pOutgoing = new (L"PRUDPEndPoint.cpp", 0x33) OutgoingWindow(m_pTransport->GetSettings()->GetWindowSize());
    m_outgoingId = 0;
    m_incomingId = 0;
    m_pKeepAlive = 0;
    m_pSyn = new (L"PRUDPEndPoint.cpp", 0x38) PacketOut(this, Packet::TYPE_SYN, Packet::FLAG_W, 0);
    m_pFragments = 0;
    m_fragmentId = 1;
    m_maximumSilence = m_pTransport->GetSettings()->GetMaximumSilence();
    m_keepAlive = m_pTransport->GetSettings()->GetKeepAlive();
    m_signature = 0;
    m_sessionId = (unsigned char)(unsigned __int64)Clock::GetNow();
    if (m_sessionId == 0) {
        m_sessionId = 1;
    }
    m_remoteSessionId = 0;
    m_bConnectSent = false;
}

} // namespace Quazal
