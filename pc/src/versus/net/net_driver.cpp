// net_driver.cpp -- UNetDriver: the connections of this machine, their pace and what the players say
#include "../object/objects.h"
#include "../actor/controller.h"
#include "channels.h"
#include "net_driver.h"
#include "../core/core_globals.h"
#include "../core/memory_operators.h"
#include "../core/misc.h"
#include "../core/name.h"
#include "../engine/url.h"
#include "../object/object_destroy.h"
#include "../object/subsystem_construct.h"

#define UNLIMITED_RATE 999999
#define VOICE_BUFFER_SIZE 1000

double appSeconds();

// How long the voice data waits for more before it is dropped.
extern double VoiceTimeout;     // name invented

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

inline void APlayerController::eventPlayerIsChatting()
{
    UScriptObject *Object = (UScriptObject *)this;
    Object->ProcessEvent(Object->FindFunctionChecked(NAME_PlayerIsChatting), 0);
}

class ULevel : public UObject {
public:
    BYTE              unk_28[0x6c - 0x28];
    TArray<UObject *> Controllers;          // +0x6c, name inferred
};

FArchive &operator<<(FArchive &Ar, TArray<UObject *> &Objects);

// TArray<AActor *>::RemoveItem, out of line here
template<> __declspec(noinline) INT TArray<AActor *>::RemoveItem(AActor *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            FArray::Remove(Index--, 1, sizeof(AActor *));
    return OriginalNum - ArrayNum;
}

// UNetDriver::~UNetDriver
UNetDriver::~UNetDriver()
{
    ConditionalDestroy();
}

// UNetDriver::TickFlush: every connection sends what it holds.
void UNetDriver::TickFlush()
{
    if (ServerConnection)
        ServerConnection->Tick();
    for (INT i = 0; i < ClientConnections.Num(); i++)
        ClientConnections(i)->Tick();
}

// UNetDriver::InitConnect
UBOOL UNetDriver::InitConnect(FNetworkNotify *InNotify, FURL &ConnectURL, FString &Error)
{
    Notify = InNotify;
    bLan = ConnectURL.HasOption(L"LAN");
    return 1;
}

// UNetDriver::InitListen
UBOOL UNetDriver::InitListen(FNetworkNotify *InNotify, FURL &ListenURL, FString &Error)
{
    Notify = InNotify;
    bLan = ListenURL.HasOption(L"LAN");
    return 1;
}

// UNetDriver::TickDispatch: lets the time pass, takes what the line has carried off the bytes that
// wait and drops the connections that are closed or have timed out.
void UNetDriver::TickDispatch(FLOAT DeltaTime)
{
    Time += DeltaTime;
    unk_84 = 0;
    unk_80 = 0;
    FLOAT DeltaBytes = (ServerConnection ? (FLOAT)ServerConnection->CurrentNetSpeed
                                         : (FLOAT)ClientRate) * DeltaTime;
    QueuedBytes -= (INT)DeltaBytes;
    FLOAT AllowedLag = DeltaBytes + DeltaBytes;
    if (QueuedBytes < -AllowedLag)
        QueuedBytes = (INT)-AllowedLag;
    if (!ServerConnection) {
        for (INT i = ClientConnections.Num() - 1; i >= 0; i--) {
            UNetConnection *Connection = ClientConnections(i);
            if (Connection->State == USOCK_Closed || Connection->State == USOCK_Timeout)
                delete Connection;
        }
    }
}

// UNetDriver::ResetConnectionPing: every connection starts over with an unlimited rate and no
// measured round trips.
void UNetDriver::ResetConnectionPing()
{
    PingResetTime = appSeconds();
    if (ClientConnections.Num()) {
        ClientRate = UNLIMITED_RATE;
        for (INT i = 0; i < ClientConnections.Num(); i++) {
            ClientConnections(i)->LagAcc = 0;
            ClientConnections(i)->LagCount = 0;
            ClientConnections(i)->AvgLag = 0;
            ClientConnections(i)->BestLag = 0.f;
            ClientConnections(i)->UpdateNetSpeed();
        }
    } else if (ServerConnection) {
        ServerConnection->CurrentNetSpeed = UNLIMITED_RATE;
        ServerConnection->LagAcc = 0;
        ServerConnection->LagCount = 0;
        ServerConnection->AvgLag = 0;
        ServerConnection->BestLag = 0.f;
        ServerConnection->UpdateNetSpeed();
    }
}

// UNetDriver::Serialize
void UNetDriver::Serialize(FArchive &Ar)
{
    USubsystem::Serialize(Ar);
    Ar << *(TArray<UObject *> *)&ClientConnections << *(UObject **)&ServerConnection
       << *(UObject **)&MasterMap << *(UObject **)&RoleProperty << *(UObject **)&RemoteRoleProperty;
}

// UNetDriver::Destroy
void UNetDriver::Destroy()
{
    delete ServerConnection;
    while (ClientConnections.Num())
        delete ClientConnections(0);
    LowLevelDestroy();
    delete (UObject *)MasterMap;
    USubsystem::Destroy();
}

// UNetDriver::NotifyActorDestroyed: closes the channel of the actor on every client's connection.
// The actor remembers the channels it has on up to four connections; those of a temporary actor
// are looked for among the open ones.
void UNetDriver::NotifyActorDestroyed(AActor *ThisActor)
{
    for (INT i = ClientConnections.Num() - 1; i >= 0; i--) {
        UNetConnection *Connection = ClientConnections(i);
        if (ThisActor->bNetTemporary)
            Connection->SentTemporaries.RemoveItem(ThisActor);
        UActorChannel *Channel = 0;
        if (!ThisActor->bMustInitNetChannels) {
            for (INT j = 0; j < 4; j++) {
                if (ThisActor->ActorNetChannels[j].ActorConnection == Connection) {
                    Channel = ThisActor->ActorNetChannels[j].NetChannel;
                    break;
                }
            }
        }
        if (Channel)
            Channel->Close();
        else if (ThisActor->bNetTemporary) {
            for (INT j = Connection->OpenChannels.Num() - 1; j >= 0; j--) {
                UActorChannel *Open = (UActorChannel *)Connection->OpenChannels(j);
                if (Open->Actor == ThisActor)
                    Open->Close();
            }
        }
    }
}

// UNetDriver::UpdateMuteSlot: takes a player off the list of those who hear the player at this
// machine, or puts him on it.
__declspec(noinline) void UNetDriver::UpdateMuteSlot(APlayerController *Recipient, UBOOL bMute)
{
    if (bMute) {
        for (INT i = 0; i < MAX_PLAYERS; i++)
            if (VoiceRecipients[i] == Recipient)
                VoiceRecipients[i] = 0;
    } else {
        INT i;
        for (i = 0; i < MAX_PLAYERS; i++)
            if (VoiceRecipients[i] == Recipient)
                break;
        if (i == MAX_PLAYERS) {
            for (i = 0; i < MAX_PLAYERS; i++)
                if (VoiceRecipients[i] == 0) {
                    VoiceRecipients[i] = Recipient;
                    break;
                }
        }
    }
}

// UNetDriver::MuteMeForVoiceChatter: whether a player hears Chatter. The connection of the chatter
// notes it. The driver does when the chatter plays at this machine.
void UNetDriver::MuteMeForVoiceChatter(APlayerController *Me, UObject *Chatter, UBOOL bMute)
{
    for (INT i = 0; i < ClientConnections.Num(); i++) {
        UNetConnection *Connection = ClientConnections(i);
        if (Connection->Actor == Chatter)
            Connection->UpdateMuteSlot(Me, bMute);
    }
    if (Cast<APlayerController>(Chatter)->IsLocalPlayerController())
        UpdateMuteSlot(Me, bMute);
}

// UNetDriver::IsVoiceRecipientMuted: whether what Chatter says is kept from the recipient.
UBOOL UNetDriver::IsVoiceRecipientMuted(UObject *Chatter, APlayerController *Recipient)
{
    for (INT i = 0; i < ClientConnections.Num(); i++) {
        UNetConnection *Connection = ClientConnections(i);
        if (Connection->Actor == Chatter)
            for (INT j = 0; j < MAX_PLAYERS; j++)
                if (Connection->VoiceRecipients[j] == Recipient)
                    return 0;
    }
    if (Cast<APlayerController>(Chatter)->IsLocalPlayerController())
        for (INT j = 0; j < MAX_PLAYERS; j++)
            if (VoiceRecipients[j] == Recipient)
                return 0;
    return 1;
}

// UNetDriver::RelayVoice: tells the script of the speaking player, then queues the data on the
// connection of every player who listens to the sender. Without a sender the voice comes from the
// player at this machine. Returns the room that is left on the last connection.
INT UNetDriver::RelayVoice(const void *Data, INT Count, UNetConnection *From)
{
    APlayerController *Speaker = 0;
    if (From) {
        Speaker = From->Actor;
    } else if (ClientConnections.Num() > 0 && ClientConnections(0)->Actor) {
        for (INT i = 0; i < ClientConnections(0)->Actor->GetLevel()->Controllers.Num(); i++) {
            Speaker = Cast<APlayerController>(
                ClientConnections(0)->Actor->GetLevel()->Controllers(i));
            if (Cast<UViewport>((UObject *)Speaker->Player))
                break;
        }
    }
    if (Speaker)
        Speaker->eventPlayerIsChatting();

    INT Room = 0;
    for (INT i = 0; i < MAX_PLAYERS; i++) {
        APlayerController *Recipient = From ? From->VoiceRecipients[i] : VoiceRecipients[i];
        for (INT j = 0; j < ClientConnections.Num(); j++) {
            UNetConnection *Connection = ClientConnections(j);
            if (Connection->Actor && Recipient == Connection->Actor)
                Room = Connection->SendVoice(Data, Count);
        }
    }
    return Room;
}

// UNetDriver::ReadVoice: takes voice data out of the ring. Without a destination the ring is
// emptied.
UBOOL UNetDriver::ReadVoice(BYTE *Data, INT Count)
{
    if (Data) {
        if (VoiceCount >= Count) {
            if (VOICE_BUFFER_SIZE - VoiceHead >= Count) {
                appMemcpy(Data, &VoiceBuffer[VoiceHead], Count);
                VoiceHead = (DWORD)(VoiceHead + Count) % VOICE_BUFFER_SIZE;
                VoiceCount -= Count;
            } else {
                INT FirstPart = VOICE_BUFFER_SIZE - VoiceHead;
                appMemcpy(Data, &VoiceBuffer[VoiceHead], FirstPart);
                appMemcpy(Data + FirstPart, VoiceBuffer, Count - FirstPart);
                VoiceHead = Count - FirstPart;
                VoiceCount -= Count;
            }
            if (VoiceCount == 0)
                VoiceHead = 0;
            return 1;
        }
    } else {
        VoiceCount = 0;
        VoiceHead = 0;
    }
    return 0;
}

// UNetDriver::WriteVoice: appends voice data to the ring unless it is full. What nobody has added to
// for a while is dropped first.
void UNetDriver::WriteVoice(const BYTE *Data, DWORD Count)
{
    double Now = appSeconds();
    if (Now - LastVoiceTime > VoiceTimeout) {
        VoiceCount = 0;
        VoiceHead = 0;
    }
    LastVoiceTime = Now;
    if (VOICE_BUFFER_SIZE - VoiceCount < Count)
        return;
    DWORD Tail = (DWORD)(VoiceHead + VoiceCount) % VOICE_BUFFER_SIZE;
    INT Room = VOICE_BUFFER_SIZE - Tail;
    if (Room >= (INT)Count) {
        appMemcpy(&VoiceBuffer[Tail], Data, Count);
    } else {
        appMemcpy(&VoiceBuffer[Tail], Data, Room);
        appMemcpy(VoiceBuffer, Data + Room, Count - Room);
    }
    VoiceCount += Count;
}

// The link reads the functions below as context. Other sources record them.
__declspec(noinline) void UNetConnection::UpdateMuteSlot(APlayerController *Player, UBOOL bMute)
{
    if (bMute) {
        for (INT i = 0; i < MAX_PLAYERS; i++)
            if (VoiceRecipients[i] == Player)
                VoiceRecipients[i] = 0;
    } else {
        INT i;
        for (i = 0; i < MAX_PLAYERS; i++)
            if (VoiceRecipients[i] == Player)
                break;
        if (i == MAX_PLAYERS) {
            for (i = 0; i < MAX_PLAYERS; i++)
                if (VoiceRecipients[i] == 0) {
                    VoiceRecipients[i] = Player;
                    break;
                }
        }
    }
}

// UNetConnection::SendVoice queues voice data with its length in front. Returns the room left.
__declspec(noinline) INT UNetConnection::SendVoice(const void *Data, INT Count)
{
    if (Count <= 255 && (INT)sizeof(VoiceData) - VoiceCount >= Count + 1) {
        BYTE *Dest = &VoiceData[VoiceCount];
        *Dest = (BYTE)Count;
        appMemcpy(Dest + 1, Data, Count);
        VoiceCount += Count + 1;
        OutVoiceRate += Count;
    }
    return (INT)sizeof(VoiceData) - VoiceCount;
}

// Scaffolding for the link, not part of the units.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
void Escape(void *);

// The driver of the program is a UTcpNetDriver. This one stands for it.
class ULinkedNetDriver : public UNetDriver {
public:
    virtual void LowLevelDestroy();
    virtual FString LowLevelGetNetworkNumber();
};

void Driver_NetDriver(void *Memory, UNetDriver *Driver, UNetConnection *Connection,
                      APlayerController *Player, BYTE *Data, INT Count)
{
    ::new((EInternal *)Memory) ULinkedNetDriver;
    Driver->ResetConnectionPing();
    Connection->SentTemporaries.RemoveItem(*(AActor **)Data);
    Escape((void *)Connection->SendVoice(Data, Count));
    Driver->UpdateMuteSlot(Player, Count);
    Driver->MuteMeForVoiceChatter(Player, Player, Count);
    Escape((void *)Driver->IsVoiceRecipientMuted(Player, Player));
    Escape((void *)Driver->RelayVoice(Data, Count, 0));
    Escape((void *)Driver->RelayVoice(Data, 1, Connection));
    Escape((void *)Driver->ReadVoice(Data, Count));
    Escape((void *)Driver->ReadVoice(0, Count + 1));
    Driver->WriteVoice(Data, Count);
    Driver->WriteVoice(Data + 1, Count + 1);
}
