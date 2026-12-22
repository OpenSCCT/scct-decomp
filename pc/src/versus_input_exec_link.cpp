// versus_input_exec_link.cpp -- Parse for a number, linked in as context
//
// The link expands Parse at every call in UInput::Exec. Its own copy is a unit of
// versus_vd3r_item_0074.cpp.
#include "versus_input_commands.h"

extern "C" __declspec(dllimport) double __cdecl atof(const char *Text);
char *appToAnsi(const TCHAR *Text, char *Buffer);

const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find);

inline FLOAT appAtof(const TCHAR *Text)
{
    return static_cast<FLOAT>(atof(appToAnsi(Text, 0)));
}

// Parse (0x12400)
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value)
{
    const TCHAR *Temp = appStrfind(Stream, Match);
    if (Temp == 0)
        return 0;
    Temp += appStrlen(Match);
    Value = appAtof(Temp);
    return 1;
}
