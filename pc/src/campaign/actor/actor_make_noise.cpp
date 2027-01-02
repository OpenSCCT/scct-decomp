// actor_make_noise.cpp -- AActor: a noise that guards hear
#include "../engine/engine.h"
#include "../level/level.h"
#include "../object/object_enums.h"
#include "audio_slots.h"
#include "controllers.h"
#include "controller_hearing.h"
#include "level_infos.h"
#include "pawns.h"

// AActor::MakeNoise: tells every guard that is near enough of a noise. The name is that of the native.
void AActor::MakeNoise(FLOAT Radius, INT nType, const FVector &NoiseLoc, AActor *NoiseMaker, const FVector &Direction,
    AActor *NoiseSource, UBOOL Option)
{
    UAudioSlots *Sender;
    if (Option && XLevel->Engine->IsOnlineGame() && (Sender = (UAudioSlots *)XLevel->Engine->Audio) != 0 && bIsPawn) {
        Sender->SendNoise(this, Radius, nType, NoiseLoc, NoiseMaker, Direction,
            NoiseSource);
        return;
    }

    FLOAT Distance = 0.0f;
    if (Radius == 0.0f)
        return;
    if (!NoiseMaker)
        NoiseMaker = this;
    if (nType == AI_HEAR_LITTLE_VOICE || nType == AI_HEAR_VOICE || nType == AI_HEAR_SHOUT
        || nType == AI_HEAR_WHISTLE) {
        switch (Level->m_eMissionDifficulty) {
        case 1:
            Radius += 200.0f;
            break;
        case 3:
            Radius -= 200.0f;
            break;
        }
    }
    if (NoiseMaker->bIsPlayerPawn || nType == AI_HEAR_WHISPER) {
        APawn *Player = (APawn *)(nType == AI_HEAR_WHISPER ? this : NoiseMaker);
        if (!Player->Controller || ((APlayerController *)Player->Controller)->MaskingLevel
            > ((APlayerController *)Player->Controller)->NonMaskingLevel)
            return;
    }

    for (AController *Listener = Level->ControllerList; Listener; Listener = Listener->nextController) {
        if (!Listener->Pawn->bIsNPCPawn)
            continue;
        UBOOL bDisabled = Listener->Pawn->bDisableAI && Listener->Pawn->IsReallyDisable();
        if (!Listener->Pawn || NoiseMaker == Listener->Pawn || bDisabled)
            continue;
        if (NoiseMaker->bIsPlayerPawn || nType == AI_HEAR_WHISPER) {
            APawn *Player = (APawn *)(nType == AI_HEAR_WHISPER ? this : NoiseMaker);
            UAudioSlots *Audio = (UAudioSlots *)XLevel->Engine->Audio;
            if (Audio && Audio->GetMaskingLevel(Listener->Pawn) > ((APlayerController *)Player->Controller)->NonMaskingLevel
                && !XLevel->Engine->IsOnlineGame())
                continue;
        }
        FLOAT Threshold = ((AControllerHearing *)Listener)->GetHearingThreshold();
        Distance = (Listener->Pawn->Location - NoiseLoc).Size();
        if (Radius + Threshold > Distance) {
            FLOAT Factor;
            UAudioSlots *Audio = (UAudioSlots *)XLevel->Engine->Audio;
            if (Audio && nType != AI_HEAR_DOOR)
                Factor = Audio->GetNoiseFactor(NoiseLoc, Listener->Pawn, Distance);
            else
                Factor = 1.0f;
            if (Factor * Radius + Threshold > Distance)
                ((AControllerHearing *)Listener)->HearNoise(NoiseMaker, nType, NoiseLoc, Direction, NoiseSource, Factor);
        }
    }
}
