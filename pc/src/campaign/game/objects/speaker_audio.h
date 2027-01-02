// speaker_audio.h -- UAudioSubsystem as far as the speakers use it
// VIEW: part of UAudioSubsystem, to be joined with sound/audio_subsystem.h. ChangeSoundVolume has the parameters
// of UDareAudioSubsystem::ChangeSoundVolume here.
#ifndef CAMPAIGN_SOUND_AUDIO_SUBSYSTEM_H
#define CAMPAIGN_SOUND_AUDIO_SUBSYSTEM_H

#include "../../actor/actor.h"
#include "../../object/subsystem.h"

class USound;
class UViewport;

// Engine.AudioSubsystem: 0x2c bytes, 105 virtual functions
class UAudioSubsystem : public USubsystem {
public:
    virtual ~UAudioSubsystem();
    virtual void VirtualSlot25();
    virtual void SetViewport(UViewport *Viewport);
    virtual void VirtualSlot27();
    virtual UBOOL StopSound(AActor *Actor, USound *Sound, FLOAT FadeTime, INT FadeType);
    virtual UViewport *GetViewport();
    virtual void VirtualSlot30();
    virtual UBOOL PlaySound(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Fade, INT FadeType, FLOAT dbValue,
        UBOOL Mask);
    virtual UBOOL IsPlaying(AActor *Actor, USound *Sound);
    virtual UBOOL IsPlayingAnyActor(AActor *Actor);
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void ChangeSoundVolume(AActor *Actor, FLOAT Volume, FLOAT FadeTime, INT FadeType);
};

#endif // CAMPAIGN_SOUND_AUDIO_SUBSYSTEM_H
