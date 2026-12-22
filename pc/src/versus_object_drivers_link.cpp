// versus_object_drivers_link.cpp -- the callees of CacheDrivers, linked in as context
//
// The bodies follow the units versus-vd-4750, versus-vd-1f0b0 and its neighbour, and the name helper
// at 0x11960. Never a unit of its own; noinline stands for the callers this link does not have.

#include "versus_object_drivers.h"

void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

// FString::operator=
__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
{
    if ((const void *)Other != Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = appStrlen(Other) + 1;
                Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = appStrlen(Other) + 1;
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

// FString::operator=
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

// FString::operator+
__declspec(noinline) FString FString::operator+(const FString &Other) const
{
    return operator+(*Other);
}

// FString::Split
__declspec(noinline) UBOOL FString::Split(const FString &Separator, FString *LeftPart,
    FString *RightPart, UBOOL bRight) const
{
    INT Position = InStr(*Separator, bRight);
    if (Position < 0)
        return 0;
    if (LeftPart)
        *LeftPart = Left(Position);
    if (RightPart)
        *RightPart = Mid(Position + Separator.Len());
    return 1;
}

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
    unsigned int Count);

// FArray::Remove
__declspec(noinline) void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize,
                   (BYTE *)Data + (Index + Count) * ElementSize,
                   (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (ArrayNum) {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            } else {
                GMalloc->Free(Data);
                Data = 0;
            }
        }
    }
}

// FArray::Empty
__declspec(noinline) void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// Scaffolding for the link, not part of any unit.
void Escape(void *);
void Driver_Strings()
{
    void (FArray::*Remove)(INT, INT, INT) = &FArray::Remove;
    Escape(*(void **)&Remove);
    void (FArray::*Empty)(INT, INT) = &FArray::Empty;
    Escape(*(void **)&Empty);
    FString &(FString::*Copy)(const FString &) = &FString::operator=;
    Escape(*(void **)&Copy);
    FString (FString::*Join)(const FString &) const = &FString::operator+;
    Escape(*(void **)&Join);
    UBOOL (FString::*Split)(const FString &, FString *, FString *, UBOOL) const = &FString::Split;
    Escape(*(void **)&Split);
}

// TArray<FPreferencesInfo>::Empty
template <> __declspec(noinline) void TArray<FPreferencesInfo>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FPreferencesInfo();
    FArray::Empty(sizeof(FPreferencesInfo), Slack);
}

// TArray<FRegistryObjectInfo>::Empty
template <> __declspec(noinline) void TArray<FRegistryObjectInfo>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FRegistryObjectInfo();
    FArray::Empty(sizeof(FRegistryObjectInfo), Slack);
}

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
}
extern const TCHAR Text_NumberMarker[];

// Cuts the marked "(number)" out of a name and returns the number.
__declspec(noinline) INT ExtractNumberMarker_11960(TCHAR *Text)
{
    TCHAR *Start = appStrstr(Text, Text_NumberMarker);
    if (!Start)
        return 0;
    *Start = 0;
    Start += 2;
    TCHAR *End = wcschr(Start, ')');
    *End = 0;
    INT Number = _wtoi(Start);
    End++;
    memmove(Start - 2, End, appStrlen(End) * sizeof(TCHAR) + sizeof(TCHAR));
    return Number;
}

extern const TCHAR Text_Empty[];        // L"", in writable data

// Parse, for a string
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value)
{
    TCHAR Temp[4096] = { Text_Empty[0] };
    if (Parse(Stream, Match, Temp, ARRAY_COUNT(Temp))) {
        Value = Temp;
        return 1;
    }
    return 0;
}

// Parse, for a name
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Name)
{
    TCHAR Temp[64];
    if (!Parse(Stream, Match, Temp, ARRAY_COUNT(Temp)))
        return 0;
    ExtractNumberMarker_11960(Temp);
    Name = FName(Temp);
    return 1;
}
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value);
