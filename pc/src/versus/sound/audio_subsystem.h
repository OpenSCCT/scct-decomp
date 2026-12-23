// audio_subsystem.h -- UAudioSubsystem, what the engine asks of its sound system
#ifndef VERSUS_SOUND_AUDIO_SUBSYSTEM_H
#define VERSUS_SOUND_AUDIO_SUBSYSTEM_H

#include "../core/exec.h"
#include "../object/subsystem.h"

class AActor;
class FSceneNode;
class FString;
class USound;
class UViewport;
struct FVector;
template<class T> class TArray;

// What PlaySound may be told about a sound. The names are invented.
enum EPlaySoundFlags {
    SF_No3D = 0x10
};

// Engine.AudioSubsystem: 0x2c bytes. The shipped editor names the functions in the texts of its
// error guards. SetVoiceChatQuality, IsLowQualitySound, GetViewport, Mute and FadeOut are invented.
class UAudioSubsystem : public USubsystem, public FExec {
public:
    virtual ~UAudioSubsystem();

    virtual UBOOL Init() = 0;                                       // slot 23
    virtual void SetViewport(UViewport *Viewport) = 0;
    virtual void Update(FSceneNode *Scene) = 0;
    virtual void RegisterSound(USound *Sound) = 0;
    virtual void UnregisterSound(USound *Sound) = 0;
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
        FLOAT Volume, FLOAT Radius, FLOAT Pitch, DWORD Flags, FLOAT FadeInTime, FLOAT Priority,
        INT Bone) = 0;
    virtual UBOOL StopSound(AActor *Actor, USound *Sound) = 0;
    virtual void SetSwitch(BYTE Switch) = 0;                        // slot 30
    virtual INT PlayMusic(USound *Song, FLOAT FadeInTime) = 0;
    virtual UBOOL StopMusic(USound *Song, INT SongHandle, FLOAT FadeOutTime) = 0;
    virtual INT StopAllMusic(FLOAT FadeOutTime) = 0;
    virtual USound *GetCurrentMusic() = 0;
    virtual void SetVoiceChatterId(BYTE Id) = 0;                    // slot 35
    virtual void ChangeVoiceChatter(BYTE Id, UBOOL bAdd) = 0;
    virtual void EnterVoiceChat() = 0;
    virtual void LeaveVoiceChat() = 0;
    virtual void MuteVoiceChatter(BYTE Id, UBOOL bMute) = 0;
    virtual UBOOL IsVoiceChatter(BYTE Id) = 0;                      // slot 40
    virtual void SetVoiceLoopBack(UBOOL bLoopBack) = 0;
    virtual void SetVoiceMask(INT Mask) = 0;
    virtual BYTE GetVoiceMask() = 0;
    virtual UBOOL OutputVoiceToSpeakers(UBOOL bToSpeakers) = 0;
    virtual UBOOL GetVoiceToSpeakersState() = 0;                    // slot 45
    virtual void SetVoiceChatQuality(INT Quality) = 0;
    virtual UBOOL IsLowQualitySound() = 0;
    virtual void NoteDestroy(AActor *Actor) = 0;
    virtual UViewport *GetViewport() = 0;
    virtual void CleanUp() = 0;                                     // slot 50
    virtual void GetAllPlayingSounds(TArray<FVector> *SoundLocation,
        TArray<INT> *SoundIntensity) = 0;
    virtual FLOAT GetSoundVolume() = 0;
    virtual void SetSoundVolume(FLOAT Volume) = 0;
    virtual FLOAT GetMusicVolume() = 0;
    virtual void SetMusicVolume(FLOAT Volume) = 0;                  // slot 55
    virtual FLOAT GetAmbientVolume() = 0;
    virtual void SetAmbientVolume(FLOAT Volume) = 0;
    virtual FLOAT GetVoiceChatVolume() = 0;
    virtual void SetVoiceChatVolume(FLOAT Volume) = 0;
    virtual UBOOL isEAXEnabled() = 0;                               // slot 60
    virtual void UpdateRadius(FSceneNode *SceneNode) = 0;
    virtual void SetZoom(FLOAT Zoom) = 0;
    virtual void SetWeirdEffect(FLOAT Amount) = 0;
    virtual void SetMap(FString Map) = 0;
    virtual void VirtualSlot65(INT Unknown) = 0;                               // 65 to 67 do nothing in UNIAudio
    virtual void VirtualSlot66() = 0;
    virtual void VirtualSlot67() = 0;
    virtual void Mute() = 0;
    virtual void FadeOut() = 0;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

extern UAudioSubsystem *GAudio;                     // the subsystem in use, 0 while there is none

#endif
