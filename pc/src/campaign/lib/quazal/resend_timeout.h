// resend_timeout.h -- when a packet has to be sent again and when to give up
#ifndef CAMPAIGN_QUAZAL_RESEND_TIMEOUT_H
#define CAMPAIGN_QUAZAL_RESEND_TIMEOUT_H

#include "clock.h"
#include "root_object.h"

namespace Quazal {

#pragma pack(push, 4)

// The names of the class and of its members are invented.
class ResendTimeout : public RootObject {
public:
    ResendTimeout();                                                                        // 0x4eb930
    ~ResendTimeout();                                                                       // 0x4eb980

    void SetExpiry(Time expiry);                                                            // 0x4eb990
    void SetInterval(unsigned int milliseconds);                                            // 0x4eb9a0
    bool operator<(const ResendTimeout &other) const;                                       // 0x4eb9b0
    unsigned int GetInterval() const;                                                       // 0x4eb9f0
    Time GetNextTime() const;                                                               // 0x4eba00
    void SetExpiry(int milliseconds);                                                       // 0x4eba20
    bool IsExpired() const;                                                                 // 0x4eba90
    bool IsDue() const;                                                                     // 0x4ebb10
    void Restart();                                                                         // 0x4ebb80
    Time GetExpiry() const { return m_expiry; }                                             // 0x4e75a0

private:
    unsigned int m_interval;        // +0x00: milliseconds
    Time m_next;                    // +0x04
    Time m_expiry;                  // +0x0c: 0 for never
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_RESEND_TIMEOUT_H
