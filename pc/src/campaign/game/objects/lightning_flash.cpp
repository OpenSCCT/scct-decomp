// lightning_flash.cpp -- AELightning: when it strikes, its lights and its thunder
// The names come from the class in the scripts and from the virtual functions of AActor and AEmitter.

#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../engine/engine.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../particles/random_ranges.h"
#include "../../sound/audio_subsystem.h"
#include "echelon_light.h"
#include "lightning_views.h"
#include "random_sound_event.h"

extern INT GIsEditor;

// AELightning::Flash (0x305aa0) -- counts the flash down. Returns whether the lights are on.
INT AELightning::Flash(FLOAT _dt)
{
    if (!SyncLightsWithFlash)
        return 1;
    flashStartup -= _dt;
    if (flashStartup <= 0.0) {
        flashTime -= _dt;
        if (flashTime <= 0.0) {
            for (INT i = 0; i < ELights.Num(); i++) {
                AELight *Light = ELights(i);
                if (Light)
                    Light->LightType = 0;
            }
        } else
            SwitchAttachedLights(1);
    }
    return 0;
}

// AELightning::PostLoad (0x305b30) -- turns its lights to the kind they start with.
void AELightning::PostLoad()
{
    AEmitter::PostLoad();
    for (INT i = 0; i < ELights.Num(); i++) {
        AELight *Light = ELights(i);
        if (Light)
            Light->LightType = Light->InitialLightType;
    }
}

// The entry of a light in the list of the editor, or -1. The name is invented.
static inline INT FindEdLight(const TArray<FLightningEdLight> &List, AELight *Light)
{
    for (INT i = 0; i < List.Num(); i++) {
        if (Light == List(i).ELight)
            return i;
    }
    return -1;
}

// AELightning::PostBeginPlay (0x305d40) -- gives each light the kind that the editor kept for it. In a game of several
// players the lights stay off.
void AELightning::PostBeginPlay()
{
    AEmitter::PostBeginPlay();
    if (Level->bMultiplayerMap) {
        for (INT i = 0; i < ELights.Num(); i++) {
            AELight *Light = ELights(i);
            if (Light) {
                Light->InitialLightType = 0;
                Light->LightType = 0;
            }
        }
    } else {
        for (INT i = 0; i < ELights.Num(); i++) {
            AELight *Light = ELights(i);
            if (Light) {
                INT Index = FindEdLight(ed_ELights, Light);
                if (Index != -1)
                    Light->InitialLightType = ed_ELights(Index).initialType;
                else
                    Light->InitialLightType = 2;
            }
        }
    }
}

// AELightning::CurrentProp (0x305e40) -- the values for the present weather, or none.
FLightningWeatherProp *AELightning::CurrentProp()
{
    if (currentPropIdx >= 0 && currentPropIdx < weatherPropArray.Num())
        return &weatherPropArray(currentPropIdx);
    return 0;
}

// AELightning::Respawn (0x306120) -- lets it strike again: chooses how long the flash lasts and starts the thunder at the
// player or at his character.
void AELightning::Respawn()
{
    AEmitter::Respawn();
    FLightningWeatherProp *Prop = CurrentProp();
    if (Prop) {
        flashStartup = Prop->flashStartupTime;
        flashTime = Prop->flashDuration.GetSynchedRand();
        if (Prop->oneShotSounds && Prop->oneShotSounds->sounds.Num() && XLevel && XLevel->GetLevelInfo()
            && XLevel->GetLevelInfo()->Game && XLevel->Engine->Audio) {
            if (!localPlayer) {
                for (INT i = 0; i < XLevel->GetLevelInfo()->Game->pPlayerList.Num(); i++) {
                    if (!XLevel->GetLevelInfo()->Game->pPlayerList(i)->bRemote) {
                        localPlayer = XLevel->GetLevelInfo()->Game->pPlayerList(i);
                        break;
                    }
                }
            }
            if (localPlayer) {
                if (appRand() > 0x3fff) {
                    bUsePawn = 0;
                    SoundPlayer = localPlayer;
                } else {
                    bUsePawn = 1;
                    SoundPlayer = localPlayer->Pawn;
                }
                Prop->SoundPlayed = Prop->oneShotSounds->eventPlayRandom(SoundPlayer, Prop->soundDelay);
            }
        }
    }
}

// The sound system of the engine. The name is invented.
static inline UAudioSubsystem *GetAudio(AActor *Actor) { return Actor->XLevel->Engine->Audio; }

// AELightning::Tick (0x306280) -- lets the thunder cover the other sounds for every player and strikes when it is time.
UBOOL AELightning::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    AEmitter::Tick(DeltaTime, TickType);
    FLightningWeatherProp *Prop = CurrentProp();
    if (!Prop) {
        Flash(DeltaTime);
        return 0;
    }
    if (TickType && !GIsEditor) {
        for (INT i = 0; i < XLevel->GetLevelInfo()->Game->pPlayerList.Num(); i++) {
            APlayerController *Player = XLevel->GetLevelInfo()->Game->pPlayerList(i);
            AActor *Source = bUsePawn ? (AActor *)Player->Pawn : (AActor *)Player;
            UAudioSubsystem *Playing = XLevel->Engine->Audio;
            if (Playing && Prop->oneShotSounds
                && Playing->IsPlaying(SoundPlayer, Prop->oneShotSounds->sounds(Prop->SoundPlayed))
                && Prop->MaskingIntervals.Num() >= Prop->SoundPlayed) {
                FLOAT Position = XLevel->Engine->Audio->GetSoundPosition(SoundPlayer,
                    Prop->oneShotSounds->sounds(Prop->SoundPlayed));
                TArray<FMaskingInterval> &List = Prop->MaskingIntervals(Prop->SoundPlayed).MArray;
                INT j;
                for (j = 0; j < List.Num(); j++) {
                    FMaskingInterval Interval = List(j);
                    if (Position >= Interval.StartTime && Position < Interval.EndTime) {
                        if (Player && Player->Pawn->Region.Zone->InteriorZone) {
                            GetAudio(this)->Add_dBInfo_ToSound(Source, GetAudio(this)->GetdBValueFromIntensity(Interval.Intensity) - 20.0f, Prop->oneShotSounds->sounds(Prop->SoundPlayed), 1);
                        } else {
                            GetAudio(this)->Add_dBInfo_ToSound(Source, GetAudio(this)->GetdBValueFromIntensity(Interval.Intensity), Prop->oneShotSounds->sounds(Prop->SoundPlayed), 1);
                        }
                        break;
                    }
                }
                if (j == Prop->MaskingIntervals.Num())
                    XLevel->Engine->Audio->Add_dBInfo_ToSound(Source, 0,
                        Prop->oneShotSounds->sounds(Prop->SoundPlayed), 1);
            }
        }
        Flash(DeltaTime);
        nextRespawnTimer -= DeltaTime;
        if (nextRespawnTimer <= 0.0f) {
            Respawn();
            nextRespawnTimer = Prop->interval.GetSynchedRand();
        }
    }
    return 1;
}
