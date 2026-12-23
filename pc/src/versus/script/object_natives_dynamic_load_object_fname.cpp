// Work item 0193 (RVA 0x49cf0-0x49f3a): UObject script natives from UnScript.cpp:
// execSaveConfig, execStaticSaveConfig, execGetEnum, execDynamicLoadObject_Fname
// and execIsInState.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/field.h"


class UClass;
class UState;
class UPackageMap;
struct FFrame;

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

enum { CPF_Config = 0x4000 };
enum { LOAD_NoWarn = 0x2, LOAD_Quiet = 0x2000 };

struct FStateFrame;

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

class UEnum : public UField {
public:
    TArray<FName> Names; // +0x30
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStruct : public UField {
};

class UState : public UStruct {
};

class UClass : public UState {
public:
    BYTE unk_30[0xac - 0x30];
    TArray<BYTE> Defaults;
    UObject *GetDefaultObject() { return (UObject *)Defaults.Data; }
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

struct FFrame {
    void *VTable;
    void *Node;
    UObject *Object;
    BYTE *Code;
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

struct FStateFrame {
    BYTE unk_0[0x18];
    UState *StateNode;
};

#define RESULT_DECL void *const Result
#define P_GET_NAME(var) FName var = NAME_None; Stack.Step(Stack.Object, &var);
#define P_GET_INT(var) INT var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL(var) DWORD var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_OBJECT(cls, var) cls *var = 0; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;

void UObject::execSaveConfig(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    SaveConfig(CPF_Config, 0, 1);
}

void UObject::execStaticSaveConfig(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    GetClass()->GetDefaultObject()->SaveConfig(CPF_Config, 0, 1);
}

void UObject::execGetEnum(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UObject, E);
    P_GET_INT(i);
    P_FINISH;

    *(FName *)Result = NAME_None;
    if (E && E->IsA(UEnum::StaticClass()) && i >= 0 && i < ((UEnum *)E)->Names.Num())
        *(FName *)Result = ((UEnum *)E)->Names(i);
}

void UObject::execDynamicLoadObject_Fname(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(ObjectName);
    P_GET_NAME(PackageName);
    P_GET_NAME(GroupName);
    P_GET_OBJECT(UClass, ObjectClass);
    P_GET_UBOOL(bMayFail);
    P_FINISH;

    *(UObject **)Result = StaticLoadObject(ObjectClass, 0, ObjectName, PackageName, GroupName, 0,
                                           LOAD_NoWarn | (bMayFail ? LOAD_Quiet : 0), 0);
}

void UObject::execIsInState(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(StateName);
    P_FINISH;

    if (StateFrame)
        for (UState *Test = StateFrame->StateNode; Test; Test = (UState *)Test->SuperField)
            if (Test->GetFName() == StateName) {
                *(DWORD *)Result = 1;
                return;
            }
    *(DWORD *)Result = 0;
}
