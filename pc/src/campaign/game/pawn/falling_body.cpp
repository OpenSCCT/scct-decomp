// falling_body.cpp -- the sounds of a falling AEPawn and what a hard fall does

#include <math.h>
#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "../mission/inventory.h"
#include "../objects/weapon.h"
#include "mesh_step_views.h"
#include "out_of_line_views.h"
#include "pawn_helper_views.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../objects/contact_event.h"
#include "../objects/flash_light.h"
#include "../../level/level.h"
#include "../../level/model.h"

// IsMoving -- whether an actor is a mover or stands on one.
static inline UBOOL IsOnMover(AActor *Other)
{
    return Other && (Other->bIsMover || (Other->Base && Other->Base->bIsMover));
}

// AEPawn::StartOwnedSound (0x284f50) -- virtual function 30: moves the mouth to a sound of the actor. Invented name.
void AEPawn::StartOwnedSound(USound *Sound, INT Channel)
{
    if (Sound && *(INT *)((BYTE *)Sound + 0x3c)) {
        StartLipSynch(Sound, Channel);
    }
}

// AEPawn::HavokListenerContactAdded (0x287110) -- virtual function 39: the sound of a falling body, and what a hard
// fall does.
void AEPawn::HavokListenerContactAdded(hkContactPointAddedEvent &event)
{
    AActor::HavokListenerContactAdded(event);
    if (XLevel->Engine->Audio && event.Speed > 1.75f && fabs(event.Point[6]) > 0.9f) {
        if (!BodyFallType && event.Speed > 5.0f) {
            BodyFallType = 4;
        }
        if (BodyFallType && BodyFallType != 1 && !XLevel->Engine->Audio->IsPlaying(this, GearSoundFall)) {
            XLevel->Engine->Audio->PlaySound(this, GearSoundFall, 0, 0, 0, 0, 0);
        }
        if (BodyFallType && !XLevel->Engine->Audio->IsPlaying(this, GearBodyFall)) {
            XLevel->Engine->Audio->PlaySound(this, GearBodyFall, 0, 0, 0, 0, 0);
        }
        ((AEPawnEvents *)this)->eventGenerateAINoise(GearSoundFall, 9, LastMaterial, event.Speed);
        XLevel->Engine->Audio->StopAllVoicesActor(this, 1);
    }
    AActor *First = event.First->Owner->Actor;
    AActor *Second = event.Second->Owner->Actor;
    if (!(IsOnMover(First) | IsOnMover(Second)) && !bIsPlayerPawn && Velocity.Z < -200.0f && Health > 0 &&
        fabs(event.Speed) > 10.0f) {
        ((AEPawnEvents *)this)->eventTakeDamage(1000, this, Location, FVector(0, 0, 1), GDefaultVector, 8, 0);
    }
}
