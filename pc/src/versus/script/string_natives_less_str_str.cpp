// Work item 0188 (RVA 0x483d0-0x48975): UObject string operator natives
// execConcat_StrStr, execAt_StrStr, execLess/Greater/LessEqual/GreaterEqual_StrStr.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *, const TCHAR *);

struct FFrame;
typedef void (UObject::*Native)(FFrame &TheStack, void *Result);
extern Native GNatives[];                           // 0x10c819d8

struct FFrame : public FOutputDevice
{
    void *Node;
    UObject *Object;
    BYTE *Code;
    inline void Step(UObject *Context, void *const Result);
};

inline void FFrame::Step(UObject *Context, void *const Result)
{
    INT B = *Code++;
    (Context->*GNatives[B])(*this, Result);
}

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;

void UObject::execConcat_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(FString *)Result = (A + B);
}

void UObject::execAt_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(FString *)Result = (A + L" " + B);
}

void UObject::execLess_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) < 0;
}

void UObject::execGreater_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) > 0;
}

void UObject::execLessEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) <= 0;
}

void UObject::execGreaterEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) >= 0;
}
