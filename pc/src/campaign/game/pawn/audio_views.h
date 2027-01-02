// audio_views.h -- UAudioSubsystem with the question whether an actor talks
// VIEW: part of UAudioSubsystem, to be joined with sound/audio_subsystem.h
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
    virtual void SetViewport(UViewport *Viewport);  // slot 26, name taken over from Versus
    virtual void VirtualSlot27();
    virtual UBOOL StopSound(AActor *Actor, USound *Sound, FLOAT FadeTime, INT Slot);
    virtual UViewport *GetViewport();
    virtual void VirtualSlot30();
    // The names behind Slot are those of the script function Actor.PlaySound.
    virtual UBOOL PlaySound(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Fade, INT FadeType,
                            FLOAT dbValue, UBOOL Mask);
    virtual UBOOL IsPlaying(AActor *Actor, USound *Sound);
    virtual UBOOL IsPlayingAnyActor(AActor *Actor);
    virtual UBOOL IsTalking(AActor *Actor);                                     // 34, name invented (0x2809b0)
    virtual void VirtualSlot35();
    virtual void ChangeSoundVolume(AActor *Actor, USound *Sound, FLOAT Volume, INT Slot);
    virtual void VirtualSlot37(AActor *Actor, INT Option2, INT Option3, FLOAT Option4, INT Option5);
    virtual INT StopAllVoicesActor(AActor *Actor, INT Option2);
    virtual void StopAllSoundsType(BYTE Type);
    virtual void StopAllSounds();
    virtual void Add_dBInfo_ToSound(AActor *Actor, FLOAT dbValue, USound *Sound, UBOOL bMasking);
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual FLOAT GetSoundPosition(AActor *Actor, USound *Sound);
    virtual void SetVolumeLineValue(INT Line, FLOAT Value);
    virtual FLOAT GetVolumeLineValue(INT Line);
    virtual void VirtualSlot48();
    virtual void AddSoundRequest(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Value1,
                                 FLOAT Value2, INT Flags);
    virtual void FlushRequests(AActor *Actor);
    // The effect is passed as a full word (an enumeration, most likely); the script passes a byte.
    virtual void SetReverbEffect(INT Effect, AActor *Actor);
    virtual void VerifyOcclusion();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void SetLaserMicSession(INT Option1);
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void StartFadeOut(FLOAT Option1);
    virtual void VirtualSlot74();
    virtual UBOOL IsGameOver();
    virtual void VirtualSlot76();
    virtual FLOAT GetdBValueFromIntensity(BYTE MI);
    virtual void VirtualSlot78();
    virtual UBOOL StartConversation(AActor *Actor, INT Type, INT Priority);     // 79, name invented (0x293be0)
    virtual void NotifyAudioEndConversation(AActor *Actor);
    virtual UBOOL IsAConversationPlaying(AActor *Actor);
    virtual void VirtualSlot82();
    virtual void AddMaskingFadeOut(AActor *Actor);
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void CheckForConversationInterruption(UBOOL bStress);
    virtual void CheckForConversationContinuation();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100(AActor *Actor);                                 // called at 0x298040
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();

    DECLARE_LAZY_CLASS_IN(UAudioSubsystem, L"Engine")
};

#endif // CAMPAIGN_SOUND_AUDIO_SUBSYSTEM_H
