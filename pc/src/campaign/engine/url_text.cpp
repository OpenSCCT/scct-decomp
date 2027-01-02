// url_text.cpp -- FURL: adding an option and writing the address as text
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "url.h"

// FString::operator+=, 0x9850: adds a text at the end. The compiler sees here that it keeps no pointer to the string.
// FAKEMATCH: the original is the inline function of core/fstring_inline.h, which stays a call at every place below. Why
// the compiler did not expand it is not established; noinline gives the calls.
__declspec(noinline) FString &FString::operator+=(const TCHAR *Str)
{
    if (ArrayNum) {
        INT Index = ArrayNum - 1;
        Add(appStrlen(Str));
        appStrcpy(&(*this)(Index), Str);
    } else if (*Str) {
        Add(appStrlen(Str) + 1);
        appStrcpy(&(*this)(0), Str);
    }
    return *this;
}

// FURL::AddOption: adds an option, or replaces the one with the same key. Found between the other functions of the
// class; the same function in Versus gives the name.
void FURL::AddOption(const TCHAR *Str)
{
    INT Match = appStrchr(Str, '=') ? appStrchr(Str, '=') + 1 - Str : appStrlen(Str) + 1;
    INT i;
    for (i = 0; i < Op.Num(); i++)
        if (appStrnicmp(*Op(i), Str, Match) == 0)
            break;
    if (i == Op.Num()) {
        new (Op) FString(Str);
    } else {
        check(i < Op.Num());
        Op(i) = Str;
    }
}

// FURL::String: the address as text. Without FullyQualified the protocol is left out when it is the default one. The
// name is that of the same function in Versus.
FString FURL::String(UBOOL FullyQualified) const
{
    FString Result;
    if (Protocol != DefaultProtocol || FullyQualified) {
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
        Result += L"?";
        Result += *Op(i);
    }
    if (Portal.Num()) {
        Result += L"#";
        Result += *Portal;
    }
    return Result;
}
