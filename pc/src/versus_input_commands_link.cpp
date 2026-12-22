// versus_input_commands_link.cpp -- what UInput's binding parser calls, linked in as context
//
// Its callers pass arguments in the registers that link-time code generation chose. Each function
// is a unit of a versus_vd5_item_02xx.cpp file; noinline stands for the callers this link does not
// have.
#include "versus_input_commands.h"

// FAxisCommand's constructor (0xfc090)
__declspec(noinline) FAxisCommand::FAxisCommand(INT InOffset, FLOAT InSpeed, FLOAT InSpeedBase,
    FLOAT InDeadZone, INT InInvert)
    : Offset(InOffset), Speed(InSpeed), SpeedBase(InSpeedBase), DeadZone(InDeadZone),
      Invert(InInvert)
{
}

// FReleaseCommand's constructor (0xfc430)
__declspec(noinline) FReleaseCommand::FReleaseCommand(const TCHAR *InText)
{
    Text = InText;
}

// FFunctionCommand's constructor (0xfc5d0)
__declspec(noinline) FFunctionCommand::FFunctionCommand(const FName &InFunctionName,
    const TCHAR *InArguments)
    : FunctionName(InFunctionName), Arguments(InArguments)
{
}

// FConsoleCommand's constructor (0xfc8e0)
__declspec(noinline) FConsoleCommand::FConsoleCommand(const TCHAR *InText)
{
    Text = InText;
}

// FKeyMapBase::FindRef (0xfef20)
__declspec(noinline) INT FKeyMapBase::FindRef(const FName &Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
        TPair &Pair = Pairs(i);
        if (Pair.Key == Key)
            return Pair.Value;
    }
    return 0;
}

// FindButtonOffset (0xfe120)
INT FindButtonOffset(FName Name)
{
    if (Name != NAME_None)
        return GButtonOffsets->FindRef(Name);
    return 0;
}

// FindAxisOffset (0xfe140)
INT FindAxisOffset(FName Name)
{
    if (Name != NAME_None)
        return GAxisOffsets->FindRef(Name);
    return 0;
}

// UInput::FindAliasIndex (0xfe0c0)
__declspec(noinline) UBOOL UInput::FindAliasIndex(FName Name, INT *Index)
{
    if (Name != NAME_None) {
        for (DWORD i = 0; i < 20; i++) {
            if (Aliases[i].Alias == Name) {
                *Index = i;
                return 1;
            }
        }
    }
    return 0;
}

// UInput::FindAlias (0xfe020)
__declspec(noinline) UBOOL UInput::FindAlias(const TCHAR *Text, INT *Index)
{
    TCHAR Copy[128];
    TCHAR Token[64];
    appStrcpy(Copy, Text);
    if (ParseToken(Text, Token, 64, 0)) {
        ExtractNumberMarker_11960(Token);
        FName Name(Token, FNAME_Add);
        return FindAliasIndex(Name, Index);
    }
    return 0;
}

extern const TCHAR NumberMarkerText[];

// ExtractNumberMarker_11960 (0x11960)
__declspec(noinline) INT ExtractNumberMarker_11960(TCHAR *Text)
{
    TCHAR *Marker = wcsstr(Text, NumberMarkerText);
    INT Result = 0;
    if (Marker) {
        *Marker = 0;
        Marker += 2;
        TCHAR *Close = wcschr(Marker, ')');
        *Close = 0;
        Result = _wtoi(Marker);
        Close++;
        memmove(Marker - 2, Close, (appStrlen(Close) + 1) * sizeof(TCHAR));
    }
    return Result;
}
