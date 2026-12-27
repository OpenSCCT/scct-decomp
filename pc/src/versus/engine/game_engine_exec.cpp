// game_engine_exec.cpp -- UGameEngine::Exec, the console commands of the game engine

#include "game_engine_exec_layout.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"

#define MAX_CLASS_NAME 256

// UGameEngine::Exec: carries out a console command, or hands it to the level, the game rules and
// the engine. Returns whether anyone knew the command.
UBOOL UGameEngine::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    const TCHAR *Str = Cmd;

    if (ParseCommand(&Str, L"OPEN")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport)
            SetClientTravel(Client->Viewports(0), Str, 0, TRAVEL_Partial);
        else if (!Browse(FURL(&LastURL, Str, TRAVEL_Partial), 0, Error) && Error != L"")
            Ar.Logf(L"Open failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Str, L"START")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport)
            SetClientTravel(Client->Viewports(0), Str, 0, TRAVEL_Absolute);
        else if (!Browse(FURL(&LastURL, Str, TRAVEL_Absolute), 0, Error) && Error != L"")
            Ar.Logf(L"Start failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Str, L"SERVERTRAVEL") && GIsServer && !GIsClient) {
        GLevel->GetLevelInfo()->eventServerTravel(Str, 0);
        return 1;
    } else if (GIsServer && !GIsClient && ParseCommand(&Str, L"SAY")) {
        GLevel->GetLevelInfo()->Game->eventBroadcast(0, Str);
        return 1;
    } else if (ParseCommand(&Str, L"DISCONNECT")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport) {
            if (GLevel && GLevel->NetDriver && GLevel->NetDriver->ServerConnection
                && GLevel->NetDriver->ServerConnection->Channels[0]) {
                GLevel->NetDriver->ServerConnection->Channels[0]->Close();
                GLevel->NetDriver->ServerConnection->FlushNet();
            }
            if (GPendingLevel && GPendingLevel->NetDriver
                && GPendingLevel->NetDriver->ServerConnection
                && GPendingLevel->NetDriver->ServerConnection->Channels[0]) {
                GPendingLevel->NetDriver->ServerConnection->Channels[0]->Close();
                GPendingLevel->NetDriver->ServerConnection->FlushNet();
            }
            SetClientTravel(Client->Viewports(0), L"?failed", 0, TRAVEL_Absolute);
        } else if (!Browse(FURL(&LastURL, L"?failed", TRAVEL_Absolute), 0, Error) && Error != L"")
            Ar.Logf(L"Disconnect failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Str, L"RECONNECT")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport)
            SetClientTravel(Client->Viewports(0), *LastURL.String(), 0, TRAVEL_Absolute);
        else if (!Browse(LastURL, 0, Error) && Error != L"")
            Ar.Logf(L"Reconnect failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Cmd, L"EXIT") || ParseCommand(&Cmd, L"QUIT")) {
        if (GLevel && GLevel->NetDriver && GLevel->NetDriver->ServerConnection
            && GLevel->NetDriver->ServerConnection->Channels[0]) {
            GLevel->NetDriver->ServerConnection->Channels[0]->Close();
            GLevel->NetDriver->ServerConnection->FlushNet();
        }
        if (GPendingLevel && GPendingLevel->NetDriver && GPendingLevel->NetDriver->ServerConnection
            && GPendingLevel->NetDriver->ServerConnection->Channels[0]) {
            GPendingLevel->NetDriver->ServerConnection->Channels[0]->Close();
            GPendingLevel->NetDriver->ServerConnection->FlushNet();
        }
        Ar.Log(L"Closing by request");
        appRequestExit();
        return 1;
    } else if (ParseCommand(&Str, L"GETCURRENTTICKRATE")) {
        Ar.Logf(L"%f", CurrentTickRate);
        return 1;
    } else if (ParseCommand(&Str, L"GETMAXTICKRATE")) {
        Ar.Logf(L"%f", GetMaxTickRate());
        return 1;
    } else if (ParseCommand(&Str, L"SAVEGAME")) {
        if (appIsDigit(Str[0]))
            SaveGame(appAtoi(Str));
        return 1;
    } else if (ParseCommand(&Cmd, L"SOUND_REBOOT")) {
        if (Audio) {
            UViewport *Viewport = Audio->GetViewport();
            delete Audio;
            InitAudio();
            if (Audio)
                Audio->SetViewport(Viewport);
        }
        return 1;
    } else if (GLevel && GLevel->Exec(Cmd, Ar)) {
        return 1;
    } else if (GLevel && GLevel->GetLevelInfo()->Game
               && GLevel->GetLevelInfo()->Game->ScriptConsoleExec(Cmd, Ar, 0)) {
        return 1;
    } else {
        // A client of a network game may not change the properties of actors.
        UBOOL bForbidden = 0;
        if (GLevel && GLevel->GetLevelInfo()->NetMode == NM_Client) {
            Str = Cmd;
            if (ParseCommand(&Str, L"SET")) {
                TCHAR ClassName[MAX_CLASS_NAME];
                if (ParseToken(Str, ClassName, MAX_CLASS_NAME, 1)) {
                    UClass *Class = FindObject<UClass>(ANY_PACKAGE, ClassName);
                    if (Class && Class->IsChildOf(AActor::StaticClass())
                        && !Class->IsChildOf(AGameInfo::StaticClass()))
                        bForbidden = 1;
                }
            }
        }
        if (!bForbidden && UEngine::Exec(Cmd, Ar))
            return 1;
        else
            return 0;
    }
}

// Scaffolding for the link, not part of the units.
void Driver_Exec(UGameEngine *Engine, const TCHAR *Cmd, FOutputDevice &Ar)
{
    Engine->UGameEngine::Exec(Cmd, Ar);
}

// Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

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

// The bodies of core/fstring_link.cpp, with the ones the link expands in place in some
// callers left open to it. Never a unit of its own.

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))
#define va_end(List) (List = (va_list)0)

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *, unsigned int, const TCHAR *, va_list);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

__declspec(noinline) FString::FString(const FString &Other)
    : TArray<TCHAR>(Other.ArrayNum)
{
    if (ArrayNum)
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
}

__declspec(noinline) FString::FString(const TCHAR *In)
    : TArray<TCHAR>(*In ? (INT)wcslen(In) + 1 : 0)
{
    if (ArrayNum)
        appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
}

__declspec(noinline) FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

__declspec(noinline) FString &FString::operator=(const FString &Other)
{
    if ((Other.Data || Data) && this != &Other) {
        ArrayMax = ArrayNum = Other.ArrayNum;
        if (!ArrayNum) {
            if (Data) {
                ArrayMax = ArrayNum;
                GMalloc->Free(Data);
                Data = 0;
                return *this;
            }
        }
        if (ArrayNum && !Data)
            Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
        appMemcpy(Data, *Other, ArrayNum * sizeof(TCHAR));
    }
    return *this;
}

__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
{
    if ((const void *)Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

inline INT AddChars(FArray *Array, INT Count) { return Array->Add(Count, sizeof(TCHAR)); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str) {
        if (ArrayNum) {
            INT Index = ArrayNum - 1;
            AddChars(this, (INT)wcslen(Str));
            appStrcpy((TCHAR *)Data + Index, Str);
        } else {
            AddChars(this, (INT)wcslen(Str) + 1);
            appStrcpy((TCHAR *)Data, Str);
        }
    }
    return *this;
}

FString __cdecl FString::Printf(const TCHAR *Format, ...)
{
    TCHAR Buffer[4096];
    va_list Args;
    va_start(Args, Format);
    _vsnwprintf(Buffer, sizeof(Buffer) / sizeof(Buffer[0]), Format, Args);
    va_end(Args);
    return FString(Buffer);
}
