// statics.h -- what the online library keeps for the whole program
#ifndef CAMPAIGN_UBI_STATICS_H
#define CAMPAIGN_UBI_STATICS_H

#include "../core/large_integer.h"

class UbiAddressService;

extern const unsigned char AnswerKinds[];
extern unsigned GCdKeyRequest;    // number of the last CD key request; name invented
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
