// timeout.h -- the limit of a loop that waits, for the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_TIMEOUT_H
#define CAMPAIGN_QUAZAL_TIMEOUT_H

#include "clock.h"

namespace Quazal {

// Sleeps between two looks at a condition and complains when it takes too long. The names are invented.
class Timeout {
public:
    enum Reaction {
        REACTION_WARN = 1,          // a line in the log
        REACTION_FAIL = 2           // an error for the calling thread
    };
    enum { NEVER = 0xffffffff };

    Timeout(unsigned int interval, unsigned int limit);                                     // 0x4bc330
    virtual ~Timeout();                                                                     // 0x1bdbe0

    void WarnWhenExceeded();                                                                // 0x4bc2f0
    void FailWhenExceeded();                                                                // 0x4bc300
    unsigned int GetElapsed() const;                                                        // 0x4bc310
    unsigned int GetLimit() const;                                                          // 0x4bc320
    bool Wait(const wchar_t *file, unsigned int line, const wchar_t *condition);            // 0x4bc3f0
    unsigned int GetRemaining();                                                            // 0x4bc4b0

private:
    unsigned short m_reaction;      // +0x04
    unsigned int m_limit;           // +0x08: milliseconds
    Time m_start;                   // +0x0c
    unsigned int m_elapsed;         // +0x14
    unsigned int m_interval;        // +0x18: milliseconds between two looks
    unsigned int unk_1c;            // +0x1c
    unsigned int unk_20;            // +0x20
    bool m_bExceeded;               // +0x24
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TIMEOUT_H
