// dare_audio_subsystem.h -- UDareAudioSubsystem, the sound system on top of the DARE library
//
// The name of the class, those of SEC_InitSound and of some allocations are the binary's. The names behind the other
// functions are invented unless the script functions of the game give them; VirtualSlot<n> is not identified.
#ifndef CAMPAIGN_SOUND_DARE_AUDIO_SUBSYSTEM_H
#define CAMPAIGN_SOUND_DARE_AUDIO_SUBSYSTEM_H

#include "../core/containers.h"
#include "subsystem_views.h"
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../engine/engine.h"
#include "../engine/engine_clock.h"
#include "../engine/viewport.h"
#include "../game/player/echelon_player_controller.h"
#include "../level/level.h"
#include "../lib/dare/sound_propagation.h"
#include "sound.h"

class AEchelonLevelInfo;
class USkeletalMeshInstance;
class VolumetricSound;

// VIEW: part of UAudioSubsystem, to be joined with audio_subsystem.h. There most slots have no parameters yet.
// Engine.AudioSubsystem: 0x2c bytes, 105 virtual functions, all pure but slot 30
class UAudioSubsystem : public USubsystem {
public:
    virtual ~UAudioSubsystem() { ConditionalDestroy(); }

    virtual UBOOL VirtualSlot25(INT Option) = 0;
    virtual void SetViewport(UViewport *InViewport) = 0;
    virtual void Update(INT Option) = 0;                // slot 27
    // Ends the sound of an actor and tells whether it played.
    virtual UBOOL StopSound(AActor *Actor, USound *Sound, FLOAT FadeTime, INT FadeType) = 0;
    virtual UViewport *GetViewport() = 0;
    virtual void VirtualSlot30();
    // The names behind Slot are those of the script function Actor.PlaySound.
    virtual UBOOL PlaySound(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Fade, INT FadeType, FLOAT dbValue,
                            UBOOL Mask) = 0;
    virtual UBOOL IsPlaying(AActor *Actor, USound *Sound) = 0;
    virtual UBOOL IsPlayingAnyActor(USound *Sound) = 0;
    virtual UBOOL VirtualSlot34(AActor *Actor) = 0;
    virtual UBOOL IsSpeaking(AActor *Actor) = 0;        // slot 35
    virtual void ChangeSoundVolume(AActor *Actor, FLOAT Volume, FLOAT FadeTime, INT FadeType) = 0;
    // Ends the sounds of an actor. Slot 37.
    virtual void StopActor(AActor *Actor, UBOOL bDestroyed, UBOOL bKeepAmbient, FLOAT FadeTime, INT FadeType) = 0;
    virtual INT StopAllVoicesActor(AActor *Actor, UBOOL bBarks) = 0;
    virtual void StopAllSoundsType(BYTE Type) = 0;
    virtual void StopAllSounds() = 0;
    virtual void Add_dBInfo_ToSound(AActor *Actor, FLOAT dbValue, USound *Sound, UBOOL bMasking) = 0;
    virtual void VirtualSlot42(FString MapName) = 0;
    virtual void VirtualSlot43() = 0;
    virtual FLOAT GetEventLength(INT EditorId) = 0;     // slot 44
    virtual FLOAT GetSoundPosition(AActor *Actor, USound *Sound) = 0;
    virtual void SetVolumeLineValue(BYTE Line, FLOAT Value) = 0;
    virtual FLOAT GetVolumeLineValue(BYTE Line) = 0;
    virtual void VirtualSlot48(FString MapName) = 0;
    virtual void AddSoundRequest(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Delay, FLOAT dbValue, INT Mask) = 0;
    virtual void FlushRequests(AActor *Actor) = 0;
    virtual void SetReverbEffect(INT Effect, AActor *Actor) = 0;
    virtual void VerifyOcclusion() = 0;
    virtual void SaveAudioData() = 0;                   // slot 53
    virtual void LoadAudioData() = 0;                   // slot 54
    virtual void PauseSounds() = 0;                     // slot 55
    virtual void VirtualSlot56() = 0;
    virtual void VirtualSlot57() = 0;
    virtual void VirtualSlot58() = 0;
    virtual void VirtualSlot59() = 0;
    virtual void VirtualSlot60() = 0;
    virtual void VirtualSlot61() = 0;
    virtual void VirtualSlot62() = 0;
    virtual void VirtualSlot63() = 0;
    virtual void VirtualSlot64() = 0;
    virtual void VirtualSlot65() = 0;
    virtual void VirtualSlot66() = 0;
    virtual void SetLaserMicSession(INT Session) = 0;
    virtual UBOOL IsDestroyed(AActor *Actor, INT *Index) = 0;       // slot 68
    virtual struct FDareDeletedActor *GetDestroyed(INT Index) = 0;  // slot 69
    virtual void VirtualSlot70(INT Option1, INT Option2) = 0;
    virtual void VirtualSlot71(INT Option) = 0;
    virtual INT VirtualSlot72() = 0;
    virtual void StartFadeOut(FLOAT Duration) = 0;
    virtual void EndFadeOut() = 0;                      // slot 74
    virtual UBOOL IsGameOver() = 0;
    virtual void VirtualSlot76() = 0;
    virtual FLOAT GetdBValueFromIntensity(BYTE MI) = 0;
    virtual FLOAT GetOcclusion(FVector Place, AActor *Actor, FLOAT *Distance) = 0;      // slot 78
    virtual UBOOL StartConversation(AActor *Actor, INT Type, INT Priority) = 0;
    virtual void NotifyAudioEndConversation(AActor *Actor) = 0;
    virtual UBOOL IsAConversationPlaying(AActor *Actor) = 0;
    virtual void PlayBark(AActor *Actor, USound *Sound, UBOOL bPlayNow, BYTE Slot, FLOAT Radius, UBOOL bNoise,
                          UBOOL bStopWithAnimation, FName Animation) = 0;       // slot 82
    virtual void AddMaskingFadeOut(AActor *Actor) = 0;
    virtual void *GetSoundDevice() = 0;                 // slot 84
    virtual INT VirtualSlot85() = 0;
    virtual void VirtualSlot86(INT Option) = 0;
    virtual INT VirtualSlot87() = 0;
    virtual void VirtualSlot88(INT Option) = 0;
    virtual FLOAT VirtualSlot89(AActor *Actor) = 0;
    virtual void VirtualSlot90(INT Option) = 0;
    virtual void VirtualSlot91(INT Option1, INT Option2) = 0;
    virtual void VirtualSlot92(INT Option) = 0;
    virtual void VirtualSlot93() = 0;
    virtual void VirtualSlot94() = 0;
    virtual void CheckForConversationInterruption(BYTE bStress) = 0;
    virtual void CheckForConversationContinuation() = 0;
    virtual void StopUpdateThread() = 0;                // slot 97
    virtual void StartUpdateThread() = 0;               // slot 98
    virtual void VirtualSlot99() = 0;
    virtual UBOOL IsAnotherActorSpeaking(AActor *Actor) = 0;        // slot 100
    virtual void VirtualSlot101(INT Option1, INT Option2, INT Option3, const FVector &First, INT Option5,
                                const FVector &Second, INT Option7) = 0;
    virtual FLOAT GetdBValueFromPercent(FLOAT Percent) = 0;         // slot 102
    virtual void SetVolumes(FLOAT Music, FLOAT Ambient, FLOAT Effects) = 0;     // slot 103
    virtual void PlayOriginalVoices(UBOOL bOriginal, UBOOL bSkipRefresh) = 0;   // slot 104
};

#pragma pack(push, 4)

// A sound that plays: 0x34 bytes ("DareAudioInternalDataSoundInfo").
struct FDareSoundInfo {
    USound *Sound;  // 0x0
    AActor *Actor;  // 0x4
    INT unk_8;
    LONG Id;  // 0xc, what the library knows it by
    FLOAT dbValue;  // 0x10
    FLOAT StartTime;  // 0x14
    BYTE Slot;  // 0x18
    UBOOL bActorDestroyed;  // 0x1c
    UBOOL bMasking;  // 0x20
    UBOOL bCounted;  // 0x24
    UBOOL bEndReported;  // 0x28, the other machine knows that it ended
    UBOOL bTimed;  // 0x2c, ends after the length of the sound
    INT unk_30;  // a number that the other machine knows the sound by, a guess
};

// A sound that starts after a delay: 0x20 bytes ("DareAudioInternalDataDelayedReq").
struct FDareDelayedRequest {
    USound *Sound;  // 0x0
    AActor *Actor;  // 0x4
    BYTE Slot;  // 0x8
    DOUBLE RequestTime;  // 0xc
    FLOAT Delay;  // 0x14
    FLOAT dbValue;  // 0x18
    UBOOL bMasking;  // 0x1c
};

// What is kept of an actor that went away while it still makes a sound: 0x30 bytes
// ("DareAudioInternalDataDeletedActor").
struct FDareDeletedActor {
    AActor *Actor;  // 0x0
    FLOAT SoundRadiusSaturation;  // 0x4
    FLOAT SoundRadiusBackground;  // 0x8
    FLOAT SoundRadiusInaudible;  // 0xc
    FLOAT SoundRadiusTransitLinear;  // 0x10
    FVector Location;  // 0x14
    FVector Velocity;  // 0x20
    AZoneInfo *Zone;  // 0x2c
};

// An actor that moves in the way of sounds ("DynOcc"): 0xc bytes.
struct FDynamicOccluder {
    AActor *Actor;  // 0x0
    UBOOL bDestroyed;  // 0x4
    INT unk_8;
};

// A conversation: 0xc bytes. The names of its members are those of LevelInfo.AudioSaveData.
struct FDareConversation {
    AActor *Owner;  // 0x0
    INT Type;  // 0x4
    INT Priority;  // 0x8
};

// A sound that stopped and masks others for a while longer: 0xc bytes.
struct FMaskingFade {
    AActor *Actor;  // 0x0
    FLOAT dbValue;  // 0x4
    FLOAT StartTime;  // 0x8
};

// A bark that ends with the animation of its speaker: 0x14 bytes.
struct FAnimatedBark {
    AActor *Actor;  // 0x0
    USound *Sound;  // 0x4
    INT Channel;  // 0x8
    USkeletalMeshInstance *Mesh;  // 0xc
    FName Animation;  // 0x10
};

// What is known about the walls between two actors: 0x14 bytes.
struct FOcclusionRecord {
    AActor *First;  // 0x0
    AActor *Second;  // 0x4
    FLOAT Value;  // 0x8
    DOUBLE Time;  // 0xc
};

struct FSoundZoneRecord {
    void *Zone;  // 0x0
    INT unk_4;
    INT unk_8;
    INT unk_c;
};

struct FSoundOpeningRecord {
    INT unk_0;
    void *Opening;  // 0x4
    INT unk_8;
};

struct FVolumetricSoundRecord {
    INT unk_0;
    INT unk_4;
    FVector unk_8;
    FVector unk_14;
    INT unk_20;
    INT unk_24;
    INT unk_28;
};

// Where the ears of one player are: three vectors for each.
struct FListenerPlace {
    FVector Location[2];  // 0x0
    FVector Normal[2];  // 0x18
};

// DareAudio.DareAudioSubsystem: 0x1ac bytes
class UDareAudioSubsystem : public UAudioSubsystem {
public:
    UDareAudioSubsystem();                              // 0x414470
    virtual ~UDareAudioSubsystem() { ConditionalDestroy(); }        // 0x4166c0
    virtual void Destroy();                             // 9: 0x40f540

    virtual UBOOL VirtualSlot25(INT Option);
    virtual void SetViewport(UViewport *InViewport);
    virtual void Update(INT Option);
    virtual UBOOL StopSound(AActor *Actor, USound *Sound, FLOAT FadeTime, INT FadeType);
    virtual UViewport *GetViewport();
    virtual UBOOL PlaySound(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Fade, INT FadeType, FLOAT dbValue,
                            UBOOL Mask);
    virtual UBOOL IsPlaying(AActor *Actor, USound *Sound);
    virtual UBOOL IsPlayingAnyActor(USound *Sound);
    virtual UBOOL VirtualSlot34(AActor *Actor);
    virtual UBOOL IsSpeaking(AActor *Actor);
    virtual void ChangeSoundVolume(AActor *Actor, FLOAT Volume, FLOAT FadeTime, INT FadeType);
    virtual void StopActor(AActor *Actor, UBOOL bDestroyed, UBOOL bKeepAmbient, FLOAT FadeTime, INT FadeType);
    virtual INT StopAllVoicesActor(AActor *Actor, UBOOL bBarks);
    virtual void StopAllSoundsType(BYTE Type);
    virtual void StopAllSounds();
    virtual void Add_dBInfo_ToSound(AActor *Actor, FLOAT dbValue, USound *Sound, UBOOL bMasking);
    virtual void VirtualSlot42(FString MapName);
    virtual void VirtualSlot43();
    virtual FLOAT GetEventLength(INT EditorId);
    virtual FLOAT GetSoundPosition(AActor *Actor, USound *Sound);
    virtual void SetVolumeLineValue(BYTE Line, FLOAT Value);
    virtual FLOAT GetVolumeLineValue(BYTE Line);
    virtual void VirtualSlot48(FString MapName);
    virtual void AddSoundRequest(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Delay, FLOAT dbValue, INT Mask);
    virtual void FlushRequests(AActor *Actor);
    virtual void SetReverbEffect(INT Effect, AActor *Actor);
    virtual void VerifyOcclusion();
    virtual void SaveAudioData();
    virtual void LoadAudioData();
    virtual void PauseSounds();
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
    virtual void SetLaserMicSession(INT Session);
    virtual UBOOL IsDestroyed(AActor *Actor, INT *Index);
    virtual FDareDeletedActor *GetDestroyed(INT Index);
    virtual void VirtualSlot70(INT Option1, INT Option2);
    virtual void VirtualSlot71(INT Option);
    virtual INT VirtualSlot72();
    virtual void StartFadeOut(FLOAT Duration);
    virtual void EndFadeOut();
    virtual UBOOL IsGameOver();
    virtual void VirtualSlot76();
    virtual FLOAT GetdBValueFromIntensity(BYTE MI);
    virtual FLOAT GetOcclusion(FVector Place, AActor *Actor, FLOAT *Distance);
    virtual UBOOL StartConversation(AActor *Actor, INT Type, INT Priority);
    virtual void NotifyAudioEndConversation(AActor *Actor);
    virtual UBOOL IsAConversationPlaying(AActor *Actor);
    virtual void PlayBark(AActor *Actor, USound *Sound, UBOOL bPlayNow, BYTE Slot, FLOAT Radius, UBOOL bNoise,
                          UBOOL bStopWithAnimation, FName Animation);
    virtual void AddMaskingFadeOut(AActor *Actor);
    virtual void *GetSoundDevice();
    virtual INT VirtualSlot85();
    virtual void VirtualSlot86(INT Option);
    virtual INT VirtualSlot87();
    virtual void VirtualSlot88(INT Option);
    virtual FLOAT VirtualSlot89(AActor *Actor);
    virtual void VirtualSlot90(INT Option);
    virtual void VirtualSlot91(INT Option1, INT Option2);
    virtual void VirtualSlot92(INT Option);
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void CheckForConversationInterruption(BYTE bStress);
    virtual void CheckForConversationContinuation();
    virtual void StopUpdateThread();
    virtual void StartUpdateThread();
    virtual void VirtualSlot99();
    virtual UBOOL IsAnotherActorSpeaking(AActor *Actor);
    virtual void VirtualSlot101(INT Option1, INT Option2, INT Option3, const FVector &First, INT Option5,
                                const FVector &Second, INT Option7);
    virtual FLOAT GetdBValueFromPercent(FLOAT Percent);
    virtual void SetVolumes(FLOAT Music, FLOAT Ambient, FLOAT Effects);
    virtual void PlayOriginalVoices(UBOOL bOriginal, UBOOL bSkipRefresh);

    const TCHAR *GetVoiceLanguage();                    // 0x40e8d0
    void CreateVolumes();                               // 0x40e720
    SndReal *GetVolumeLine(BYTE Line);                  // in line in 0x40e750 and 0x40e7e0
    void SetMicrophone();                               // 0x412a90
    void AddObjectTypes();                              // 0x412b20
    FVector TurnToListener(FVector Place);              // 0x4102f0
    UBOOL CanBeHeard(AActor *Actor);                    // 0x410500
    void UpdateListeners();                             // 0x410130
    void UpdateAmbientSounds();                         // 0x410730
    void UpdateStressVolumes();                         // 0x410f30
    void ForgetOcclusion();                             // 0x413950
    UBOOL StopSoundWith(INT Option, FLOAT FadeTime, INT FadeType);  // 0x4147a0, by the member at 0x30
    void ForgetSound(FDareSoundInfo *&Info);             // in line in all functions that end sounds, 0x414670 and others
    void StartRequests();                               // 0x414e00
    void StopAnimatedBarks();                           // 0x414e90
    void CollectActors();                               // 0x414f50
    void ForgetDestroyedActors();                       // 0x4150a0
    void RemoveEndedSounds();                           // 0x415120
    FLOAT GetOcclusionBetween(AActor *First, AActor *Second);       // 0x415fd0
    FLOAT GetFadedMasking(FDareSoundInfo *Info);           // 0x40e690
    FLOAT GetMaskingAt(AActor *Actor, FDareSoundInfo *Info);        // 0x416b30
    FLOAT GetZoneMaskingAt(AActor *Actor, FDareSoundInfo *Info);    // 0x416e70
    void EndVolumetricSounds();                         // 0x41ae00

    TArray<FDareSoundInfo *> Sounds;  // 0x2c
    TArray<FDareDelayedRequest *> Requests;  // 0x38
    TArray<FDareDeletedActor *> DestroyedActors;  // 0x44
    TArray<void *> unk_50;
    TArray<FDynamicOccluder *> Occluders;  // 0x5c
    TArray<AActor *> AmbientActors;  // 0x68
    TArray<FSoundZoneRecord> Zones;  // 0x74
    TArray<FDareConversation> Conversations;  // 0x80
    TArray<FMaskingFade *> MaskingFades;  // 0x8c
    TArray<FAnimatedBark *> AnimatedBarks;  // 0x98
    TArray<FOcclusionRecord> Occlusions;  // 0xa4
    TArray<FSoundOpeningRecord> Openings;  // 0xb0
    TArray<FVolumetricSoundRecord> VolumetricSounds;  // 0xbc
    AEPlayerController *Player;  // 0xc8
    ALevelInfo *Level;  // 0xcc
    void *UpdateThread;  // 0xd0
    INT bUpdateThreadRuns;  // 0xd4, set back by the program while the thread works
    INT unk_d8;
    INT unk_dc;
    INT unk_e0;
    INT unk_e4;
    INT unk_e8;
    INT unk_ec;
    UBOOL bSplitScreen;  // 0xf0, two players at one machine
    UBOOL bOnline;  // 0xf4
    UBOOL bPaused;  // 0xf8
    UBOOL unk_fc;
    UBOOL unk_100;
    MicrophoneCallbacks Microphone;  // 0x104
    ListenerCallbacks Listener;  // 0x114
    AxesCallbacks Axes;  // 0x118
    struct Microphone *MicrophoneId;  // 0x11c
    INT CountedSounds;  // 0x120
    INT unk_124;
    INT unk_128;
    INT unk_12c;
    INT unk_130;
    INT unk_134;
    SpareItem *MusicVolume;  // 0x138
    SpareItem *EffectsVolume;  // 0x13c
    SpareItem *AmbientVolume;  // 0x140
    PropagationCallbacks *EffectType;  // 0x144, sounds that travel through zones
    LONG UnoccludedType;  // 0x148; 0x148 to 0x15c: numbers of object types, as AddObjectType returns them
    LONG MusicType;  // 0x14c
    PropagationCallbacks *VoiceType;  // 0x150
    LONG ClearVoiceType;  // 0x154, clear speech, a guess
    LONG AmbientType;  // 0x158
    LONG HumType;  // 0x15c, SLOT_40Amb
    FLOAT VoiceVolume;  // 0x160
    FLOAT OcclusionLifetime;  // 0x164
    INT CurrentReverb;  // 0x168
    BYTE bFadingOut;  // 0x16c
    FListenerPlace Listeners;  // 0x170
    INT unk_1a0;
    INT unk_1a4;
    UBOOL bOriginalVoices;  // 0x1a8

private:
    void SEC_InitSound();                               // 0x4133a0, the name is the binary's
};

#pragma pack(pop)

// The viewport that the sound system belongs to. The name is invented.
extern UViewport *GSoundViewport;       // 0x11317608
extern UBOOL GSoundStarted;             // 0x11317604
extern UDareAudioSubsystem *GDareAudio;    // 0x111fa4e8
extern const TCHAR *GOriginalLanguage;

// Tells the other machine of a co-op game that a sound ended, netz/session_control.cpp.
UBOOL SendSoundEvent(INT Number);

// The library, beyond its headers. The names are invented.
SpareItem *NewSpareItem();
void StopEventNow(long id);
void StartTheme(void *theme);
float GetLengthOfEvent(SoundEvent *event);
void PauseType(long object_type);
void ResumeType(long object_type);
void StopType(long object_type);
int IsEventPlaying(long id);
void ShutDownSound();
void DeleteMicrophones();
void ChangeTypeVolume(long object_type, float volume);

// The same for the sounds that travel through zones, and for those without a single place.
void DPSP_StopEvent(long id, float fade, SND_tdeFadeType fade_type);
int DPSP_IsEventPlaying(long id);
float DPSP_GetPlayingTime(long id);
float DPSP_GetEventVolume(long id, PropagationCallbacks *callbacks);
void DPSP_PauseType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type);
void DPSP_ResumeType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type);
void DPSP_StopType(PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type);
void DPSP_StopObject(void *object, PropagationCallbacks *callbacks, float fade, SND_tdeFadeType fade_type);
void DPSP_SetObjectVolume(void *object, PropagationCallbacks *callbacks, float volume, float fade,
                          SND_tdeFadeType fade_type);
void DPSP_SetTypeVolume(float volume, float fade, SND_tdeFadeType fade_type);
void DPVS_Pause(float fade, SND_tdeFadeType fade_type);
void DPVS_Resume(float fade, SND_tdeFadeType fade_type);
void DPVS_Exit();
void DPSP_Exit();
int DPSP_DeleteOpening(void *opening);
int DPSP_DeleteZone(void *zone);

#endif // CAMPAIGN_SOUND_DARE_AUDIO_SUBSYSTEM_H
