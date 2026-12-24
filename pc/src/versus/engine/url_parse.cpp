// url_parse.cpp -- reading a URL from text

#include "url_parse.h"
#include <stdarg.h>
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "url_copy.h"
#include "url_destroy.h"

// The first '?' or '#' in Text, where a URL's options or its portal begin. Name invented.
inline TCHAR *FindSeparator(TCHAR *Text)
{
    TCHAR *Option = appStrchr(Text, '?');
    TCHAR *Portal = appStrchr(Text, '#');
    return Option && (!Portal || Option < Portal) ? Option : Portal;
}

// FURL::FURL, 0x133560: reads TextURL. A partial or relative one takes what it leaves out from
// Base.
FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
    : Protocol(DefaultProtocol)
    , Host(DefaultHost)
    , Port(DefaultPort)
    , Map(DefaultMap)
    , Op()
    , Portal(DefaultPortal)
    , Valid(1)
{
    TCHAR Temp[1024];
    TCHAR *URL = Temp;
    appStrncpy(Temp, TextURL, 1024);

    if (Type == TRAVEL_Relative) {
        Protocol = Base->Protocol;
        Host = Base->Host;
        Map = Base->Map;
        Portal = Base->Portal;
        Port = Base->Port;
    }
    if (Type == TRAVEL_Relative || Type == TRAVEL_Partial) {
        // Options that ask for something once are not passed on.
        for (INT i = 0; i < Base->Op.Num(); i++) {
            if (appStricmp(*Base->Op(i), L"PUSH") != 0
                    && appStricmp(*Base->Op(i), L"POP") != 0
                    && appStricmp(*Base->Op(i), L"PEER") != 0
                    && appStricmp(*Base->Op(i), L"LOAD") != 0
                    && appStricmp(*Base->Op(i), L"QUIET") != 0)
                new (Op) FString(Base->Op(i));
        }
    }

    while (*URL == ' ')
        URL++;

    // The options and the portal come off the end.
    TCHAR *s = FindSeparator(URL);
    if (s) {
        TCHAR OptionChar = *s;
        TCHAR NextChar = 0;
        *s++ = 0;
        do {
            TCHAR *t = FindSeparator(s);
            if (t) {
                NextChar = *t;
                *t++ = 0;
            }
            if (appStrchr(s, ' ')) {
                *this = FURL();
                Valid = 0;
                return;
            }
            if (OptionChar == '?')
                AddOption(s);
            else
                Portal = s;
            s = t;
            OptionChar = NextChar;
        } while (s);
    }

    UBOOL FarHost = 0;
    UBOOL FarMap = 0;
    if (appStrlen(URL) > 2 && URL[1] == ':') {
        // A file name with a drive.
        Protocol = DefaultProtocol;
        Host = DefaultHost;
        Map = URL;
        Portal = DefaultPortal;
        URL = 0;
        FarHost = 1;
        FarMap = 1;
        Host = L"";
    } else {
        // A protocol.
        if (appStrchr(URL, ':') && appStrchr(URL, ':') > URL + 1
                && (!appStrchr(URL, '.') || appStrchr(URL, ':') < appStrchr(URL, '.'))) {
            TCHAR *Start = URL;
            URL = appStrchr(URL, ':');
            *URL++ = 0;
            Protocol = Start;
        }

        // Two slashes come before a host.
        if (*URL == '/') {
            URL++;
            if (*URL++ != '/') {
                *this = FURL();
                Valid = 0;
                return;
            }
            FarHost = 1;
            Host = L"";
        }

        // A name with a dot is a host too, unless it is a map's or a saved game's file.
        TCHAR *Dot = appStrchr(URL, '.');
        if (Dot && Dot - URL > 0
                && (appStrnicmp(Dot + 1, *DefaultMapExt, DefaultMapExt.Len()) != 0
                    || appIsAlnum(Dot[DefaultMapExt.Len() + 1]))
                && (appStrnicmp(Dot + 1, *DefaultSaveExt, DefaultSaveExt.Len()) != 0
                    || appIsAlnum(Dot[DefaultSaveExt.Len() + 1]))) {
            TCHAR *Start = URL;
            URL = appStrchr(URL, '/');
            if (URL)
                *URL++ = 0;
            TCHAR *PortText = appStrchr(Start, ':');
            if (PortText) {
                *PortText++ = 0;
                Port = appAtoi(PortText);
            }
            Host = Start;
            if (appStricmp(*Protocol, *DefaultProtocol) == 0)
                Map = DefaultMap;
            else
                Map = L"";
            FarHost = 1;
        }
    }

    // A new game keeps who the player is.
    if (Type == TRAVEL_Absolute && Base && IsInternal()) {
        for (INT i = 0; i < Base->Op.Num(); i++) {
            if (appStrnicmp(*Base->Op(i), L"Name=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Team=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Class=", 6) == 0
                    || appStrnicmp(*Base->Op(i), L"Skin=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Face=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Voice=", 6) == 0
                    || appStrnicmp(*Base->Op(i), L"OverrideClass=", 14) == 0) {
                TCHAR Key[100];
                TCHAR *Value = appStrchr(*Base->Op(i), '=');
                if (Value)
                    appStrncpy(Key, *Base->Op(i), Value - *Base->Op(i) + 1);
                else
                    appStrcpy(Key, *Base->Op(i));
                if (appStrcmp(GetOption(Key, L""), L"") == 0)
                    new (Op) FString(Base->Op(i));
            }
        }
    }

    // What is left names the map, and perhaps a portal behind a slash.
    if (URL && *URL) {
        if (appStricmp(*Protocol, *DefaultProtocol) == 0) {
            FarMap = 1;
            TCHAR *Slash = appStrchr(URL, '/');
            if (Slash) {
                *Slash++ = 0;
                TCHAR *Next = appStrchr(Slash, '/');
                if (Next) {
                    *Next++ = 0;
                    if (*Next) {
                        *this = FURL();
                        Valid = 0;
                        return;
                    }
                }
                Portal = Slash;
            }
        }
        Map = URL;
    }

    UBOOL bBad = appStrchr(*Protocol, ' ') || appStrchr(*Host, ' ') || appStrchr(*Portal, ' ')
            || (!FarHost && !FarMap && !Op.Num());
    if (bBad) {
        *this = FURL();
        Valid = 0;
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_133560(FURL *Base, const TCHAR *Text)
{
    Escape(&GMalloc);
    Escape(&FURL::DefaultProtocol);
    Escape(&FURL::DefaultHost);
    Escape(&FURL::DefaultMap);
    Escape(&FURL::DefaultPortal);
    Escape(&FURL::DefaultMapExt);
    Escape(&FURL::DefaultSaveExt);
    Escape(&FURL::DefaultPort);
    FURL First(Base, Text, TRAVEL_Absolute);
    FURL Second(&First, Text, TRAVEL_Partial);
    Escape(&First);
    Escape(&Second);
}

// The companion of core/core_link.cpp for FString: never a unit of its own, only ltcg_context.
// The bodies follow the units in core/string.cpp, core/string_operators.cpp and
// core/fstring_printf.cpp, without the TArray base those spell out. core/string_users.cpp holds
// all but operator=(const TCHAR *) to the ordinary convention, as retail does.

// The link reads the functions below as context. Other sources record them.

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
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

__declspec(noinline) FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str) {
        INT Num = ArrayNum;
        INT Len = (INT)wcslen(Str);
        if (Num) {
            FArray::Add(Len, sizeof(TCHAR));
            wcscpy((TCHAR *)Data + Num - 1, Str);
        } else {
            FArray::Add(Len + 1, sizeof(TCHAR));
            wcscpy((TCHAR *)Data, Str);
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

// Each body follows the recorded unit named above it. They give the reader the places where these
// functions take their arguments. Never a unit of its own.

// FURL::FURL (versus-vd-133490)
FURL::FURL(const TCHAR *LocalFilename)
    : Protocol(DefaultProtocol)
    , Host(DefaultHost)
    , Port(DefaultPort)
    , Map(LocalFilename ? FString(LocalFilename) : DefaultMap)
    , Op()
    , Portal(DefaultPortal)
    , Valid(1)
{
}

// FURL::IsInternal (versus-vd-1343a0)
UBOOL FURL::IsInternal() const
{
    return appStricmp(*Protocol, *DefaultProtocol) == 0;
}

// FURL::GetOption (versus-vd-1345b0)
const TCHAR *FURL::GetOption(const TCHAR *Match, const TCHAR *Default) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (appStrnicmp(*Op(i), Match, appStrlen(Match)) == 0)
            return *Op(i) + appStrlen(Match);
    }
    return Default;
}

// FURL::AddOption (versus-url-add-option)
void FURL::AddOption(const TCHAR *Str)
{
    INT Match = wcschr(Str, '=') ? wcschr(Str, '=') + 1 - Str : appStrlen(Str) + 1;
    INT i;
    for (i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Str, Match) == 0)
            break;
    }
    if (i == Op.Num())
        new (Op) FString(Str);
    else
        Op(i) = Str;
}

void Driver_URLParts(FURL *URL, const TCHAR *Text)
{
    Escape(&GMalloc);
    FURL Plain(Text);
    FURL Other(Text + 1);
    URL->AddOption(Text);
    Escape(&Plain);
    Escape(&Other);
}
