// versus_net_driver_voice_relay.cpp -- UNetDriver: passing voice data on to its listeners
//
// Class names come from the class registrations and the script packages. The names of the voice
// members are invented.
#include "versus_core_objects.h"

#define VOICE_RECIPIENTS 8

#define NAME_VoiceEvent ((EName)0xf27)      // runs on the speaking player; its text is not known

class UFunction;
class ULevel;

void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

// An object as its script events see it.
class UScriptObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    UFunction *FindFunctionChecked(FName Name, UBOOL Global = 0);
};

// Engine.Viewport: the player at this machine.
class UViewport : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.PlayerController
class APlayerController : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventVoice()
    {
        UScriptObject *Object = (UScriptObject *)this;
        Object->ProcessEvent(Object->FindFunctionChecked(NAME_VoiceEvent), 0);
    }

    ULevel *GetLevel() const { return XLevel; }

    BYTE     unk_28[0x1a4 - 0x28];
    ULevel  *XLevel;                        // +0x1a4
    BYTE     unk_1a8[0x4a4 - 0x1a8];
    UObject *Player;                        // +0x4a4
};

class ULevel : public UObject {
public:
    BYTE              unk_28[0x6c - 0x28];
    TArray<UObject *> Controllers;          // +0x6c, name inferred
};

class UNetConnection : public UObject {
public:
    INT SendVoice(const void *Src, INT Count);

    BYTE               unk_28[0x30 - 0x28];
    APlayerController *Actor;               // +0x30
    BYTE               unk_34[0x1cc - 0x34];
    FLOAT              VoiceBytes;          // +0x1cc
    BYTE               unk_1d0[0x47bc - 0x1d0];
    INT                VoiceCount;          // +0x47bc
    BYTE               Voice[0x200];        // +0x47c0
    APlayerController *VoiceRecipients[VOICE_RECIPIENTS];   // +0x49c0
};

class UNetDriver : public UObject {
public:
    INT RelayVoice(const void *Src, INT Count, UNetConnection *Sender);

    BYTE                     unk_28[0x2c - 0x28];
    TArray<UNetConnection *> ClientConnections;             // +0x2c
    UNetConnection          *ServerConnection;              // +0x38
    BYTE                     unk_3c[0x4fc - 0x3c];
    APlayerController       *VoiceRecipients[VOICE_RECIPIENTS];     // +0x4fc
};

// UNetDriver::RelayVoice: tells the script of the speaking player, then queues the data on the
// connection of every player who listens to the sender. Without a sender the voice comes from the
// player at this machine. Returns the room that is left on the last connection.
INT UNetDriver::RelayVoice(const void *Src, INT Count, UNetConnection *Sender)
{
    APlayerController *Speaker = 0;
    if (Sender) {
        Speaker = Sender->Actor;
    } else if (ClientConnections.Num() > 0 && ClientConnections(0)->Actor) {
        for (INT i = 0; i < ClientConnections(0)->Actor->GetLevel()->Controllers.Num(); i++) {
            Speaker = Cast<APlayerController>(
                ClientConnections(0)->Actor->GetLevel()->Controllers(i));
            if (Cast<UViewport>(Speaker->Player))
                break;
        }
    }
    if (Speaker)
        Speaker->eventVoice();

    INT Room = 0;
    for (INT i = 0; i < VOICE_RECIPIENTS; i++) {
        APlayerController *Recipient = Sender ? Sender->VoiceRecipients[i] : VoiceRecipients[i];
        for (INT j = 0; j < ClientConnections.Num(); j++) {
            UNetConnection *Connection = ClientConnections(j);
            if (Connection->Actor && Recipient == Connection->Actor)
                Room = Connection->SendVoice(Src, Count);
        }
    }
    return Room;
}

// The function of the unit at 0x10ea50.
__declspec(noinline) INT UNetConnection::SendVoice(const void *Src, INT Count)
{
    if (Count <= 255 && 0x200 - VoiceCount >= Count + 1) {
        BYTE *Dest = &Voice[VoiceCount];
        *Dest = (BYTE)Count;
        appMemcpy(Dest + 1, Src, Count);
        VoiceCount += Count + 1;
        VoiceBytes += Count;
    }
    return 0x200 - VoiceCount;
}

// Scaffolding for the link, not part of the unit.
INT Driver_RelayVoice(UNetDriver *Driver, const void *Src, INT Count)
{
    if (Driver->ServerConnection)
        return Driver->ServerConnection->SendVoice(Src, Count);
    return Driver->RelayVoice(Src, Count, 0) + Driver->RelayVoice(Src, 1, Driver->ServerConnection);
}
