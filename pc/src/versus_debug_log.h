// versus_debug_log.h -- log lines that the game leaves out
//
// The shipped editor writes these lines to GLog or GError. The game has neither the calls nor the
// texts, only the tests around them: its build compiled the lines away with their arguments. The
// texts here are the editor's. The names of the two macros are invented.
#ifndef VERSUS_DEBUG_LOG_H
#define VERSUS_DEBUG_LOG_H

#include "versus_core_output_device.h"

#define DebugLogf   1 ? (void)0 : GLog->Logf
#define DebugErrorf 1 ? (void)0 : GError->Logf

#endif // VERSUS_DEBUG_LOG_H
