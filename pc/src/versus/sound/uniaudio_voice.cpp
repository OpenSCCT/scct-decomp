// uniaudio_voice.cpp -- voice chat in the UNIAudio subsystem and its device
#include "uniaudio_subsystem.h"
#include "ds_audio_voice.h"

// The script event calls, which the original has as inline functions.
struct APlayerController_eventServerGetVoiceChatters_Parms {
    APlayerController *Player;
};

inline void APlayerController::eventServerGetVoiceChatters(APlayerController *Player)
{
    APlayerController_eventServerGetVoiceChatters_Parms Parms;
    Parms.Player = Player;
    ProcessEvent(FindFunctionChecked(NAME_ServerGetVoiceChatters, 0), &Parms, 0);
}

struct APlayerController_eventServerChangeVoiceChatter_Parms {
    APlayerController *Player;
    UBOOL              bEnabled;
};

inline void APlayerController::eventServerChangeVoiceChatter(APlayerController *Player,
                                                             UBOOL bEnabled)
{
    APlayerController_eventServerChangeVoiceChatter_Parms Parms;
    Parms.Player = Player;
    Parms.bEnabled = bEnabled;
    ProcessEvent(FindFunctionChecked(NAME_ServerChangeVoiceChatter, 0), &Parms, 0);
}

// UUNIAudioSubsystem::OpenOwnVoice
void UUNIAudioSubsystem::SetVoiceLoopBack(UBOOL bOpen)
{
    Device.OpenOwnVoice(bOpen);
}

// UUNIAudioSubsystem::SetVoiceChatVolume
void UUNIAudioSubsystem::SetVoiceChatVolume(FLOAT Volume)
{
    Device.SetVoiceVolume(Volume);
}

// UUNIAudioSubsystem::ChangeVoiceChatter
void UUNIAudioSubsystem::ChangeVoiceChatter(BYTE Id, UBOOL bAdd)
{
    Device.ChangeVoiceChatter(Id, bAdd);
}

// UUNIAudioSubsystem::EnterVoiceChat
void UUNIAudioSubsystem::EnterVoiceChat()
{
    Device.EnterVoiceChat(Viewport);
}

// UUNIAudioSubsystem::LeaveVoiceChat
void UUNIAudioSubsystem::LeaveVoiceChat()
{
    Device.LeaveVoiceChat();
}

// UUNIAudioSubsystem::MuteVoiceChatter
void UUNIAudioSubsystem::MuteVoiceChatter(BYTE Id, UBOOL bMute)
{
    Device.MuteVoiceChatter(Id, bMute);
}

// FSoundDevice::ChangeVoiceChatter
void FSoundDevice::ChangeVoiceChatter(BYTE Id, UBOOL bAdd)
{
    if (!Voice || ChatterId == Id)
        return;
    INT i;
    if (bAdd) {
        for (i = 0; i < Chatters.Num(); i++) {
            if (Chatters(i).ChatterId == Id)
                break;
        }
        if (i == Chatters.Num()) {
            Chatters.AddZeroed();
            Chatters(i).bOpen = 1;
            Chatters(i).bWanted = 0;
            Chatters(i).ChatterId = Id;
        }
    } else {
        for (i = 0; i < Chatters.Num(); i++) {
            if (Chatters(i).ChatterId == Id) {
                Chatters.FSArray::Remove(i, 1, sizeof(FChatterState));
                return;
            }
        }
    }
}

// FSoundDevice::EnterVoiceChat
void FSoundDevice::EnterVoiceChat(UViewport *Viewport)
{
    ChatterId = 0;
    Voice->Start();
    Viewport->Actor->eventServerGetVoiceChatters(Viewport->Actor);
    for (INT i = 0; i < 4; i++) {
        if (Voice && (Voice->DeviceFlags & (1 << i)))
            Viewport->Actor->eventServerChangeVoiceChatter(Viewport->Actor, 1);
    }
}

// FSoundDevice::MuteVoiceChatter
void FSoundDevice::MuteVoiceChatter(BYTE Id, UBOOL bMute)
{
    for (INT i = 0; i < Chatters.Num(); i++) {
        if (Chatters(i).ChatterId == Id) {
            Chatters(i).bWanted = bMute;
            break;
        }
    }
    UpdateVoiceChannels();
}

// FSoundDevice::UpdateVoiceChannels
void FSoundDevice::UpdateVoiceChannels()
{
    for (INT i = 0; i < Chatters.Num(); i++) {
        if (Chatters(i).bWanted != Chatters(i).bOpen) {
            INT bDone;
            if (Chatters(i).bWanted)
                bDone = Voice->CloseChannel(Chatters(i).ChatterId);
            else
                bDone = Voice->OpenChannel(Chatters(i).ChatterId);
            if (!bDone)
                Chatters(i).bOpen = Chatters(i).bWanted;
        }
    }
}

// Scaffolding for the link, not part of the units.
void Escape(FMalloc **Allocator);
void Driver_Voice(UUNIAudioSubsystem *Audio, BYTE Id, UBOOL bOn)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::ChangeVoiceChatter(Id, bOn);
    Audio->UUNIAudioSubsystem::EnterVoiceChat();
    Audio->UUNIAudioSubsystem::MuteVoiceChatter(Id, bOn);
    Audio->UUNIAudioSubsystem::SetVoiceLoopBack(bOn);
    Audio->UUNIAudioSubsystem::ChangeVoiceChatter(Id, !bOn);
    Audio->UUNIAudioSubsystem::EnterVoiceChat();
    Audio->UUNIAudioSubsystem::MuteVoiceChatter(Id, !bOn);
    Audio->UUNIAudioSubsystem::SetVoiceLoopBack(!bOn);
}

void Driver_VoiceForward(UUNIAudioSubsystem *Audio, FLOAT Volume)
{
    Audio->UUNIAudioSubsystem::LeaveVoiceChat();
    Audio->UUNIAudioSubsystem::SetVoiceChatVolume(Volume);
    Audio->UUNIAudioSubsystem::LeaveVoiceChat();
}
