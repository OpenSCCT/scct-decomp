// w4_item_0013.cpp -- AActor::execSetVoiceChatVolume (Versus RVA 0x125680)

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
class UStruct;
class UEngine;
class ULevel;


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

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// AActor::execSetVoiceChatVolume
void AActor::execSetVoiceChatVolume(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Volume);
    P_FINISH;
    if (XLevel->Engine->Audio) {
        XLevel->Engine->Audio->SetVoiceChatVolume(Volume);
    }
}
