// stream_settings.h -- what an application may set for the connections of a stream
#ifndef CAMPAIGN_QUAZAL_STREAM_SETTINGS_H
#define CAMPAIGN_QUAZAL_STREAM_SETTINGS_H

#include "result.h"

namespace Quazal {

// The names of the class and of its members are invented.
class StreamSettings {
public:
    enum Option {
        OPTION_101 = 0x101,
        OPTION_MAXIMUM_SILENCE = 0x103,
        OPTION_KEEP_ALIVE = 0x104,
        OPTION_106 = 0x106
    };

    StreamSettings();                                                                       // 0x4e6940

    unsigned int GetMaximumResends() const;                                                 // 0x4e67c0
    unsigned int GetKeepAlive() const;                                                      // 0x4e6800
    unsigned int GetMaximumSilence() const;                                                 // 0x4e6840
    unsigned int GetWindowSize() const;                                                     // 0x4e6780

    void Reset();                                                                           // 0x4e6730
    Result Set106(unsigned int value);                                                      // 0x4e6750
    Result Set101(unsigned int value);                                                      // 0x4e6790
    Result SetKeepAlive(unsigned int milliseconds);                                         // 0x4e67d0
    Result SetMaximumSilence(unsigned int milliseconds);                                    // 0x4e6810
    Result SetOption(int option, const unsigned int *value);                                // 0x4e6850
    Result GetOption(int option, unsigned int *value) const;                                // 0x4e6960

private:
    unsigned int unk_00;            // +0x00
    unsigned int m_keepAlive;       // +0x04: guess
    unsigned int m_maximumSilence;  // +0x08: guess
    unsigned int unk_0c;            // +0x0c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STREAM_SETTINGS_H
