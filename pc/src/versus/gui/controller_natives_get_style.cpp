// w4_item_0122.cpp -- Versus UGUIController::execGetStyle (RVA 0x1564a0)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/string_compare.h"
#include "gui_core.h"
#include "../script/frame.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

inline INT appStricmp(const TCHAR *String1, const TCHAR *String2)
{
    return _wcsicmp(String1, String2);
}

struct FGuid;
struct FStateFrame;
class UClass;
class UStruct;


#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// UGUIController::execGetStyle (RVA 0x1564a0)
void UGUIController::execGetStyle(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(StyleName);
    P_FINISH;

    if (StyleStack.Num() == 0)
    {
        *(UGUIStyles **)Result = 0;
        return;
    }

    for (INT i = 0; i < StyleStack.Num(); i++)
    {
        if (StyleName == StyleStack(i)->KeyName)
        {
            *(UGUIStyles **)Result = StyleStack(i);
            return;
        }
    }

    *(UGUIStyles **)Result = 0;
}
