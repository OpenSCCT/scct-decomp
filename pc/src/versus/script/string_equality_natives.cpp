// string_equality_natives.cpp -- UObject string equality natives
// execEqualEqual_StrStr and execComplementEqual_StrStr. The declarations repeat those of the
// sibling unit script/string_natives_less_str_str.cpp, which holds the other string comparison
// natives.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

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

// UObject::execEqualEqual_StrStr: case-sensitive string equality
void UObject::execEqualEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) == 0;
}

// UObject::execComplementEqual_StrStr: string equality that ignores case
void UObject::execComplementEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = _wcsicmp(*A, *B) == 0;
}
