// actor_play_owned_sound.cpp -- AActor::execPlayOwnedSound (Versus)
//
// The name comes from the Engine native registration table, parameter names from the script
// function. Built with /GL and linked with /LTCG.
#include "actor_owned_sound.h"

// AActor::execPlayOwnedSound: plays a sound to every player but the one who owns it. That player's
// own machine has played it already.
void AActor::execPlayOwnedSound(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_GET_BYTE_OPTX(Slot, SLOT_Misc);
    P_GET_FLOAT_OPTX(Volume, TransientSoundVolume);
    P_GET_UBOOL(bNoOverride);
    P_GET_FLOAT_OPTX(Radius, TransientSoundRadius);
    P_GET_FLOAT_OPTX(Pitch, 1.f);
    P_GET_UBOOL(Attenuate);
    P_GET_NAME_OPTX(BoneName, NAME_None);
    P_FINISH;

    if (!Sound)
        return;

    if (Instigator && (Instigator == this || Instigator == Owner))
        Volume *= Instigator->SoundDampening;

    INT AnimIndex = (BoneName != NAME_None) ? ((USkeletalMeshInstance *)MeshInstance)->FindAnimIndex(BoneName) : -1;
    INT Id = GetIndex() * 16 + Slot * 2 + bNoOverride;
    FVector Parameters(Volume, Radius, Pitch);

    if (Level->NetMode == NM_Client) {
        UClient *Client = XLevel->Engine->Client;
        if (Client) {
            for (INT i = 0; i < Client->Viewports.Num(); i++) {
                APlayerController *Hearer = Client->Viewports(i)->Actor;
                if (Hearer && Hearer->XLevel == XLevel)
                    Hearer->CheckHearSound(this, Id, Sound, Parameters,
                                           Radius ? Radius : GAudioDefaultRadius, Attenuate,
                                           AnimIndex);
            }
        }
    } else {
        APawn *RemoteOwner = 0;
        if (Level->NetMode != NM_Standalone) {
            APawn *P = 0;
            if (bIsAPawn)
                P = Cast<APawn>(this);
            else if (Owner && Owner->bIsAPawn)
                P = Cast<APawn>(Owner);
            if (P && !P->IsLocallyControlled())
                RemoteOwner = P;
        }
        for (AController *C = Level->ControllerList; C; C = C->nextController) {
            if (C->bIsPlayer && C->Pawn != RemoteOwner)
                C->CheckHearSound(this, Id, Sound, Parameters,
                                  Radius ? Radius : GAudioDefaultRadius, Attenuate, AnimIndex);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_PlayOwnedSound(void (AActor::**Out)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape(&GAudioDefaultRadius);
    *Out = &AActor::execPlayOwnedSound;
}
