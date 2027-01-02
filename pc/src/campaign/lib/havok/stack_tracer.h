// stack_tracer.h -- hkStackTracer, which finds the calls that led to the current place
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_STACK_TRACER_H
#define CAMPAIGN_LIB_HAVOK_STACK_TRACER_H

#include "havok_base.h"

// The table is at 0x11149b7c.
class hkStackTracer : public hkCountedObject {
public:
    typedef void (*PrintFunction)(const char* text, void* context);

    hkStackTracer();
    virtual ~hkStackTracer();

    // Returns the number of addresses.
    int getStackTrace(int* trace, int maxLength);
    void printStackTrace(const int* trace, int length, PrintFunction print, void* context);
};

#endif // CAMPAIGN_LIB_HAVOK_STACK_TRACER_H
