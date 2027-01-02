// last_error.h -- the last error of each thread of the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_LAST_ERROR_H
#define CAMPAIGN_QUAZAL_LAST_ERROR_H

#include "thread_variable.h"

#include <stddef.h>

namespace Quazal {

extern ThreadVariable<unsigned int> g_lastSystemError;   // 0x1131a6cc
extern ThreadVariable<unsigned int> g_lastErrorCode;     // 0x1131a6e4

unsigned int GetLastErrorCode();        // 0x4978a0: the name is invented.
unsigned int GetLastSystemError();      // 0x4978b0: the name is invented.
void ReadLastError(unsigned int unread);        // 0x4978c0: the name is invented.

// Notes an error for the calling thread. The place is not kept in this build. The name is invented.
void SignalError(const wchar_t *file, unsigned int line, unsigned int code, unsigned int systemError);  // 0x4977f0
void ClearLastError();                  // 0x497880: the name is invented.

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_LAST_ERROR_H
