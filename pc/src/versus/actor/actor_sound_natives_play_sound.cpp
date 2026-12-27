// Work item 0019: AActor::execPlaySound (Versus RVA 0x125e50)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../sound/sound_radius.h"
#include "../core/name.h"
#include "../object/class_flags.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "pawn.h"
#include "info.h"
#include "controller.h"
#include "../object/uclass.h"
#include "../object/ufunction.h"


enum ENetMode {
    NM_Standalone = 0,
    NM_DedicatedServer = 1,
    NM_ListenServer = 2,
    NM_Client = 3
};

enum ESoundSlot {
    SLOT_None = 0,
    SLOT_Misc = 1
};

enum EFunctionFlags {
    FUNC_Simulated = 0x00000100
};

struct FGuid;
class USound;
class USkeletalMeshInstance;
class ULevel;
class UEngine;
class UClient;
class UViewport;

#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_UBOOL_OPTX(Var, Def) DWORD Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME_OPTX(Var, Def) FName Var = Def; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

template<class T> inline T *Cast(UObject *Src)
{
    return (Src && (Src->GetClass()->ClassFlags & CLASS_IsAUFunction)) ? (T *)Src : 0;
}

class USkeletalMeshInstance : public UObject {
public:
    INT FindAnimIndex(FName SeqName);
};

class UViewport : public UObject {
public:
    BYTE               unk_28[0x8];
    APlayerController *Actor; // 0x30
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports; // 0x2c
};

class UEngine : public UObject {
public:
    BYTE     unk_28[0x8];
    UClient *Client; // 0x30
};

class ULevel : public UObject {
public:
    BYTE     unk_28[0xc8];
    UEngine *Engine; // 0xf0
};

// AActor::execPlaySound
void AActor::execPlaySound(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_GET_BYTE_OPTX(Slot, SLOT_Misc);
    P_GET_FLOAT_OPTX(Volume, TransientSoundVolume);
    P_GET_UBOOL(bNoOverride);
    P_GET_FLOAT_OPTX(Radius, TransientSoundRadius);
    P_GET_FLOAT_OPTX(Pitch, 1.0f);
    P_GET_UBOOL_OPTX(Attenuate, 1);
    P_GET_NAME_OPTX(AnimName, NAME_None);
    P_FINISH;

    if (!Sound)
        return;

    if (Instigator && (Instigator == this || Instigator == Owner))
        Volume *= Instigator->SoundDampening;

    INT AnimIndex = (AnimName != NAME_None) ? ((USkeletalMeshInstance *)MeshInstance)->FindAnimIndex(AnimName) : -1;

    INT Id = GetIndex() * 16 + Slot * 2 + bNoOverride;
    FVector Parameters(Volume, Radius, Pitch);

    UFunction *Func = Cast<UFunction>(Stack.Node);
    if (Level->NetMode != NM_Client && !(Func && (Func->FunctionFlags & FUNC_Simulated))) {
        for (AController *C = Level->ControllerList; C; C = C->nextController) {
            if (C->bIsPlayer)
                C->CheckHearSound(this, Id, Sound, Parameters,
                                  Radius ? Radius : GAudioDefaultRadius, Attenuate, AnimIndex);
        }
    } else {
        UClient *Client = XLevel->Engine->Client;
        if (Client) {
            for (INT i = 0; i < Client->Viewports.Num(); i++) {
                APlayerController *Actor = Client->Viewports(i)->Actor;
                if (Actor && Actor->XLevel == XLevel)
                    Actor->CheckHearSound(this, Id, Sound, Parameters, Radius, Attenuate,
                                          AnimIndex);
            }
        }
    }
}
