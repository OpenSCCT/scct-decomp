// versus_input_parse_command_link.cpp -- ParseCommand, linked in as context
//
// The body of versus_parse.cpp, which has more functions than UInput::Exec can link. Never a unit
// of its own. ParseCommand is declared as unable to throw: only then does the link treat its
// argument as not escaping, which retail's stack slots show.
#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) unsigned int wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) int _wcsnicmp(const TCHAR *A, const TCHAR *B, unsigned int Count);

inline UBOOL appIsAlnum(TCHAR Ch)
{
    return (Ch >= 'a' && Ch <= 'z') || (Ch >= 'A' && Ch <= 'Z') || (Ch >= '0' && Ch <= '9');
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline INT appStrnicmp(const TCHAR *A, const TCHAR *B, INT Count)
{
    return _wcsnicmp(A, B, Count);
}

// ParseCommand (0x125e0)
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
