// game_info_events.cpp -- calls of script events and FString's constructor from ANSI text

#include "../core/ansi_fstring.h"
#include "../core/name.h"
#include "../object/object.h"

void *appMemcpy(void *Dest, const void *Src, INT Count);

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned int CodePage, DWORD dwFlags, const ANSICHAR *lpMultiByteStr,
    int cbMultiByte, TCHAR *lpWideCharStr, int cchWideChar);
extern "C" void *_alloca(unsigned int);
#pragma intrinsic(_alloca)
extern "C" unsigned int strlen(const char *);
#pragma intrinsic(strlen)

inline INT winGetSizeUNICODE(const ANSICHAR *InA)
{
    return MultiByteToWideChar(0, 0, InA, -1, 0, 0);
}
inline TCHAR *winToUNICODE(TCHAR *Dest, const ANSICHAR *Src, INT Len)
{
    MultiByteToWideChar(0, 0, Src, -1, Dest, Len);
    return Dest;
}
#define appAlloca(size) ((size) == 0 ? 0 : _alloca(((size) + 7) & ~7))
#define ANSI_TO_TCHAR(str) winToUNICODE((TCHAR *)appAlloca(winGetSizeUNICODE(str) * sizeof(TCHAR)), str, winGetSizeUNICODE(str))

FString::FString(const ANSICHAR *In)
    : TArray<TCHAR>(*In ? (INT)strlen(In) + 1 : 0)
{
    if (ArrayNum)
        appMemcpy(&(*this)(0), ANSI_TO_TCHAR(In), ArrayNum * sizeof(TCHAR));
}

class UClass;
class UFunction;

// The class that sends the event is not identified.
class UnnamedClass_edef0 : public UObject {
public:
    __declspec(noinline) void eventUnnamed_edef0(INT A, const FString &S, INT B);
    __declspec(noinline) void eventUnnamed_edf80(const FString &S, INT B);
    __declspec(noinline) void eventUnnamed_ee010(INT A, const FString &S, INT B);
    __declspec(noinline) void eventUnnamed_ee0a0();
};

void UnnamedClass_edef0::eventUnnamed_edef0(INT A, const FString &S, INT B)
{
    struct UnnamedClass_edef0_eventUnnamed_edef0_Parms {
        INT A;
        FString S;
        INT B;
    } Parms;
    Parms.A = A;
    Parms.S = S;
    Parms.B = B;
    ProcessEvent(FindFunctionChecked(NAME_Broadcast), &Parms);
}

void UnnamedClass_edef0::eventUnnamed_edf80(const FString &S, INT B)
{
    struct UnnamedClass_edef0_eventUnnamed_edf80_Parms {
        FString S;
        INT B;
    } Parms;
    Parms.S = S;
    Parms.B = B;
    ProcessEvent(FindFunctionChecked(NAME_ServerTravel), &Parms);
}

void UnnamedClass_edef0::eventUnnamed_ee010(INT A, const FString &S, INT B)
{
    struct UnnamedClass_edef0_eventUnnamed_ee010_Parms {
        INT A;
        FString S;
        INT B;
    } Parms;
    Parms.A = A;
    Parms.S = S;
    Parms.B = B;
    ProcessEvent(FindFunctionChecked(NAME_SetProgressMessage), &Parms);
}

void UnnamedClass_edef0::eventUnnamed_ee0a0()
{
    ProcessEvent(FindFunctionChecked(NAME_ShowUpgradeMenu), 0);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_edef0(UnnamedClass_edef0 *X, INT A, const FString &S, INT B) { X->eventUnnamed_edef0(A, S, B); }
void Driver_edf80(UnnamedClass_edef0 *X, const FString &S, INT B) { X->eventUnnamed_edf80(S, B); }
void Driver_ee010(UnnamedClass_edef0 *X, INT A, const FString &S, INT B) { X->eventUnnamed_ee010(A, S, B); }
void Driver_ee0a0(UnnamedClass_edef0 *X) { X->eventUnnamed_ee0a0(); }
