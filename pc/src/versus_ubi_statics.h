// versus_ubi_statics.h -- what the online library keeps for the whole program
#ifndef VERSUS_UBI_STATICS_H
#define VERSUS_UBI_STATICS_H

#include "unreal_types.h"
#include "versus_windows_system_types.h"

class UbiAddressService;

extern const unsigned char AnswerKinds[];
extern bool GClockStopped;    // true until the clock is first started
extern LARGE_INTEGER GClockStart;
extern LARGE_INTEGER GClockFrequency;
extern unsigned long GUbiBlowfishP[18];
extern unsigned long GUbiBlowfishS[4][256];
extern unsigned int GUbiSmallPrimes[4];
extern long GConnectTimeout;    // seconds; name invented
extern UbiAddressService*GAddressService;
extern unsigned long GHostAddress;    // where sockets are bound when no host is named

#endif
