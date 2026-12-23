// core_not_equal_str.cpp -- UObject string != script native (Core)
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *, const TCHAR *);

struct FFrame;
typedef void (UObject::*Native)(FFrame &TheStack, void *Result);
extern Native GNatives[];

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

// UObject::execNotEqual_StrStr
void UObject::execNotEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) != 0;
}
