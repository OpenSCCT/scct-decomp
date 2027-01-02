// bundling_policy.h -- joins small messages to the same station, from BundlingPolicy.cpp
#ifndef CAMPAIGN_QUAZAL_BUNDLING_POLICY_H
#define CAMPAIGN_QUAZAL_BUNDLING_POLICY_H

#include "message.h"
#include "result.h"

namespace Quazal {

class Station;

// BundlingPolicy.cpp names the class. The members' names are invented.
class BundlingPolicy {
public:
    static BundlingPolicy *GetInstance();                                               // 0x498680
    unsigned int GetDelay() const { return m_delay; }
    unsigned int GetMaximumSize() const { return m_maximumSize; }

    bool IsActive() const;                                                              // 0x498560
    Result Send(Station *station, Message *message, unsigned int flags);                // 0x498490

private:
    unsigned int m_delay;           // +0x00: milliseconds that a message may wait
    unsigned int m_maximumSize;     // +0x04: bytes of a packet
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_BUNDLING_POLICY_H
