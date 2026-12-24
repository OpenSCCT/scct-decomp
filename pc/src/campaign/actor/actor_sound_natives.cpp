// actor_sound_natives.cpp -- script native AActor::execGetSoundDuration.

#include "../script/script_frame.h"
#include "actor.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "../sound/audio_subsystem.h"
#include "../sound/sound.h"

// AActor::execGetSoundDuration
void AActor::execGetSoundDuration(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_FINISH;
    if (Sound)
        *(FLOAT *)Result = Sound->GetDuration();
    else
        *(FLOAT *)Result = 0.0f;
}

// AActor::execIsPlaying
void AActor::execIsPlaying(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_FINISH;
    if (Sound)
    {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio)
        {
            *(DWORD *)Result = Audio->IsPlaying(this, Sound);
            return;
        }
    }
    *(DWORD *)Result = 0;
}

// AActor::execIsPlayingAnyActor
void AActor::execIsPlayingAnyActor(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Other);
    P_FINISH;
    if (Other)
    {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio)
        {
            *(DWORD *)Result = Audio->IsPlayingAnyActor(Other);
            return;
        }
    }
    *(DWORD *)Result = 0;
}

// AActor::execStopAllVoicesActor
// Parameters are named by position; the script declaration is not decoded yet.
void AActor::execStopAllVoicesActor(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Option1);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        *(DWORD *)Result = Audio->StopAllVoicesActor(this, Option1);
    else
        *(DWORD *)Result = 0;
}

// AActor::execNotifyAudioEndConversation
void AActor::execNotifyAudioEndConversation(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->NotifyAudioEndConversation(this);
}

// AActor::execIsAConversationPlaying
void AActor::execIsAConversationPlaying(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        *(DWORD *)Result = Audio->IsAConversationPlaying(this);
    else
        *(DWORD *)Result = 0;
}

// AActor::execStopAllSounds
void AActor::execStopAllSounds(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->StopAllSounds();
}

// AActor::execStopAllSoundsType
void AActor::execStopAllSoundsType(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Type);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->StopAllSoundsType(Type);
}

// AActor::execVerifyOcclusion
void AActor::execVerifyOcclusion(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->VerifyOcclusion();
}

// AActor::execGetSoundPosition
void AActor::execGetSoundPosition(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_FINISH;
    if (Sound)
    {
        UAudioSubsystem *Audio = XLevel->Engine->Audio;
        if (Audio)
        {
            *(FLOAT *)Result = Audio->GetSoundPosition(this, Sound);
            return;
        }
    }
    *(FLOAT *)Result = 0.0f;
}

// AActor::execFlushRequests
void AActor::execFlushRequests(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->FlushRequests(this);
}

// AActor::execSetReverbEffect
void AActor::execSetReverbEffect(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Effect);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->SetReverbEffect(Effect, this);
}

// AActor::execSetVolumeLineValue
void AActor::execSetVolumeLineValue(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Line);
    P_GET_FLOAT(Value);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->SetVolumeLineValue(Line, Value);
}

// AActor::execGetVolumeLineValue
void AActor::execGetVolumeLineValue(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Line);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        *(FLOAT *)Result = Audio->GetVolumeLineValue(Line);
    else
        *(FLOAT *)Result = 0.0f;
}

// AActor::execAddMaskingFadeOut
void AActor::execAddMaskingFadeOut(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->AddMaskingFadeOut(this);
}

// AActor::execPauseSound
// The parameter is named by position; the script declaration is not decoded yet.
void AActor::execPauseSound(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(Option1);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
    {
        if (Option1)
            Audio->VirtualSlot56();
        else
            Audio->VirtualSlot55();
    }
}

// AActor::execResumeSound
// The parameter is named by position; the script declaration is not decoded yet.
void AActor::execResumeSound(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(Option1);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
    {
        if (Option1)
            Audio->VirtualSlot58();
        else
            Audio->VirtualSlot57();
    }
}

// AActor::execSetLaserMicSession
// The parameter is named by position; the script declaration is not decoded yet.
void AActor::execSetLaserMicSession(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Option1);
    P_FINISH;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->SetLaserMicSession(Option1);
}
