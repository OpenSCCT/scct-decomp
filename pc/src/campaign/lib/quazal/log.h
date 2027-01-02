// log.h -- the log of the Quazal Net-Z library, from Log.cpp
#ifndef CAMPAIGN_QUAZAL_LOG_H
#define CAMPAIGN_QUAZAL_LOG_H

#include "root_object.h"

namespace Quazal {

// How much a line matters. Log.cpp prints the names of the second and the fourth; the third is a guess.
enum LogLevel {
    LOG_WARNING = 2,
    LOG_ERROR = 3,
    LOG_CRITICAL = 4
};

// Log.cpp names the class; its members' names are invented.
class Log {
public:
    enum { TRACE_OPERATIONS = 0x10, TRACE_MESSAGES = 0x200, TRACE_JOBS = 0x400 };

    static Log *GetTraceLog();                                      // 0x497fe0
    static void Printf(int level, const wchar_t *format, ...);      // 0x497ba0

    unsigned int IsTraced(unsigned int kinds) const { return m_level & kinds; }
    bool HasLevel(unsigned int kinds) const { return (m_level & kinds) == kinds; }  // 0x47d450

private:
    void *unk_00;                   // +0x00
    void *m_pDevice;                // +0x04
    void *m_pFormatter;             // +0x08
    void *m_pFilter;                // +0x0c
    unsigned int m_level;           // +0x10: a level, or the kinds of objects that the trace log shows
};

// Moves the lines of the trace log to the right for the length of a block. The name is invented.
class TraceIndent {
public:
    TraceIndent(unsigned int columns);      // 0x497ff0
    ~TraceIndent();                         // 0x498020

private:
    unsigned int m_columns;         // +0x00
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_LOG_H
