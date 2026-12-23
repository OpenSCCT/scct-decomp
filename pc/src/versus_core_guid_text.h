// versus_core_guid_text.h -- FGuid::String, which its callers inline
#ifndef VERSUS_CORE_GUID_TEXT_H
#define VERSUS_CORE_GUID_TEXT_H

#include "versus_core_guid.h"

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// FGuid::String
inline TCHAR *FGuid::String(TCHAR *Buffer) const
{
    appSprintf(Buffer, L"%08X%08X%08X%08X", A, B, C, D);
    return Buffer;
}

#endif // VERSUS_CORE_GUID_TEXT_H
