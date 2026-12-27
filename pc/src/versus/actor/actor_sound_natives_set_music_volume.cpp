// w4_item_0015.cpp -- Versus AActor::execSetMusicVolume (RVA 0x125870)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"
#include "actor.h"
#include "../script/frame.h"

struct FGuid;
struct FStateFrame;
class UClass;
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

// AActor::execSetMusicVolume
void AActor::execSetMusicVolume(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Volume);
    P_FINISH;

    if (GetLevel()->Engine->Audio) {
        GetLevel()->Engine->Audio->SetMusicVolume(Volume);
    }
}
