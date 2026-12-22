// versus_parse_number_link.cpp -- the callee Parse(INT&), whole, for the link of its callers
//
// Lets the link choose the convention Parse has in retail. Its own unit is versus-vd-12440.
#include "versus_core_natives.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// Parse: reads the number that follows a key.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        Value = appAtoi(Found + appStrlen(Match));
        return 1;
    }
    return 0;
}
