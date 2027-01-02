// trace_formatter.h -- writes what stands before a line of the log
#ifndef CAMPAIGN_QUAZAL_TRACE_FORMATTER_H
#define CAMPAIGN_QUAZAL_TRACE_FORMATTER_H

#include <stdarg.h>

#include "root_object.h"

namespace Quazal {

// Writes the head of a line, its indent and its text. The names are invented.
class TraceFormatter : public RootObject {
public:
    TraceFormatter();                                                                   // 0x4c2190
    virtual ~TraceFormatter();                                                          // slot 0
    virtual void unk_slot_1(wchar_t *line, unsigned int room);                          // slot 1: 0x4c2000
    virtual void BeginHead(wchar_t *line, unsigned int room);                           // slot 2: 0x4c2230
    virtual void AppendHead(wchar_t *line, unsigned int room);                          // slot 3: 0x4c2260
    virtual void EndHead(wchar_t *line, unsigned int room);                             // slot 4: 0x4c2670
    virtual void AppendIndent(wchar_t *line, unsigned int room);                        // slot 5: 0x4c26c0
    virtual void AppendText(wchar_t *line, unsigned int room, const wchar_t *format, va_list arguments);
                                                                                        // slot 6: 0x4c2020

    void Append(wchar_t *line, const wchar_t *text, unsigned int room);                 // 0x4c2160
    void Unindent(unsigned int columns);                                                // 0x4c2140

private:
    unsigned int m_columns;         // +0x04: of the indent
    unsigned int m_line;            // +0x08: number of the next line, or 0
    bool m_bThread;                 // +0x0c
    bool m_bProcess;                // +0x0d
    bool m_bTime;                   // +0x0e
    bool m_bDate;                   // +0x0f
    bool m_bSharedTime;             // +0x10
    bool unk_11;                    // +0x11
    bool m_bStation;                // +0x12
    bool m_bContext;                // +0x13
    bool m_bConnection;             // +0x14
    bool m_bPrincipal;              // +0x15
    const wchar_t *m_pTitle;        // +0x18
    unsigned int m_start;           // +0x1c: milliseconds
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TRACE_FORMATTER_H
