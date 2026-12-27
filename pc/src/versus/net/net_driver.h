// net_driver.h -- Engine.NetDriver, all connections of this machine over one protocol
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// UpdateMuteSlot, IsVoiceRecipientMuted.
#ifndef VERSUS_NET_NET_DRIVER_H
#define VERSUS_NET_NET_DRIVER_H

#include "../object/object.h"
#include "../object/subsystem.h"
#include "../core/containers.h"
#include "../core/exec.h"
#include "net_connection.h"

class FNetworkNotify;
class FURL;

#pragma pack(push, 4)

// 0x51c bytes. The virtual functions are in the order of the table at 0x10c04168. The settings are
// the properties that StaticConstructor registers.
class UNetDriver : public USubsystem, public FExec {
public:
    UNetDriver();
    virtual ~UNetDriver();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Tick(FLOAT DeltaTime);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) { return 0; }
    virtual void LowLevelDestroy() = 0;
    virtual FString LowLevelGetNetworkNumber() = 0;
    virtual UBOOL InitConnect(FNetworkNotify *InNotify, FURL &ConnectURL, FString &Error);
    virtual UBOOL InitListen(FNetworkNotify *InNotify, FURL &ListenURL, FString &Error);
    virtual void TickFlush();
    virtual void TickDispatch(FLOAT DeltaTime);
    virtual void NotifyActorDestroyed(AActor *ThisActor);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    void StaticConstructor();

    void ResetConnectionPing();         // the name is invented

    // What the players say. The names RelayVoice, ReadVoice and WriteVoice are invented.
    INT RelayVoice(const void *Data, INT Count, UNetConnection *From);
    UBOOL ReadVoice(BYTE *Data, INT Count);
    void WriteVoice(const BYTE *Data, DWORD Count);
    void UpdateMuteSlot(APlayerController *Recipient, UBOOL bMute);
    void MuteMeForVoiceChatter(APlayerController *Me, UObject *Chatter, UBOOL bMute);
    UBOOL IsVoiceRecipientMuted(UObject *Chatter, APlayerController *Recipient);

    TArray<UNetConnection *> ClientConnections;     // 0x2c
    UNetConnection *ServerConnection;               // 0x38
    FNetworkNotify *Notify;
    UPackageMap *MasterMap;                         // 0x40
    DOUBLE Time;                                    // 0x44
    FLOAT ConnectionTimeout;                        // 0x4c
    FLOAT InitialConnectTimeout;                    // 0x50
    FLOAT KeepAliveTime;
    FLOAT RelevantTimeout;
    FLOAT SpawnPrioritySeconds;
    FLOAT ServerTravelPause;                        // 0x60
    INT MaxClientRate;
    INT NetServerMaxTickRate;
    INT LanServerMaxTickRate;
    UBOOL AllowDownloads;                           // 0x70
    INT unk_74;
    UProperty *RoleProperty;                        // 0x78
    UProperty *RemoteRoleProperty;
    INT unk_80;                                     // cleared by every TickDispatch
    INT unk_84;                                     // likewise
    INT MaxDownloadSize;                            // 0x88
    INT QueuedBytes;
    INT ClientRate;                                 // 0x90, the name is invented
    INT unk_94;
    INT CONFClientNetSpeedStepUp;                   // 0x98
    INT CONFClientInternetMinNetSpeed;
    INT CONFClientInternetMaxNetSpeed;              // 0xa0
    INT CONFClientLanMinNetSpeed;
    INT CONFClientLanMaxNetSpeed;
    FLOAT CONFClientLagToTakeAction;
    FLOAT CONFClientMaxAllowedLag;                  // 0xb0
    INT CONFListenServerNetSpeedStepUp;
    INT CONFListenServerInternetMinNetSpeed;
    INT CONFListenServerInternetMaxNetSpeed;
    INT CONFListenServerLanMinNetSpeed;             // 0xc0
    INT CONFListenServerLanMaxNetSpeed;
    FLOAT CONFListenServerLagToTakeAction;
    FLOAT CONFListenServerMaxAllowedLag;
    INT CONFDedicatedServerNetSpeedStepUp;          // 0xd0
    INT CONFDedicatedServerInternetMinNetSpeed;
    INT CONFDedicatedServerInternetMaxNetSpeed;
    INT CONFDedicatedServerLanMinNetSpeed;
    INT CONFDedicatedServerLanMaxNetSpeed;          // 0xe0
    FLOAT CONFDedicatedServerLagToTakeAction;
    FLOAT CONFDedicatedServerMaxAllowedLag;
    INT unk_ec;
    DOUBLE PingResetTime;                           // 0xf0, the name is invented
    INT maxAcceptableUnAckBunch;                    // 0xf8
    UBOOL bLan;                                     // the name is invented
    INT LanClients;                                 // 0x100, the name is invented

    // A ring of bytes that holds the voice data until the mixer reads it. The names are invented.
    INT VoiceCount;                                 // 0x104
    INT VoiceHead;
    BYTE VoiceBuffer[1000];                         // 0x10c
    DOUBLE LastVoiceTime;                           // 0x4f4
    APlayerController *VoiceRecipients[MAX_PLAYERS];    // 0x4fc
};

#pragma pack(pop)

// Whether the driver may send more on this connection now.
inline UBOOL UNetConnection::IsNetReady(UBOOL Saturate)
{
    if (Saturate)
        Driver->QueuedBytes = -Out.GetNumBytes();
    return Driver->QueuedBytes + Out.GetNumBytes() <= 0;
}

#endif // VERSUS_NET_NET_DRIVER_H
