// versus_system_error_link.cpp -- appGetSystemErrorMessage, linked in as context
//
// The body follows the unit versus-vd-d4d0. Retail calls it from several places; noinline stands
// for the callers this link does not have. Never a unit of its own.
typedef unsigned short TCHAR;
typedef unsigned long DWORD;
typedef int INT;

extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
extern "C" DWORD (__stdcall *slot_FormatMessageW)(DWORD Flags, const void *Source, DWORD Message,
    DWORD Language, TCHAR *Buffer, DWORD Size, char **Arguments);
enum { FORMAT_MESSAGE_FROM_SYSTEM = 0x1000, LANGUAGE_DEFAULT = 0x400 };

extern TCHAR appGetSystemErrorMessage_Msg[1024];

// appGetSystemErrorMessage
__declspec(noinline) const TCHAR *appGetSystemErrorMessage(INT Error)
{
    TCHAR *Msg = appGetSystemErrorMessage_Msg;
    *Msg = 0;
    if (Error == 0)
        Error = GetLastError();
    slot_FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM, 0, Error, LANGUAGE_DEFAULT, Msg, 1024, 0);
    if (wcschr(Msg, '\r'))
        *wcschr(Msg, '\r') = 0;
    if (wcschr(Msg, '\n'))
        *wcschr(Msg, '\n') = 0;
    return Msg;
}
