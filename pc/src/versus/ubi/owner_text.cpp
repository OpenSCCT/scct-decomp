// owner_text.cpp -- byte strings as hexadecimal text, for the game service
//
// Class and function names are ours. The two members use no member of their object.
#include "../build.h"
#include "../core/text.h"
#include "../core/app_memzero.h"

extern "C" __declspec(dllimport) int __cdecl wcsncmp(const TCHAR *A, const TCHAR *B, unsigned int Count);

#include "../service/ubi_client.h"
#include "../service/gameservice_subsystem.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

inline INT Min(INT A, INT B)
{
    return A <= B ? A : B;
}

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src)
{
    return wcscpy(Dest, Src);
}

// Appends to a string as its += does; that operator is not declared inline in this header.
static inline void AppendText(FString &Text, const TCHAR *Str)
{
    if (*Str) {
        if (Text.ArrayNum) {
            INT Index = Text.ArrayNum - 1;
            INT Count = wcslen(Str);
            Text.FArray::Add(Count, sizeof(TCHAR));
            appStrcpy(&static_cast<TCHAR *>(Text.Data)[Index], Str);
        } else {
            INT Count = wcslen(Str) + 1;
            Text.FArray::Add(Count, sizeof(TCHAR));
            appStrcpy(&static_cast<TCHAR *>(Text.Data)[0], Str);
        }
    }
}

// HexDigit: the value of the text's first character.
INT HexDigit(const TCHAR *Text)
{
    if (wcsncmp(Text, L"0", 1) == 0)
        return 0;
    if (wcsncmp(Text, L"1", 1) == 0)
        return 1;
    if (wcsncmp(Text, L"2", 1) == 0)
        return 2;
    if (wcsncmp(Text, L"3", 1) == 0)
        return 3;
    if (wcsncmp(Text, L"4", 1) == 0)
        return 4;
    if (wcsncmp(Text, L"5", 1) == 0)
        return 5;
    if (wcsncmp(Text, L"6", 1) == 0)
        return 6;
    if (wcsncmp(Text, L"7", 1) == 0)
        return 7;
    if (wcsncmp(Text, L"8", 1) == 0)
        return 8;
    if (wcsncmp(Text, L"9", 1) == 0)
        return 9;
    if (wcsncmp(Text, L"a", 1) == 0)
        return 10;
    if (wcsncmp(Text, L"b", 1) == 0)
        return 11;
    if (wcsncmp(Text, L"c", 1) == 0)
        return 12;
    if (wcsncmp(Text, L"d", 1) == 0)
        return 13;
    if (wcsncmp(Text, L"e", 1) == 0)
        return 14;
    if (wcsncmp(Text, L"f", 1) == 0)
        return 15;
    if (wcsncmp(Text, L"A", 1) == 0)
        return 10;
    if (wcsncmp(Text, L"B", 1) == 0)
        return 11;
    if (wcsncmp(Text, L"C", 1) == 0)
        return 12;
    if (wcsncmp(Text, L"D", 1) == 0)
        return 13;
    if (wcsncmp(Text, L"E", 1) == 0)
        return 14;
    if (wcsncmp(Text, L"F", 1) == 0)
        return 15;
    return 0;
}

// UGameServiceSubsystem::FormatBytes: two digits for each byte.
FString UGameServiceSubsystem::FormatBytes(const void *Bytes, INT Count)
{
    FString Result;
    FString Digits;
    for (INT i = 0; i < Count; i++) {
        INT Value = static_cast<const BYTE *>(Bytes)[i];
        Digits = FString::Printf(L"%2.2X", Value);
        AppendText(Result, *Digits);
    }
    return Result;
}

// UGameServiceSubsystem::ParseAuthId: the bytes the text gives, 127 at most; nothing checks the target's size.
void UGameServiceSubsystem::ParseAuthId(FString Text, FAuthId *AuthId)
{
    INT i = 0;
    appMemzero(AuthId, sizeof(void *));
    INT Length = Min(Text.Len(), 254);
    Length >>= 1;
    FString Digit;
    for (; i < Length; i++) {
        Digit = Text.Mid(i * 2, 1);
        INT Value = HexDigit(*Digit);
        Digit = Text.Mid(i * 2 + 1, 1);
        INT Low = HexDigit(*Digit);
        Value = (Value << 4) + Low;
        reinterpret_cast<BYTE *>(AuthId)[i] = Value;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_OwnerText(UGameServiceSubsystem *Owner, FString *Texts, FAuthId *AuthId, INT Count)
{
    Owner->ParseAuthId(Texts[0], AuthId);
    Texts[1] = Owner->FormatBytes(AuthId, Count);
    Owner[1].ParseAuthId(Texts[2], AuthId);
    Texts[3] = Owner[1].FormatBytes(Texts, Count + 1);
}
