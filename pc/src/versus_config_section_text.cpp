// versus_config_section_text.cpp -- a configuration file as one text
#include "versus_config_text.h"

// FString::operator+=, expanded at each of the appends below
inline FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str) {
        if (ArrayNum) {
            INT Index = ArrayNum - 1;
            TArray<TCHAR>::Add(appStrlen(Str));
            appStrcpy(&(*this)(Index), Str);
        } else {
            TArray<TCHAR>::Add(appStrlen(Str) + 1);
            appStrcpy(&(*this)(0), Str);
        }
    }
    return *this;
}

// FAKEMATCH: the original is FString. Retail expands the destructor and one of the two
// FArray::Add calls (0x44e0) at the second and third append and calls them at the first; this
// build would treat all three alike.
class FStringExpanded : public TArray<TCHAR> {
public:
    __forceinline ~FStringExpanded()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    static FStringExpanded __cdecl Printf(const TCHAR *Format, ...);

    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
};

// FAKEMATCH: the original is FArray::Add, 0x44e0.
__forceinline void AddExpanded(FArray &Array, INT Count, INT ElementSize)
{
    if ((Array.ArrayNum += Count) > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * ElementSize, L"FArray::Add");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * ElementSize, L"FArray");
    }
}

__forceinline void AddExpanded(TArray<TCHAR> &Array, INT Count)
{
    AddExpanded(Array, Count, sizeof(TCHAR));
}

// FAKEMATCH: the original is FString::operator+=, as above.
__forceinline void AppendExpanded(FString &Text, const FStringExpanded &Other)
{
    const TCHAR *Str = *Other;
    if (*Str) {
        if (Text.Num()) {
            INT Index = Text.Num() - 1;
            AddExpanded(Text, appStrlen(Str));
            appStrcpy(&Text(Index), Str);
        } else {
            Text.TArray<TCHAR>::Add(appStrlen(Str) + 1);
            appStrcpy(&Text(0), Str);
        }
    }
}

// guess: appends every section and its values to a text
void FConfigFile::WriteToText(FString &Text)
{
    for (FConfigFile::TIterator It(*this); It; ++It) {
        Text += FString::Printf(L"[%s]\r\n", *It.Key());
        for (FConfigSection::TIterator It2(It.Value()); It2; ++It2)
            AppendExpanded(Text, FStringExpanded::Printf(L"%s=%s\r\n", *It2.Key(), *It2.Value()));
        AppendExpanded(Text, FStringExpanded::Printf(LineTerminator));
    }
}

// Scaffolding for the link, not part of the unit.
FString &GetText();
FConfigFile *GetFile();
void Escape(void *);
void Driver_fd50()
{
    Escape(&GMalloc);
    GetFile()->WriteToText(GetText());
}
