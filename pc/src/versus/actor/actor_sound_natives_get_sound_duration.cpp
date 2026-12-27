// w4_item_0020.cpp -- Versus AActor::execGetSoundDuration (RVA 0x126440)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../sound/sound.h"
#include "actor.h"
#include "../script/frame.h"

struct FGuid;


#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// AActor::execGetSoundDuration
void AActor::execGetSoundDuration(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_FINISH;
    if (Sound) {
        *(FLOAT *)Result = Sound->GetDuration();
    } else {
        *(FLOAT *)Result = 0.0f;
    }
}
