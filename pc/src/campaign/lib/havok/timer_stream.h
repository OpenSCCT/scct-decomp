// timer_stream.h -- the buffer into which the library writes its timers
//
// Functions of the library write a text such as "TtConvexWelder", "StGsk" or "LtHeightField" and the processor's
// clock into this buffer. The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_TIMER_STREAM_H
#define CAMPAIGN_LIB_HAVOK_TIMER_STREAM_H

#include "havok_base.h"

class hkTimerStream : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_MONITOR)

    hkTimerStream()
    {
        s_start = 0;
        s_end = 0;
        s_current = 0;
        s_limit = 0;
    }
    virtual ~hkTimerStream();

    static void setCapacity(int numBytes);
    void rewind();
    static char** getStart();
    static char** getEnd();

    static char* s_start;   // 0x1131b3dc
    static char* s_current; // 0x1131b3e0
    static char* s_limit;   // 0x1131b3e4: 16 bytes before the end
    static char* s_end;     // 0x1131b3e8
};

// One entry of the buffer: a text and the processor's clock.
struct hkTimerEntry {
    __forceinline void setTime()
    {
        unsigned int time;
        __asm {
            rdtsc
            mov time, eax
        }
        m_time = time;
    }

    const char* m_text;
    unsigned int m_time;
    unsigned int unk_08;
};

// Writes one entry if there is room.
#define HK_TIMER_ENTRY(TEXT)                                                 \
    if (hkTimerStream::s_current < hkTimerStream::s_limit) {                 \
        hkTimerEntry* entry = (hkTimerEntry*)hkTimerStream::s_current;       \
        entry->m_text = TEXT;                                                \
        entry->setTime();                                                    \
        hkTimerStream::s_current = (char*)(entry + 1);                       \
    }

// The start and the end of a timed part. "Tt" and "Et" stand in front of the library's own texts.
#define HK_TIMER_BEGIN(NAME) HK_TIMER_ENTRY("Tt" NAME)
#define HK_TIMER_END() HK_TIMER_ENTRY("Et")

// The same for a timed part made of several pieces.
#define HK_TIMER_LIST_BEGIN(NAME) HK_TIMER_ENTRY("Lt" NAME)
#define HK_TIMER_SPLIT(NAME) HK_TIMER_ENTRY("St" NAME)
#define HK_TIMER_LIST_END() HK_TIMER_ENTRY("lt")

#endif // CAMPAIGN_LIB_HAVOK_TIMER_STREAM_H
