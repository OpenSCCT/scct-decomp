// actor_noise.cpp -- AActor: noises that guards hear, and sounds
#include "../engine/engine.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../object/object_enums.h"
#include "audio_slots.h"
#include "controllers.h"
#include "controller_hearing.h"
#include "level_infos.h"
#include "pawns.h"

// AActor::StopAllSoundsActor: ends the sounds of the actor. The name comes from the C++ block of the package.
void AActor::StopAllSoundsActor(UBOOL bExceptAmbient, FLOAT Fade, INT FadeType)
{
    UAudioSlots *Audio = (UAudioSlots *)XLevel->Engine->Audio;
    if (Audio)
        Audio->StopAllSoundsActor(this, 0, bExceptAmbient, Fade, FadeType);
}

// AActor::SeePoint: whether nothing stands between the actor and a place, apart from the target and what is fixed on
// it. The name comes from the C++ block of the package.
UBOOL AActor::SeePoint(FVector &Point, AActor *TargetActor)
{
    FCheckResult Hit(1.0f);
    XLevel->SingleLineCheck(Hit, this, Point, Location, 0x80100, GDefaultVector);
    if (Hit.Actor && Hit.Actor != TargetActor) {
        for (AActor *Other = Hit.Actor; Other; Other = Other->Base) {
            if (Other == TargetActor)
                return 1;
        }
        return 0;
    }
    return 1;
}
