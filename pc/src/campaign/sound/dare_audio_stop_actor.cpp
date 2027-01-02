// dare_audio_stop_actor.cpp -- UDareAudioSubsystem: ends the sounds of an actor
#include "forget_sound.h"

extern UBOOL GIsEditor;

// UDareAudioSubsystem::StopActor: ends the sounds of an actor. One that is destroyed may go on sounding, and then what
// the library asks about it is kept here. The name is invented.
void UDareAudioSubsystem::StopActor(AActor *Actor, UBOOL bDestroyed, UBOOL bKeepAmbient, FLOAT FadeTime, INT FadeType)
{
    UBOOL bKept = 0;
    if (GIsEditor)
        return;
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Actor == Actor) {
            if (bDestroyed && !Actor->StopSoundsWhenKilled) {
                Info->bActorDestroyed = 1;
                if (!IsDestroyed(Actor, 0)) {
                    bKept = 1;
                    FDareDeletedActor *Kept = new (L"DareAudioInternalDataDeletedActor") FDareDeletedActor;
                    Kept->Actor = Actor;
                    Kept->SoundRadiusBackground = Actor->SoundRadiusBackground;
                    Kept->SoundRadiusSaturation = Actor->SoundRadiusSaturation;
                    Kept->SoundRadiusInaudible = Actor->SoundRadiusInaudible;
                    Kept->SoundRadiusTransitLinear = Actor->SoundRadiusTransitLinear;
                    Kept->Location = Actor->Location;
                    Kept->Velocity = Actor->Velocity;
                    Kept->Zone = (AZoneInfo *)Actor->GetZone();
                    DestroyedActors.AddItem(Kept);
                }
            } else if (!bKeepAmbient
                       || (Info->Sound != Info->Actor->AmbientPlaySound
                           && Info->Sound != Info->Actor->AmbientStopSound)) {
                if (Info->Slot != SLOT_SFX && Info->Slot != SLOT_Voice && Info->Slot != SLOT_Barks
                    && Info->Slot != SLOT_BarksSync)
                    StopEventWithFade(Info->Id, FadeTime, (SND_tdeFadeType)FadeType);
                else
                    DPSP_StopEvent(Info->Id, FadeTime, (SND_tdeFadeType)FadeType);
                ForgetSound(Info);
                i--;
            }
        }
    }
    if (bDestroyed) {
        for (INT i = 0; i < Requests.Num(); i++) {
            FDareDelayedRequest *Request = Requests(i);
            if (Request->Actor == Actor) {
                Requests.RemoveItem(Request);
                delete Request;
                i--;
            }
        }
    }
    if (!bKept)
        DPSP_StopObject(Actor, EffectType, 0.0f, (SND_tdeFadeType)0);
    if (bDestroyed) {
        for (INT i = 0; i < Occluders.Num(); i++) {
            if (Occluders(i)->Actor == Actor) {
                Occluders(i)->bDestroyed = 1;
                break;
            }
        }
        for (INT j = 0; j < AmbientActors.Num(); j++) {
            if (AmbientActors(j) == Actor) {
                AmbientActors.RemoveItem(Actor);
                j--;
            }
        }
    }
}
