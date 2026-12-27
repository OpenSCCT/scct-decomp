// w4_item_0016.cpp -- Versus work item 0016 (AActor::execSetAmbientVolume)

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


#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Engine.Engine (Versus): Audio at offset 0x34
class UEngine : public USubsystem {
public:
    virtual ~UEngine();

    BYTE             unk_28[0xc];
    UAudioSubsystem *Audio;
};

// Engine.Level (Versus): Engine at offset 0xf0
class ULevel : public UObject {
public:
    virtual ~ULevel();

    BYTE     unk_28[0xc8];
    UEngine *Engine;
};

// AActor::execSetAmbientVolume
void AActor::execSetAmbientVolume(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Volume);
    P_FINISH;

    if (GetLevel()->Engine->Audio) {
        GetLevel()->Engine->Audio->SetAmbientVolume(Volume);
    }
}
