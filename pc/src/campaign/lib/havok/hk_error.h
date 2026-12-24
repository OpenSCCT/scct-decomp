// hk_error.h -- where the library writes its messages
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_ERROR_H
#define CAMPAIGN_LIB_HAVOK_HK_ERROR_H

#include "havok_base.h"

// Writes text to a stream.
class hkOutStream : public hkCountedObject {
public:
    void printf(const char* format, ...); // 0x501b60
};

// Gives the stream for messages.
class hkErrorHandler : public hkCountedObject {
public:
    virtual hkOutStream* getStream() = 0;
};

extern hkErrorHandler* hkErrorHandlerInstance; // 0x1131b424

#endif // CAMPAIGN_LIB_HAVOK_HK_ERROR_H
