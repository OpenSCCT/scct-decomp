// speaker_methods.cpp -- AESpeaker: one of the four speakers that play the ambience around the player
//
// The names of the methods are those of the header. They are invented after what the methods do.
#include "speaker_audio.h"
#include "../../core/app_strings.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../mission/echelon_level_info.h"
#include "speaker.h"
#include "surround_ambience.h"

// AESpeaker::SetOcclusionValue (0x336500): how much of the sound the next passage lets through. The name is invented.
void AESpeaker::SetOcclusionValue(FLOAT Value)
{
    if (UseOcclusion)
        OcclusionRatio = Value;
    else
        OcclusionRatio = 0.0f;
}

// AESpeaker::SetOcclusion (0x336530): switches the occlusion on or off. Without bForce it goes off only when nothing is
// occluded any more. The name is invented.
void AESpeaker::SetOcclusion(bool bOn, bool bForce)
{
    if (UseOcclusion && !bOn && !bForce) {
        if (OcclusionRatio == 0.0f)
            UseOcclusion = 0;
    } else
        UseOcclusion = bOn;
}

// AESpeaker::Stop (0x336590): fades out the sound that the speaker plays. The name is invented.
void AESpeaker::Stop()
{
    if (CurrentSound && GetLevel()->Engine->Audio) {
        GetLevel()->Engine->Audio->StopSound(this, CurrentSound, Owner->CurrFadeOut, Owner->CurveFadeOut);
        CurrentSound = 0;
    }
    IsPlaying = 0;
}

// AESpeaker::Init (0x3365e0): gives the speaker its first sound. Two players share their ambience and hear it quieter.
// The name is invented.
void AESpeaker::Init(USound *snd, INT _Id)
{
    UseOcclusion = 0;
    ID = _Id;
    CurrentSound = snd;
    if (GetLevel()->Engine->bMultiplayer && !GetLevel()->Engine->bOnline
        && !appStrcmp(Owner->GetName(), L"ESurroundAmbience0"))
        SplitPad = -6.0f;
    else if (GetLevel()->Engine->bMultiplayer && !GetLevel()->Engine->bOnline
        && !appStrcmp(Owner->GetName(), L"ESurroundAmbience1"))
        SplitPad = -8.0f;
    else
        SplitPad = 0.0f;
    if (CurrentSound)
        PlayActorSound(CurrentSound, 7, 0.0f, 0, 0.0f, 0);
}

// AESpeaker::PlayAndSetVolume (0x3366c0): changes to another sound and to another volume. During a fight the ambience
// is 10 dB quieter. The name is invented.
void AESpeaker::PlayAndSetVolume(USound *snd, FLOAT NewVol, UBOOL SlowTrans)
{
    if (!snd)
        return;
    if (CurrentSound != snd && GetLevel()->Engine->Audio) {
        GetLevel()->Engine->Audio->StopSound(this, CurrentSound, Owner->CurrFadeOut, Owner->CurveFadeOut);
        PlayActorSound(snd, 7, Owner->CurrFadeIn, Owner->CurveFadeIn, 0.0f, 0);
        CurrentSound = snd;
    }
    NewVol += SplitPad;
    IsPlaying = 1;
    static FName s_FightA(L"s_FightA", FNAME_Add);
    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)GetLevel()->GetLevelInfo();
    if (Info->MusicObj && ((UObject *)Info->MusicObj)->IsInState(s_FightA))
        NewVol -= 10.0f;
    if (CurrVolume != NewVol) {
        CurrVolume = NewVol;
        if (GetLevel()->Engine->Audio) {
            if (SlowTrans)
                GetLevel()->Engine->Audio->ChangeSoundVolume(this, NewVol, 5.0f, 7);
            else
                GetLevel()->Engine->Audio->ChangeSoundVolume(this, NewVol, 0.25f, 7);
        }
    }
}
