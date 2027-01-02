// ring_airfoil_round_methods.cpp -- AERingAirfoilRound: a round that knocks down without killing
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../sound/audio_subsystem.h"
#include "../../softbody/soft_body.h"
#include "../../softbody/soft_body_actor.h"
#include "../../sound/noise.h"
#include "../../actor/controllers.h"
#include "../pawn/echelon_pawn.h"
#include "ring_airfoil_round.h"

// AERingAirfoilRound::NotifyBump: overrides the virtual function in slot 64. A fast round knocks
// somebody down. Things break or make a noise.
void AERingAirfoilRound::NotifyBump(AActor *Other, INT Pill)
{
    if (Physics != PHYS_Falling) {
        AEGameplayObject::NotifyBump(Other, Pill);
        return;
    }
    if (Controller && Other == Controller->Pawn)
        return;
    if (Other->bIsPawn && Velocity.Size() > 1000.0f) {
        INT PillTag;
        INT DamageType;
        if (Pill == 1 || Pill == 2 || Pill == 9 || Pill == 16 || Pill == 17) {
            PillTag = 1;
            DamageType = DM_Knock;
        } else {
            PillTag = Pill;
            DamageType = DM_None;
        }
        if (!ImpactPlayed) {
            PlayActorSound(ImpactSound, 0, 0, 0, 0, 0);
            ImpactPlayed = 1;
        }
        Other->eventTakeDamage(0, Controller->Pawn, Location, Velocity, Velocity, DamageType,
            PillTag);
        Other->ApplyDamageImpulse(DamageType, PillTag, Velocity, Location, 0, 1);
    } else if (Other->bIsGamePlayObject) {
        AEGameplayObject *Object = (AEGameplayObject *)Other;
        FVector Direction(0, 0, 0);
        if (Object->bShatterable)
            Object->ProcessDamage(Object->HitPoints, DM_None, Object->Location, Velocity);
        if (Object->MalfunctionMaskingIntensity) {
            UAudioSubsystem *Audio = XLevel->Engine->Audio;
            if (Audio)
                Object->MakeNoise(GetNoiseRadius(
                    Audio->GetdBValueFromIntensity(Object->MalfunctionMaskingIntensity)),
                    61, Location, this, Direction, 0, 1);
        }
    } else if (Other->bIsSoftBody && ((AESoftBodyActor *)Other)->SoftBody)
        ((AESoftBodyActor *)Other)->SoftBody->BulletHit(Velocity);
    static FName s_Dying(L"s_Dying", FNAME_Intrinsic);
    eventGotoStateSafe(s_Dying, NAME_None);
}
