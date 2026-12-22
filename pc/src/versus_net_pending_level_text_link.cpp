// versus_net_pending_level_text_link.cpp -- what a joining level's text handler calls, linked in
// as context
//
// The functions of the units at the addresses given, under the names the handler calls them by.
// They give it retail's register conventions. Never a unit of its own.
#include "versus_net_pending_level_text.h"

extern "C" __declspec(dllimport) unsigned long __cdecl wcstoul(const TCHAR *Text, TCHAR **End,
                                                               int Base);

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
                                                        unsigned int Count);

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);

template <class T> inline T Clamp(T X, T Min, T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
extern TCHAR GTrue[];                       // localized "True"

// 0x12210
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value)
{
    TCHAR Text[4096] = L"";
    if (Parse(Stream, Match, Text, 4096)) {
        Value = Text;
        return 1;
    }
    return 0;
}

// 0x12370
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, DWORD &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        TCHAR *End;
        Value = wcstoul(Found + appStrlen(Match), &End, 10);
        return 1;
    }
    return 0;
}

// 0x12440
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        Value = appAtoi(Found + appStrlen(Match));
        return 1;
    }
    return 0;
}

// 0x12480
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value)
{
    TCHAR Text[16];
    if (Parse(Stream, Match, Text, 16)) {
        Value = !appStricmp(Text, L"On") || !appStricmp(Text, L"True") || !appStricmp(Text, GTrue)
                || !appStricmp(Text, L"1");
        return 1;
    }
    return 0;
}

// 0x12520
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Guid)
{
    TCHAR Text[256];
    if (!Parse(Stream, Match, Text, 256))
        return 0;
    Guid.A = Guid.B = Guid.C = Guid.D = 0;
    if (wcslen(Text) == 32) {
        TCHAR *End;
        Guid.D = wcstoul(Text + 24, &End, 16);
        Text[24] = 0;
        Guid.C = wcstoul(Text + 16, &End, 16);
        Text[16] = 0;
        Guid.B = wcstoul(Text + 8, &End, 16);
        Text[8] = 0;
        Guid.A = wcstoul(Text, &End, 16);
    }
    return 1;
}

// 0x4af0
FString::FString(INT Count, const TCHAR *Text) : FArray(Count ? Count + 1 : 0, sizeof(TCHAR))
{
    if (ArrayNum)
        appStrncpy((TCHAR *)Data, Text, Count + 1);
}

// 0xf7d0
FString FString::Left(INT Count) const
{
    return FString(Clamp(Count, 0, Len()), **this);
}

// 0xf750
UBOOL FString::operator==(const TCHAR *Other) const
{
    return appStricmp(**this, Other) == 0;
}

// 0xc550
template <class T> TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}

// 0xca9b0
FURL::FURL(const FURL &Other)
    : Protocol(Other.Protocol), Host(Other.Host), Port(Other.Port), Map(Other.Map), Op(Other.Op),
      Portal(Other.Portal), Valid(Other.Valid)
{
}

// 0xa7d70
FURL::~FURL()
{
}

// FAKEMATCH: the original is FString::operator+= (0x4930), which the link expands at some calls of
// FURL::String and calls at the others.
inline void AppendInPlace(FString &Text, const TCHAR *Str)
{
    if (*Str) {
        if (Text.ArrayNum) {
            INT Index = Text.ArrayNum - 1;
            Text.FArray::Add(appStrlen(Str), sizeof(TCHAR));
            appStrcpy((TCHAR *)Text.Data + Index, Str);
        } else {
            Text.FArray::Add(appStrlen(Str) + 1, sizeof(TCHAR));
            appStrcpy((TCHAR *)Text.Data, Str);
        }
    }
}

// 0x134050
FString FURL::String(UBOOL bFullyQualified) const
{
    FString Result;

    if (Protocol != DefaultProtocol || bFullyQualified) {
        Result += *Protocol;
        Result += L":";
        if (Host != DefaultHost)
            Result += L"//";
    }
    if (Host != DefaultHost || Port != DefaultPort) {
        Result += *Host;
        if (Port != DefaultPort) {
            Result += L":";
            Result += *FString::Printf(L"%i", Port);
        }
        Result += L"/";
    }
    if (Map.Num())
        Result += *Map;
    for (INT i = 0; i < Op.Num(); i++) {
        AppendInPlace(Result, L"?");
        AppendInPlace(Result, *Op(i));
    }
    if (Portal.Num()) {
        AppendInPlace(Result, L"#");
        Result += *Portal;
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_net_pending_level_link(const TCHAR *Text, FURL *URL, INT *Values, DWORD *Flags,
                                   FGuid *Guid)
{
    Escape((void *)Parse(Text, Text + 1, URL->Map));
    Escape((void *)Parse(Text, Text + 2, *Values));
    Escape((void *)Parse(Text, Text + 3, *Flags));
    Escape((void *)Parse(Text, Text + 4, *Guid));
    Escape((void *)ParseUBOOL(Text, Text + 4, *Flags));
    FURL Local(*URL);
    Escape(&Local);
    FURL Second(Local);
    Escape(&Second);
    Escape(&Local.String());
    Escape(&Second.String(1));
    if (Local.Map.Left(*Values) == Text)
        Local.Op.Remove(Values[1], Values[2]);
}
