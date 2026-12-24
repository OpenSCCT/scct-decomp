// platform.h -- what the Quazal Net-Z library asks of the platform, from Platform.cpp
#ifndef CAMPAIGN_QUAZAL_PLATFORM_H
#define CAMPAIGN_QUAZAL_PLATFORM_H

namespace Quazal {

// The names are invented.
void SleepFor(unsigned int milliseconds);       // 0x498230
void PrepareThread();                           // 0x4dcc90: does nothing on Windows

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PLATFORM_H
