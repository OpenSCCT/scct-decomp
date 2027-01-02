// error_filter.h -- hkDefaultErrorFilter, which writes the messages that nobody switched off
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ERROR_FILTER_H
#define CAMPAIGN_LIB_HAVOK_ERROR_FILTER_H

#include "array_map.h"
#include "hk_error.h"
#include "text_string.h"

// A line of a source file. Files are the same when their names are, whatever the case.
struct hkSourceLine {
    const char* m_file;
    int m_line;

    bool operator==(const hkSourceLine& other) const
    {
        return m_line == other.m_line && hkString::compareIgnoringCase(m_file, other.m_file) == 0;
    }
};

// The table is at 0x111498e4.
class hkDefaultErrorFilter : public hkErrorFilter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    hkDefaultErrorFilter() {}

    virtual void fatal(const char* severity, int id, const char* text, const char* file, int line);
    virtual void message(const char* severity, int id, const char* text, const char* file, int line);
    virtual void warning(const char* severity, int id, const char* text, const char* file, int line);
    virtual void setEnabled(int id, hkBool isEnabled);
    virtual hkBool isEnabled(int id);
    // Two kinds of marks count for a line. Messages of a marked line are not written.
    virtual void beginMark(const char* file, int line);       // 0x4fe540
    virtual void beginSecondMark(const char* file, int line); // 0x4fe640
    virtual void beginThirdMark(const char* file, int line);
    virtual void endMark(const char* file, int line);
    virtual void endSecondMark(const char* file, int line); // 0x4fe7e0
    virtual void endThirdMark(const char* file, int line);  // 0x4fe840
    virtual void writeMessage(const char* severity, int id, const char* text, const char* file, int line, hkBool withCalls);
    virtual void writeText(const char* text);
    // The part of a path behind the last separator.
    virtual const char* getFileName(const char* path);

    // Whether the line is marked or the message switched off.
    hkBool isMuted(const char* file, int line, int id); // 0x4fe210
    static void writeCall(const char* text, void* filter);

    hkArrayMap<hkSourceLine, int> m_marks;
    hkArrayMap<int, int> m_disabled;
};

#endif // CAMPAIGN_LIB_HAVOK_ERROR_FILTER_H
