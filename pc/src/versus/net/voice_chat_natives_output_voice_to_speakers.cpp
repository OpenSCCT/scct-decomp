// w4_item_0025.cpp -- APlayerController::execOutputVoiceToSpeakers (Versus 0x126b40)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"
#include "../actor/controller.h"
#include "../script/frame.h"

struct FGuid;
class UStruct;
class UEngine;
class ULevel;


#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UEngine : public USubsystem {
public:
    virtual ~UEngine();

    BYTE             unk_28[0xc];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    virtual ~ULevel();

    BYTE     unk_28[0xc8];
    UEngine *Engine;
};

// APlayerController::execOutputVoiceToSpeakers
void APlayerController::execOutputVoiceToSpeakers(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bOutput);
    P_FINISH;

    if (GetLevel()->Engine->Audio) {
        *(UBOOL *)Result = GetLevel()->Engine->Audio->OutputVoiceToSpeakers(bOutput);
    } else {
        *(UBOOL *)Result = 0;
    }
}
