// net_connection.h -- Engine.NetConnection, one end of a network game
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// SendVoice, UpdateMuteSlot, UpdateCipher, GetCipher.
#ifndef VERSUS_NET_NET_CONNECTION_H
#define VERSUS_NET_NET_CONNECTION_H

#include "../service/blowfish.h"
#include "../engine/url.h"
#include "../engine/player.h"
#include "bunch.h"
#include "../core/string_no_init.h"

class AActor;
class UChannel;
class UNetDriver;
class UPackageMap;

enum {
    MAX_CHANNELS = 511,
    MAX_PACKETID = 16384,
    MAX_CHSEQUENCE = 1024,
    LAG_PACKETS = 256,                  // the name is invented
    MAX_PLAYERS = 8,                    // the name is invented
    MAX_VOICE_DATA = 512                // the name is invented
};

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open, USOCK_Timeout };
enum EChannelType { CHTYPE_None, CHTYPE_Control, CHTYPE_Actor, CHTYPE_File, CHTYPE_MAX = 8 };

// The numbers of packets and bunches wrap. The difference is at most half the range either way.
inline INT BestSignedDifference(INT Value, INT Reference, INT Max)
{
    return ((Value - Reference + Max / 2) & (Max - 1)) - Max / 2;
}
inline INT MakeRelative(INT Value, INT Reference, INT Max)
{
    return Reference + BestSignedDifference(Value, Reference, Max);
}

#pragma pack(push, 4)

// 0x49e0 bytes. The virtual functions are in the order of the table at 0x10c038b8.
class UNetConnection : public UPlayer {
public:
    UNetConnection();
    UNetConnection(UNetDriver *InDriver, const FURL &InURL);
    virtual ~UNetConnection();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    virtual void ReadInput(FLOAT DeltaSeconds) {}
    virtual FString LowLevelGetRemoteAddress() = 0;
    virtual void LowLevelSend(void *Data, INT Count) = 0;
    virtual void InitOut();
    virtual void SendAck(INT PacketId, UBOOL FirstTime);
    virtual void FlushNet();
    virtual void Tick();
    virtual void HandleClientPlayer(APlayerController *PC);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UChannel *CreateChannel(EChannelType ChType, UBOOL bOpenedLocally, INT ChIndex = -1);
    void SendPackageMap();              // the name is invented
    void ReceivedRawPacket(void *Data, INT Count);
    void ReceivedPacket(FBitReader &Reader);
    void ReceivedNak(INT NakPacketId);
    void PreSend(INT SizeBits);
    void PurgeAcks();
    INT SendRawBunch(FOutBunch &Bunch, UBOOL InAllowMerge);
    UBOOL IsNetReady(UBOOL Saturate);
    void UpdateNetSpeed();              // the name is invented
    INT SendVoice(const void *Data, INT Count);
    void UpdateMuteSlot(APlayerController *Recipient, UBOOL bMute);
    // The connection changes between two ciphers; these two names are invented.
    void UpdateCipher();
    FBlowfish *GetCipher(BYTE Key);

    UNetDriver *Driver;                 // 0x68
    EConnectionState State;
    FURL URL;                           // 0x70
    UPackageMap *PackageMap;            // 0xb4
    INT UnAckBunches;                   // 0xb8, reliable bunches still to be acknowledged. Invented
    INT ProtocolVersion;
    INT MaxPacket;                      // 0xc0, in bits
    INT PacketOverhead;
    UBOOL InternalAck;
    INT Challenge;
    INT NegotiatedVer;                  // 0xd0
    INT UserFlags;
    FStringNoInit RequestURL;           // 0xd8
    DOUBLE LastReceiveTime;             // 0xe4
    DOUBLE LastSendTime;
    DOUBLE LastTickTime;
    DOUBLE LastRepTime;
    FBitWriterMark LastStart;           // 0x104
    FBitWriterMark LastEnd;
    UBOOL AllowMerge;                   // 0x114
    UBOOL TimeSensitive;
    FOutBunch *LastOutBunch;
    FOutBunch LastOut;                  // 0x120

    // Rates of the last period, then what the current one adds up.
    DOUBLE StatUpdateTime;              // 0x194
    FLOAT StatPeriod;
    FLOAT InRate;                       // 0x1a0
    FLOAT OutRate;
    FLOAT InPackets;
    FLOAT OutPackets;
    FLOAT InBunches;                    // 0x1b0
    FLOAT OutBunches;
    FLOAT InLoss;
    FLOAT OutLoss;
    FLOAT InOrder;                      // 0x1c0
    FLOAT OutOrder;
    FLOAT InVoiceRate;                  // the name is invented
    FLOAT OutVoiceRate;                 // the name is invented
    FLOAT BestLag;                      // 0x1d0
    FLOAT AvgLag;
    FLOAT LagAcc;
    FLOAT BestLagAcc;
    INT InLossAcc;                      // 0x1e0
    INT OutLossAcc;
    INT InPktAcc;
    INT OutPktAcc;
    INT InBunAcc;                       // 0x1f0
    INT OutBunAcc;
    INT InByteAcc;
    INT OutByteAcc;
    INT InOrdAcc;                       // 0x200
    INT OutOrdAcc;
    INT InVoiceAcc;                     // the name is invented
    INT OutVoiceAcc;                    // the name is invented
    INT LagCount;                       // 0x210
    INT BadTicks;                       // the name is invented
    DOUBLE LastTime;                    // 0x218
    DOUBLE FrameTime;
    DOUBLE CumulativeTime;
    DOUBLE AverageFrameTime;
    INT CountedFrames;                  // 0x238

    FBitWriter Out;                     // 0x23c
    FBitWriter SendBunchHeader;         // 0x28c
    DOUBLE OutLagTime[LAG_PACKETS];     // 0x2dc
    INT OutLagPacketId[LAG_PACKETS];    // 0xadc
    INT InPacketId;                     // 0xedc
    INT OutPacketId;
    INT OutAckPacketId;
    INT ClosedReason;
    INT unk_eec;
    UChannel *Channels[MAX_CHANNELS];   // 0xef0
    INT OutReliable[MAX_CHANNELS];      // 0x16ec
    INT InReliable[MAX_CHANNELS];       // 0x1ee8
    TArray<INT> QueuedAcks;             // 0x26e4
    TArray<INT> ResendAcks;
    TArray<UChannel *> OpenChannels;
    TArray<AActor *> SentTemporaries;   // 0x2708

    FBlowfish Ciphers[2];               // 0x2714
    BYTE CipherKeys[2];                 // 0x47a4, the name is invented
    INT CipherCountdown;                // 0x47a8, the name is invented
    INT CurrentCipher;                  // the name is invented
    UBOOL bJoined;                      // 0x47b0, the name is invented
    INT GameStates;                     // the name is invented
    INT CriticalObjects;                // the name is invented
    INT VoiceCount;                     // 0x47bc, the name is invented
    BYTE VoiceData[MAX_VOICE_DATA];     // 0x47c0, the name is invented
    APlayerController *VoiceRecipients[MAX_PLAYERS];    // 0x49c0, the name is invented
};

#pragma pack(pop)

#endif // VERSUS_NET_NET_CONNECTION_H
