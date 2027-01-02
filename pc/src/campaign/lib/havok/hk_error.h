// hk_error.h -- where the library writes its messages
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_ERROR_H
#define CAMPAIGN_LIB_HAVOK_HK_ERROR_H

#include "hk_streams.h"
#include "singleton_registry.h"

// Knows which messages are wanted. A message has a number.
class hkErrorFilter : public hkSingleton<hkErrorFilter> {
public:
    // Each kind of message has a number and the place in the source. The program stops behind the first two.
    virtual void fatal(const char* severity, int id, const char* text, const char* file, int line) = 0;
    virtual void message(const char* severity, int id, const char* text, const char* file, int line) = 0;
    virtual void warning(const char* severity, int id, const char* text, const char* file, int line) = 0;
    virtual void setEnabled(int id, hkBool isEnabled) = 0;
    virtual hkBool isEnabled(int id) = 0;
};

// Its instance is at 0x1131b43c.

// Gives the stream for messages.
class hkErrorHandler : public hkCountedObject {
public:
    virtual hkOutStream* getStream() = 0;
    virtual hkOutStream* getErrorStream() = 0;

    static hkErrorHandler* getInstance();
    static void replaceInstance(hkErrorHandler* handler);
};

extern hkErrorHandler* hkErrorHandlerInstance; // 0x1131b424

inline hkErrorHandler* hkErrorHandler::getInstance()
{
    return hkErrorHandlerInstance;
}

// Puts another handler in place of the one in use.
inline void hkErrorHandler::replaceInstance(hkErrorHandler* handler)
{
    if (hkErrorHandlerInstance) {
        hkErrorHandlerInstance->removeReference();
    }
    hkErrorHandlerInstance = handler;
}

#endif // CAMPAIGN_LIB_HAVOK_HK_ERROR_H
