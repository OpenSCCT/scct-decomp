// last_error.cpp -- the last error of each thread of the Quazal Net-Z library
#include "last_error.h"

namespace Quazal {

template class ThreadVariable<unsigned int>;

// SignalError -- notes an error for the calling thread. The name is invented.
void SignalError(const wchar_t *, unsigned int, unsigned int code, unsigned int systemError)
{
    g_lastErrorCode = code;
    g_lastSystemError = systemError;
}

// ClearLastError -- forgets the last error of the calling thread. The name is invented.
void ClearLastError()
{
    SignalError(0, 0, 0, 0);
}

// GetLastErrorCode -- the last error of the calling thread. The name is invented.
unsigned int GetLastErrorCode()
{
    return g_lastErrorCode;
}

// GetLastSystemError -- the Win32 code that came with the last error of the calling thread. The name is invented.
unsigned int GetLastSystemError()
{
    return g_lastSystemError;
}

// ReadLastError -- reads both values of the calling thread and drops them. The name is invented.
void ReadLastError(unsigned int)
{
    (unsigned int &)g_lastSystemError;
    (unsigned int &)g_lastErrorCode;
}

} // namespace Quazal
