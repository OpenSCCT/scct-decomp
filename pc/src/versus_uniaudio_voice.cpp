// versus_uniaudio_voice.cpp -- the UNIAudio subsystem's list of voice chatters
#include "versus_uniaudio_subsystem.h"

// FSArray::Remove, RVA 0x11aa0, which the link inlined into ChangeVoiceChatter.
inline void FSArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - (Index + Count)) * ElementSize);
        ArrayNum -= Count;
        if (ArrayNum == 0) {
            GMalloc->Free(Data);
            Data = 0;
        } else {
            Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, FSArray_Tag);
        }
    }
}

// The voice capture and mixing object. Its functions are in versus_ds_audio_voice.cpp and
// versus_ds_audio_voice_link.cpp.
class FVoiceChat {
public:
    void Start();                       // RVA 0x2098a0
    INT OpenChannel(_WORD ChatterId);   // RVA 0x2094c0
    INT CloseChannel(_WORD ChatterId);  // RVA 0x2095b0

    BYTE unk_0[0xa08];
    BYTE DeviceFlags;                   // +0xa08
};

// Hardcoded names, from versus_hardcoded_names.inl.
const EName NAME_ServerChangeVoiceChatter = (EName)4016;
const EName NAME_ServerGetVoiceChatters = (EName)4019;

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

// UUNIAudioSubsystem::MuteVoiceChatter
void UUNIAudioSubsystem::MuteVoiceChatter(BYTE Id, UBOOL bMute)
{
    Device.MuteVoiceChatter(Id, bMute);
}

// UUNIAudioSubsystem::OpenOwnVoice
void UUNIAudioSubsystem::OpenOwnVoice(UBOOL bOpen)
{
    Device.OpenOwnVoice(bOpen);
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Voice(UUNIAudioSubsystem *Audio, BYTE Id, UBOOL bOn)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::ChangeVoiceChatter(Id, bOn);
    Audio->UUNIAudioSubsystem::EnterVoiceChat();
    Audio->UUNIAudioSubsystem::MuteVoiceChatter(Id, bOn);
    Audio->UUNIAudioSubsystem::OpenOwnVoice(bOn);
    Audio->UUNIAudioSubsystem::ChangeVoiceChatter(Id, !bOn);
    Audio->UUNIAudioSubsystem::EnterVoiceChat();
    Audio->UUNIAudioSubsystem::MuteVoiceChatter(Id, !bOn);
    Audio->UUNIAudioSubsystem::OpenOwnVoice(!bOn);
}
