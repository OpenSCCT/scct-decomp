// url_options_link.cpp -- FURL's queries, linked in as context
//
// The bodies of the units at 0xa7d70 and 0x1343a0 to 0x1345b0 under the names the game
// engine calls them by. They give callers retail's register conventions. Never a unit of its own.
#include "game_engine_layout.h"

UBOOL FURL::HasOption(const TCHAR *Test) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsicmp(*Op(i), Test) == 0)
            return 1;
    }
    return 0;
}

const TCHAR *FURL::GetOption(const TCHAR *Match, const TCHAR *Default) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Match, (INT)wcslen(Match)) == 0)
            return *Op(i) + (INT)wcslen(Match);
    }
    return Default;
}

// The functions the assignment at 0xe97d0 calls.
template <> __declspec(noinline) void TArray<FString>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FString();
    FArray::Empty(sizeof(FString), Slack);
}

template <> __declspec(noinline)
TArray<FString> &TArray<FString>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++) {
            INT Index = FArray::Add(1, sizeof(FString));
            new (&(*this)(Index)) FString(Other(i));
        }
    }
    return *this;
}

// The function of the unit at 0xc550.
template <> __declspec(noinline) TArray<FString>::TArray(const TArray &Other)
{
    ArrayNum = ArrayMax = Other.ArrayNum;
    if (ArrayMax)
        Data = GMalloc->Malloc(ArrayMax * sizeof(FString), L"FArray");
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++) {
        INT Index = FArray::Add(1, sizeof(FString));
        new (&(*this)(Index)) FString(Other(i));
    }
}

extern FString FURL_DefaultProtocol;

UBOOL FURL::IsInternal() const
{
    return _wcsicmp(*Protocol, *FURL_DefaultProtocol) == 0;
}

UBOOL FURL::IsLocalInternal() const
{
    return IsInternal() && Host.Len() == 0;
}

// FAKEMATCH: stands for retail's constructor at RVA 0x133560, which parses the text.
FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
    : Protocol(L"unreal"), Host(L""), Port(Type), Map(TextURL), Portal(L""), Valid(1)
{
    try {
        if (Base) {
            Protocol = Base->Protocol;
            Host = Base->Host;
        }
    } catch (...) {
        Valid = 0;
    }
}

FURL::~FURL()
{
}

extern "C" __declspec(dllimport) void *__stdcall ShellExecuteW(void *Window, const TCHAR *Verb,
    const TCHAR *File, const TCHAR *Parms, const TCHAR *Directory, INT Show);

// The function of the unit at 0xdf20, without its branch for ANSI systems.
void appLaunchURL(const TCHAR *URL, const TCHAR *Parms, FString *Error)
{
    INT Code = (INT)ShellExecuteW(0, L"open", URL, Parms ? Parms : L"", L"", 1);
    if (Error)
        *Error = Code <= 32 ? L"failed" : L"";
}

// Scaffolding for the link, not part of a unit.
void Driver_URL(const TCHAR *Text, INT *Values)
{
    FURL A(0, Text, TRAVEL_Absolute);
    FURL B(&A, Text + 1, TRAVEL_Partial);
    FURL C(B);
    A = C;
    Values[0] = A.Valid;
    Values[1] = B.Valid;
}
