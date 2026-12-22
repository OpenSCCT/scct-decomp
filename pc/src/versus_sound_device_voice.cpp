// versus_sound_device_voice.cpp -- starting and leaving voice chat on the sound device
#include "versus_uniaudio_subsystem.h"

struct FVoiceSubsystem;

// The voice capture and mixing object. Its functions are in versus_ds_audio_voice.cpp,
// versus_ds_audio_voice_objects.cpp and versus_ds_audio_voice_link.cpp.
class FVoiceChat {
public:
    FVoiceChat(FVoiceSubsystem *InDevice);  // RVA 0x208a40
    ~FVoiceChat();                          // RVA 0x208e80
    void Start();                           // RVA 0x2098a0
    void Stop();                            // RVA 0x209a20

    BYTE unk_0[0xa08];
    BYTE DeviceFlags;                       // +0xa08
    BYTE unk_a09[0x1780 - 0xa09];
};

inline void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete(void *Object) { GMalloc->Free(Object); }

// Hardcoded name, from versus_hardcoded_names.inl.
const EName NAME_ServerChangeVoiceChatter = (EName)4016;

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

// The sound subsystem in use. Slot 49 gives the viewport of the player at this computer; the shared
// header does not declare its result.
class UnkEngine : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual UViewport *GetViewport();
};
extern UnkEngine *GVoiceEngine;

// The voice part of the sound device.
class FSoundDeviceVoice : public FSoundDevice {
public:
    UBOOL CreateVoice();
    void LeaveVoiceChat();
};

// FSoundDevice::CreateVoice: replaces the voice object and starts it.
UBOOL FSoundDeviceVoice::CreateVoice()
{
    delete Voice;
    Voice = 0;
    ChatterId = 0;
    Voice = new FVoiceChat((FVoiceSubsystem *)this);
    Voice->Start();
    return 1;
}

// FSoundDevice::LeaveVoiceChat: tells the server that this player's voices are off, then stops.
void FSoundDeviceVoice::LeaveVoiceChat()
{
    ChatterId = 0;
    for (INT i = 0; i < 4; i++) {
        if (Voice && (Voice->DeviceFlags & (1 << i))) {
            APlayerController *Player = GVoiceEngine->GetViewport()->Actor;
            GVoiceEngine->GetViewport()->Actor->eventServerChangeVoiceChatter(Player, 0);
        }
    }
    Chatters.Empty();
    if (Voice)
        Voice->Stop();
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Voice(FSoundDeviceVoice *A, FSoundDeviceVoice *B)
{
    Escape(&GMalloc);
    A->CreateVoice();
    B->CreateVoice();
    A->LeaveVoiceChat();
    B->LeaveVoiceChat();
}
