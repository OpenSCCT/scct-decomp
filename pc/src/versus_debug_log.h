// versus_debug_log.h -- log lines that the game leaves out
//
// The shipped editor writes these lines to GLog or GError. The game has neither the calls nor the
// texts, only the tests around them: its build compiled the lines away with their arguments. The
// texts here are the editor's. The names of the macros are invented.
//
// DebugCheck is the editor's assertion. The editor tests a flag that is always set, then the
// expression, logs this line and stops. In the game the flag is a constant zero: the test leaves no
// code, but the compiler still reads the whole statement, and that decides the order in which
// functions with an assertion load their floating-point operands.
#ifndef VERSUS_DEBUG_LOG_H
#define VERSUS_DEBUG_LOG_H

#include "versus_core_output_device.h"

#define DebugLogf   1 ? (void)0 : GLog->Logf
#define DebugErrorf 1 ? (void)0 : GError->Logf

TCHAR *appFromAnsi(const ANSICHAR *Text, TCHAR *Buffer);

#define DebugCheck(Expression) \
    { \
        if (0) { \
            if (!(Expression)) \
                GLog->Logf(L"Assertion failed: %s [File:%s] [Line: %i]", #Expression, \
                           appFromAnsi(__FILE__, 0), __LINE__); \
        } \
    }

#endif // VERSUS_DEBUG_LOG_H
