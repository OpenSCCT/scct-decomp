// message_bundle.cpp -- small messages for one station that travel together
#include "message_bundle.h"

#include "bundling_policy.h"
#include "clock.h"
#include "end_point.h"
#include "obj_dup_protocol.h"
#include "root_transport.h"
#include "station_definition.h"

namespace Quazal {

// MessageBundle::Reset -- begins a new message, with what did not fit into the last one. The name is invented.
void MessageBundle::Reset()
{
    m_current.Clear();
    m_flags = 0;
    ObjDupProtocol::BeginMessage(&m_current, ObjDupProtocol::GetInstance()->GetBundleType());
    if (!m_bNextEmpty) {
        m_current.AppendContent(m_next);
        m_flags |= m_nextFlags;
        m_start = Clock::GetNow();
        m_bNextEmpty = true;
        m_next.Clear();
    }
}

// MessageBundle::IsOlderThan -- whether the first message waits for longer. The name is invented.
bool MessageBundle::IsOlderThan(int milliseconds) const
{
    return (int)(Clock::GetNow() - m_start) > milliseconds;
}

// MessageBundle::MessageBundle -- an empty bundle.
MessageBundle::MessageBundle() : m_start(0)
{
    m_bNextEmpty = true;
    Reset();
}

// MessageBundle::Flush -- sends what is there to a station. The name is invented.
Result MessageBundle::Flush(Station *station)
{
    EndPoint *endPoint = station->GetEndPoint();
    if (endPoint == 0) {
        station->Trace(1);
    }
    if (IsEmpty()) {
        return Result(RESULT_SUCCESS);
    }
    {
        Message copy;
        copy << m_current;
    }
    Result result = ObjDupProtocol::GetInstance()->Send(endPoint, &m_current, m_flags);
    Reset();
    return result;
}

// MessageBundle::IsTooLong -- whether a message does not fit any more. The name is invented.
bool MessageBundle::IsTooLong(EndPoint *, Message *message) const
{
    unsigned int limit = RootTransport::GetTransport()->GetMaximumPacketSize();
    if (limit >= BundlingPolicy::GetInstance()->GetMaximumSize()) {
        limit = BundlingPolicy::GetInstance()->GetMaximumSize();
    }
    return message->GetContentSize() + message->GetHeaderSize() + m_current.GetContentSize()
        + m_current.GetHeaderSize() > limit;
}

// MessageBundle::Add -- appends a message and says whether the bundle must be sent now. The name is invented.
bool MessageBundle::Add(EndPoint *endPoint, Message *message, unsigned int flags)
{
    bool full = false;
    bool tooLong = IsTooLong(endPoint, message);
    if (m_current.GetContentSize() == 1) {
        if (tooLong) {
            full = true;
        }
        m_start = Clock::GetNow();
        m_flags |= flags;
        m_current << *message;
        return full;
    }
    if (tooLong) {
        m_next << *message;
        m_nextFlags |= flags;
        m_bNextEmpty = false;
        full = true;
    }
    if (m_bNextEmpty) {
        if (IsOlderThan(BundlingPolicy::GetInstance()->GetDelay())) {
            full = true;
        }
        m_flags |= flags;
        m_current << *message;
    }
    return full;
}

} // namespace Quazal
