// versus_url_string_write.cpp -- FURL::String: writes the address of a level out as text
#include "versus_url_layout.h"

inline INT AddChars(FArray *Array, INT Count) { return Array->Add(Count, sizeof(TCHAR)); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

// FAKEMATCH: the original is FString::operator!= (0x92bf0), which the link expands at two of the
// three calls below.
inline UBOOL DiffersInPlace(const FString &A, const FString &B)
{
    return appStricmp(*A, *B) != 0;
}

// FAKEMATCH: the original is FString::operator+= (0x4930), which the link expands at three of the
// calls below.
inline void AppendInPlace(FString &Text, const TCHAR *Str)
{
    if (*Str) {
        if (Text.ArrayNum) {
            INT Index = Text.ArrayNum - 1;
            AddChars(&Text, appStrlen(Str));
            appStrcpy((TCHAR *)Text.Data + Index, Str);
        } else {
            AddChars(&Text, appStrlen(Str) + 1);
            appStrcpy((TCHAR *)Text.Data, Str);
        }
    }
}

// FAKEMATCH: the original is likely FString::operator+= with another string, expanded in place.
inline void AppendInPlace(FString &Text, const FString &Other)
{
    if (Other.ArrayNum)
        AppendInPlace(Text, (const TCHAR *)Other.Data);
}

// FAKEMATCH: the original is a plain Text += Str; the extra level stands for how far the link had
// expanded this call before it gave up.
inline FString &Append(FString &Text, const TCHAR *Str) { return Text += Str; }

// FURL::String
FString FURL::String(UBOOL bFullyQualified) const
{
    FString Result;

    if (DiffersInPlace(Protocol, DefaultProtocol) || bFullyQualified) {
        Result += *Protocol;
        Result += L":";
        if (Host != DefaultHost)
            Result += L"//";
    }
    if (DiffersInPlace(Host, DefaultHost) || Port != DefaultPort) {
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
        AppendInPlace(Result, Op(i));
    }
    if (Portal.Num()) {
        AppendInPlace(Result, L"#");
        Append(Result, *Portal);
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_url_string_write(const FURL *A, const FURL *B, UBOOL bFullyQualified)
{
    Escape(&FURL::DefaultProtocol);
    Escape(&FURL::DefaultHost);
    Escape(&FURL::DefaultPort);
    Escape(&A->String(bFullyQualified));
    Escape(&B->String(0));
}
