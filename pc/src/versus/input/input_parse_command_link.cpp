// input_parse_command_link.cpp -- ParseCommand, linked in as context
//
// The body is that of core/parse_line.cpp. ParseCommand is declared as unable to throw.
#include "../build.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) unsigned int wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) int _wcsnicmp(const TCHAR *A, const TCHAR *B, unsigned int Count);

// appIsAlnum
inline UBOOL appIsAlnum(TCHAR Ch)
{
    return (Ch >= 'a' && Ch <= 'z') || (Ch >= 'A' && Ch <= 'Z') || (Ch >= '0' && Ch <= '9');
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
// appStrnicmp
inline INT appStrnicmp(const TCHAR *A, const TCHAR *B, INT Count)
{
    return _wcsnicmp(A, B, Count);
}

// ParseCommand
__declspec(nothrow) UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match)
{
    while (**Stream == ' ' || **Stream == '\t')
        ++*Stream;
    if (appStrnicmp(*Stream, Match, appStrlen(Match)) == 0) {
        *Stream += appStrlen(Match);
        if (!appIsAlnum(**Stream)) {
            while (**Stream == ' ' || **Stream == '\t')
                ++*Stream;
            return 1;
        }
        *Stream -= appStrlen(Match);
    }
    return 0;
}
