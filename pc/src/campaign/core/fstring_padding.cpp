// fstring_padding.cpp -- strings of one character, and strings filled up with blanks
#include "containers.h"

// FString::Chr (0x3ce710): a string of one character. The name is that of Versus.
FString FString::Chr(TCHAR Ch)
{
    TCHAR Text[2] = { Ch, 0 };
    return FString(Text);
}

// Both strings in one. The name is invented: the image keeps no call of it.
static inline FString Joined(const FString &First, const FString &Second)
{
    return First + *Second;
}

// FString::LeftPad (0x3ce740): this string behind as many blanks as it needs to have Count characters. The name is
// that of Versus.
FString FString::LeftPad(INT Count) const
{
    INT Missing = Count - Len();
    if (Missing > 0) {
        TCHAR *Blanks = (TCHAR *)appAlloca((Missing + 1) * sizeof(TCHAR));
        INT i;
        for (i = 0; i < Missing; i++)
            Blanks[i] = ' ';
        Blanks[i] = 0;
        return Joined(FString(Blanks), *this);
    }
    return *this;
}

// FString::RightPad (0x3ce830): this string in front of as many blanks as it needs to have Count characters. The
// name is that of Versus.
FString FString::RightPad(INT Count) const
{
    INT Missing = Count - Len();
    if (Missing > 0) {
        TCHAR *Blanks = (TCHAR *)appAlloca((Missing + 1) * sizeof(TCHAR));
        INT i;
        for (i = 0; i < Missing; i++)
            Blanks[i] = ' ';
        Blanks[i] = 0;
        return *this + *FString(Blanks);
    }
    return *this;
}
