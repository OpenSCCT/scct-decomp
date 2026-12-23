// w4_item_0014.cpp -- AActor::execSetSwitch and AActor::execSetSoundVolume (Versus)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"

struct FGuid;
struct FFrame;
struct FStateFrame;
class UClass;
class UStruct;
class ULevel;
class UEngine;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    UStruct *Node;
    UObject *Object;
    BYTE    *Code;
    BYTE    *Locals;

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UEngine : public USubsystem {
public:
    BYTE             unk_28[0xc];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE     unk_28[0xc8];
    UEngine *Engine;
};

class AActor : public UObject {
public:
    BYTE    unk_28[0x17c];
    ULevel *XLevel;

    ULevel *GetLevel() const { return XLevel; }

    DECLARE_NATIVE(execSetSwitch)
    DECLARE_NATIVE(execSetSoundVolume)
};

// AActor::execSetSwitch
void AActor::execSetSwitch(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Switch);
    P_FINISH;

    UAudioSubsystem *Audio = GetLevel()->Engine->Audio;
    if (Audio) {
        Audio->SetSwitch(Switch);
    }
}

// AActor::execSetSoundVolume
void AActor::execSetSoundVolume(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Volume);
    P_FINISH;

    UAudioSubsystem *Audio = GetLevel()->Engine->Audio;
    if (Audio) {
        Audio->SetSoundVolume(Volume);
    }
}
