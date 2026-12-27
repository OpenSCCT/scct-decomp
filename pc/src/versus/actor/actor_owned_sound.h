// actor_owned_sound.h -- what AActor::execPlayOwnedSound reads (Versus)
//
// Member names and offsets come from the script class index and the recorded execPlaySound.
#ifndef VERSUS_ACTOR_ACTOR_OWNED_SOUND_H
#define VERSUS_ACTOR_ACTOR_OWNED_SOUND_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../sound/sound_radius.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "pawn.h"
#include "info.h"
#include "controller.h"
#include "../script/frame.h"
#include "../object/uclass.h"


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

struct FGuid;
class UFunction;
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

// Object, if it is of class T or of a class made from it.
template<class T> T *Cast(UObject *Object);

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

#endif
