// message_bundle.h -- small messages for one station that travel together
#ifndef CAMPAIGN_QUAZAL_MESSAGE_BUNDLE_H
#define CAMPAIGN_QUAZAL_MESSAGE_BUNDLE_H

#include "message.h"

namespace Quazal {

class EndPoint;
class Station;

// The names are invented.
class MessageBundle {
public:
    MessageBundle();                                                                    // 0x4ab660
    ~MessageBundle() {}                                                                 // 0x4ab4f0

    unsigned int GetFlags() const { return m_flags; }                                   // 0x4ab4b0
    bool IsEmpty() const { return m_current.GetContentSize() == 1; }                    // 0x4ab5f0
    bool IsOlderThan(int milliseconds) const;                                           // 0x4ab600
    bool IsTooLong(EndPoint *endPoint, Message *message) const;                         // 0x4ab740

    // Add -- appends a message and says whether the bundle must be sent now.
    bool Add(EndPoint *endPoint, Message *message, unsigned int flags);                 // 0x4ab7c0
    Result Flush(Station *station);                                                     // 0x4ab690

private:
    void Reset();                                                                       // 0x4ab550

    Message m_current;              // +0x00
    Message m_next;                 // +0x30: what did not fit
    bool m_bNextEmpty;              // +0x60
    unsigned int m_nextFlags;       // +0x64
    Time m_start;                   // +0x68: when the first message has come
    unsigned int m_flags;           // +0x70
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_MESSAGE_BUNDLE_H
