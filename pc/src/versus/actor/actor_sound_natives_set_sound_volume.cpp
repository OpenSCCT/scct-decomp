// w4_item_0014.cpp -- AActor::execSetSwitch and AActor::execSetSoundVolume (Versus)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"
#include "actor.h"
#include "../script/frame.h"

struct FGuid;
struct FStateFrame;
class UClass;
class UStruct;
class ULevel;
class UEngine;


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
