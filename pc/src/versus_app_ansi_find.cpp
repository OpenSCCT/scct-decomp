// versus_app_ansi_find.cpp -- the case-insensitive search in ANSI text
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) int __cdecl tolower(int Character);
__declspec(dllimport) int __cdecl toupper(int Character);
__declspec(dllimport) char *__cdecl strstr(const char *Text, const char *Find);
__declspec(dllimport) int __cdecl _strnicmp(const char *Text1, const char *Text2, unsigned int Count);
unsigned int __cdecl strlen(const char *Text);
}
#pragma intrinsic(strlen)

// A one-letter text. The original most likely initialised two character arrays from "x" and "X"
// with unpooled strings; the named texts stand for those literals.
struct FLetterText
{
    ANSICHAR Text[2];
};
extern const FLetterText LowerLetterText; // "x"
extern const FLetterText UpperLetterText; // "X"

// appStrfindAnsi: the first place Find occurs in Str, whatever the case of either.
__declspec(noinline) ANSICHAR *appStrfindAnsi(ANSICHAR *Str, const ANSICHAR *Find)
{
    FLetterText Lower = LowerLetterText;
    FLetterText Upper = UpperLetterText;
    ANSICHAR *Found = 0;
    if (!Str || !Find || !*Find)
        return Str;
    INT Length = strlen(Find);
    Lower.Text[0] = tolower(*Find);
    ANSICHAR *Current = Str;
    do {
        Current = strstr(Current, Lower.Text);
        if (!Current)
            break;
        if (_strnicmp(Current, Find, Length) == 0)
            Found = Current;
        Current++;
    } while (!Found);
    Upper.Text[0] = toupper(*Find);
    if (Lower.Text[0] != Upper.Text[0]) {
        Current = strstr(Str, Upper.Text);
        while (Current) {
            if (_strnicmp(Current, Find, Length) == 0) {
                if (Found && Current >= Found)
                    return Found;
                return Current;
            }
            Current++;
            Current = strstr(Current, Upper.Text);
        }
    }
    return Found;
}

// Scaffolding for the link, not part of the unit.
void Driver_f570(ANSICHAR **Text)
{
    Text[1] = appStrfindAnsi(Text[0], Text[2]);
    Text[3] = appStrfindAnsi(Text[1], Text[4]);
}
