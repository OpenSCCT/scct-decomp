// versus_game_engine_exec_link.cpp -- what the console commands of the game engine call
//
// Linked in as context: the bodies are those of the units at the addresses given, and they give
// UGameEngine::Exec retail's register conventions. Never a unit of its own.
#include "versus_game_engine_exec_layout.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B,
                                                       unsigned int Count);

inline UBOOL appIsAlnum(TCHAR c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline INT appStrnicmp(const TCHAR *A, const TCHAR *B, INT Count)
{
    return _wcsnicmp(A, B, Count);
}

// ParseCommand, 0x125e0
__declspec(noinline) UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match)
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

// ParseToken, 0x126c0
__declspec(noinline) UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen,
                                      UBOOL UseEscape)
{
    INT Len = 0;
    while (*Stream == ' ' || *Stream == '\t')
        ++Stream;
    if (*Stream == '"') {
        ++Stream;
        while (*Stream && *Stream != '"' && Len + 1 < MaxLen) {
            TCHAR c = *Stream++;
            if (c == '\\' && UseEscape) {
                c = *Stream++;
                if (!c)
                    break;
            }
            Result[Len++] = c;
        }
        if (*Stream == '"')
            ++Stream;
    } else {
        for (; *Stream && *Stream != ' ' && *Stream != '\t'; ++Stream)
            if (Len + 1 < MaxLen)
                Result[Len++] = *Stream;
    }
    Result[Len] = 0;
    return Len != 0;
}

// ALevelInfo::eventServerTravel, 0xedf80
__declspec(noinline) void ALevelInfo::eventServerTravel(const FString &URL, UBOOL bItems)
{
    struct FServerTravelParms {
        FString URL;
        UBOOL   bItems;
    } Parms;
    Parms.URL = URL;
    Parms.bItems = bItems;
    ProcessEvent(FindFunctionChecked(NAME_ServerTravel), &Parms);
}

// AGameInfo::eventBroadcast, 0xedef0
__declspec(noinline) void AGameInfo::eventBroadcast(AActor *Sender, const FString &Msg, FName Type)
{
    struct FBroadcastParms {
        AActor *Sender;
        FString Msg;
        FName   Type;
    } Parms;
    Parms.Sender = Sender;
    Parms.Msg = Msg;
    Parms.Type = Type;
    ProcessEvent(FindFunctionChecked(NAME_Broadcast), &Parms);
}
