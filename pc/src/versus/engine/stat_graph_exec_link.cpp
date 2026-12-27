// stat_graph_exec_link.cpp -- the numbers FStatGraph::Exec reads, linked in as context
//
// Their own units are versus-vd-12400 and versus-vd-12440 in core/parse_ubool.cpp. That file brings
// a second appStrfind, which clashes with the one of core/parse.cpp.
#include "../build.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *S);
extern "C" __declspec(dllimport) double __cdecl atof(const char *S);
extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *S);
char *appToAnsi(const TCHAR *Str, char *Buffer);
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find);

inline INT appStrlen(const TCHAR *S) { return (INT)wcslen(S); }
inline INT appAtoi(const TCHAR *S) { return _wtoi(S); }

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Temp = appStrfind(Stream, Match);
    if (Temp == 0)
        return 0;
    Temp += wcslen(Match);
    Value = _wtoi(Temp);
    return 1;
}

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value)
{
    const TCHAR *Temp = appStrfind(Stream, Match);
    if (Temp == 0)
        return 0;
    Temp += wcslen(Match);
    Value = (FLOAT)atof(appToAnsi(Temp, 0));
    return 1;
}

