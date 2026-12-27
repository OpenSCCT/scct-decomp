// w4_item_0022.cpp -- Versus AActor network/platform script natives (RVA 0x126630-0x12675e)
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/property_globals.h"
#include "../ubi/ubi_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "actor.h"
#include "../script/frame.h"


struct FGuid;
class UProperty;

class UGameEngine {
public:
    BYTE unk_0[0x184];
    UObject *PersistentData;
};

extern UGameEngine *GEngine;

#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_STR_REF(Var) \
    FString Var##T; Stack.StepRef(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FString *Var = GPropAddr ? (FString *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// AActor::execConvertToGamertag (RVA 0x126630)
void AActor::execConvertToGamertag(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR_REF(Str);
    P_FINISH;
}

// AActor::execConnectionAsServerOnly (RVA 0x1266c0)
void AActor::execConnectionAsServerOnly(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bServerOnly);
    P_FINISH;
    GConnectionAsServerOnly = bServerOnly;
}

// AActor::execGetPersistentData (RVA 0x126700)
void AActor::execGetPersistentData(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UObject **)Result = GEngine->PersistentData;
}

// AActor::execEnablePB (RVA 0x126720)
// Also COMDAT-folded with UObject::execPSX2NetCnfSelectCombination and
// USXBoxLiveRef::execIsVoiceBanned.
void AActor::execEnablePB(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bEnable);
    P_FINISH;
    *(UBOOL *)Result = 0;
}
