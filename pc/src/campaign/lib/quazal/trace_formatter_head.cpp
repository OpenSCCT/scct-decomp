// trace_formatter_head.cpp -- writes the parts of a line of the log
#include "trace_formatter.h"

#include <stdio.h>
#include <wchar.h>

#include "clock.h"
#include "quazal_string.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();

namespace Quazal {

unsigned int GetCurrentThreadNumber();

// A day and a time of the day in one number. The names are invented.
class CalendarTime {
public:
    CalendarTime();

    static void GetLocal(CalendarTime *time);                                           // 0x4dfdc0

    unsigned short GetYear() const;                                                     // 0x4dfd40
    unsigned char GetMonth() const;                                                     // 0x4dfd60
    unsigned char GetDay() const;                                                       // 0x4dfd70
    unsigned char GetHour() const;                                                      // 0x4dfd80
    unsigned char GetMinute() const;                                                    // 0x4dfd90
    unsigned char GetSecond() const;                                                    // 0x4dfda0

private:
    unsigned __int64 m_value;
};

// Gives a number for the head of a line. The names are invented.
typedef unsigned int (*NumberSource)();
extern NumberSource g_sharedTimeSource;                                                  // 0x1131b260
extern NumberSource g_stationSource;                                                     // 0x1131b268
extern NumberSource g_contextSource;                                                     // 0x1131b26c
extern NumberSource g_connectionSource;
extern NumberSource g_principalSource;

// FAKEMATCH: L"Ti:%d|" once more; the original was built without the merging of equal texts
extern const wchar_t g_szSharedTime2[];

// TraceFormatter::Append -- puts a text behind the line. The name is invented.
inline void TraceFormatter::Append(wchar_t *line, const wchar_t *text, unsigned int room)
{
    unsigned int length = wcslen(line);
    _snwprintf(line + length, room - length, L"%s", text);
}

// TraceFormatter::AppendText -- puts the formatted text behind the line. The name is invented.
void TraceFormatter::AppendText(wchar_t *line, unsigned int room, const wchar_t *format, va_list arguments)
{
    unsigned int length = wcslen(line);
    _vsnwprintf(line + length, room - length, format, arguments);
}

// TraceFormatter::Unindent -- moves the next lines to the left. The name is invented.
void TraceFormatter::Unindent(unsigned int columns)
{
    if (m_columns > columns) {
        m_columns -= columns;
    } else {
        m_columns = 0;
    }
}

// TraceFormatter::TraceFormatter -- shows nothing yet. The name is invented.
TraceFormatter::TraceFormatter()
{
    m_columns = 0;
    m_line = 0;
    m_bThread = false;
    m_bProcess = false;
    m_bTime = false;
    m_bDate = false;
    m_bSharedTime = false;
    unk_11 = false;
    m_bStation = false;
    m_bContext = false;
    m_bConnection = false;
    m_bPrincipal = false;
    m_start = (unsigned int)(unsigned __int64)Clock::GetNow();
    m_pTitle = 0;
}

// TraceFormatter::BeginHead -- opens the bracket. The name is invented.
void TraceFormatter::BeginHead(wchar_t *line, unsigned int room)
{
    Append(line, L"(", room);
}

// TraceFormatter::AppendHead -- says who writes the line and when. The name is invented.
void TraceFormatter::AppendHead(wchar_t *line, unsigned int room)
{
    String text;
    if (m_pTitle != 0) {
        String::Format(&text, L"%s|", m_pTitle);
        Append(line, text.GetText(), room);
    }
    if (m_bProcess) {
        String::Format(&text, L"P:%x|", GetCurrentProcessId());
        Append(line, text.GetText(), room);
    }
    if (m_bThread) {
        String::Format(&text, L"%x,", GetCurrentThreadNumber());
        Append(line, text.GetText(), room);
    }
    if (m_line > 0) {
        String::Format(&text, L"#:%d|", m_line);
        Append(line, text.GetText(), room);
        m_line++;
    }
    if (m_bDate) {
        CalendarTime now;
        CalendarTime::GetLocal(&now);
        String::Format(&text, L"Da:%4d-%02d-%02d %02d:%02d:%02d|", now.GetYear(), now.GetMonth(), now.GetDay(),
            now.GetHour(), now.GetMinute(), now.GetSecond());
        Append(line, text.GetText(), room);
    }
    if (m_bTime) {
        String::Format(&text, L"Ti:%d|", (int)(Clock::GetNow() - Time(m_start)));
        Append(line, text.GetText(), room);
    }
    if (m_bSharedTime && g_sharedTimeSource != 0) {
        String::Format(&text, g_szSharedTime2, g_sharedTimeSource());
        Append(line, text.GetText(), room);
    }
    if (m_bStation) {
        unsigned int station = g_stationSource != 0 ? g_stationSource() : 0;
        if (station == 0) {
            String::Format(&text, L"S:unknown|");
        } else {
            String::Format(&text, L"S:%x|", station);
        }
        Append(line, text.GetText(), room);
    }
    if (m_bConnection) {
        unsigned int connection = g_connectionSource != 0 ? g_connectionSource() : 0;
        if (connection == 0) {
            String::Format(&text, L"CID:unknown|");
        } else {
            String::Format(&text, L"CID:%d|", connection);
        }
        Append(line, text.GetText(), room);
    }
    if (m_bPrincipal) {
        unsigned int principal = g_principalSource != 0 ? g_principalSource() : 0;
        if (principal == 0) {
            String::Format(&text, L"PID:unknown|");
        } else {
            String::Format(&text, L"PID:%d|", principal);
        }
        Append(line, text.GetText(), room);
    }
    if (m_bContext) {
        unsigned int context = g_contextSource != 0 ? g_contextSource() : 0;
        if (context == 0) {
            String::Format(&text, L"Co:unknown|");
        } else {
            String::Format(&text, L"Co:%d|", context);
        }
        Append(line, text.GetText(), room);
    }
}

// TraceFormatter::EndHead -- closes the bracket, or takes it away when nothing is in it. The name is invented.
void TraceFormatter::EndHead(wchar_t *line, unsigned int room)
{
    if (wcslen(line) == 1) {
        line[0] = 0;
        return;
    }
    line[wcslen(line) - 1] = 0;
    Append(line, L") ", room);
}

// TraceFormatter::AppendIndent -- moves the text to the right. The name is invented.
void TraceFormatter::AppendIndent(wchar_t *line, unsigned int room)
{
    if (m_columns > 0) {
        wchar_t spaces[32] = L"                         ";
        if (m_columns < 32) {
            spaces[m_columns] = 0;
        }
        Append(line, spaces, room);
    }
}

} // namespace Quazal
