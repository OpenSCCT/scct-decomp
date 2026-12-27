// w4_item_0018.cpp -- AActor::execStopAllMusic (Versus RVA 0x125dc0)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"
#include "actor.h"
#include "../script/frame.h"

struct FGuid;
class UStruct;
class UClass;
class USound;
class ULevel;
class UEngine;


#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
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

// AActor::execStopAllMusic
void AActor::execStopAllMusic(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_OPTX(FadeOutTime, 0.0f);
    P_FINISH;

    UAudioSubsystem *Audio = GetLevel()->Engine->Audio;
    if (Audio)
        Audio->StopAllMusic(FadeOutTime);
}
