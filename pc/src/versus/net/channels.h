// channels.h -- UChannel and the channels of a connection for control text and actors
#ifndef VERSUS_NET_CHANNELS_H
#define VERSUS_NET_CHANNELS_H

#include "../object/object.h"
#include "../core/containers.h"
#include "../core/output_device.h"
#include "net_connection.h"

class ULevel;
class FClassNetCache;

// The packet that last carried a property.
struct FPropertyRetirement {
    INT  InPacketId;
    INT  OutPacketId;
    BYTE Reliable;

    FPropertyRetirement() : InPacketId(-1), OutPacketId(-1) {}
};

// A stream of bunches over a connection. 0x58 bytes. The virtual functions are in the order of the
// table at 0x10c04548.
class UChannel : public UObject {
public:
    UChannel() {}
    virtual ~UChannel();
    virtual void Destroy();
    virtual void Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally);
    virtual void SetClosingFlag();
    virtual void Close();
    virtual void ReceivedBunch(FInBunch &Bunch) = 0;
    virtual void ReceivedNak(INT NakPacketId);
    virtual void Tick();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    static UClass *ChannelClasses[CHTYPE_MAX];      // by channel type
    static UBOOL IsKnownChannelType(INT Type);

    void ReceivedAcks();
    void ReceivedRawBunch(FInBunch &Bunch);
    UBOOL ReceivedSequencedBunch(FInBunch &Bunch);
    INT SendBunch(FOutBunch *Bunch, UBOOL Merge);
    UBOOL IsNetReady(UBOOL Saturate);
    UBOOL RouteDestroy();

    UNetConnection *Connection;                     // 0x28
    INT ChIndex;
    INT OpenPacketId;                               // 0x30
    INT NumInRec;
    INT NumOutRec;
    INT unk_3c;
    FInBunch *InRec;                                // 0x40
    FOutBunch *OutRec;
    INT OutBytes;                                   // 0x48, the name is invented
    FLOAT LastPositionTime;                         // 0x4c, the name is invented
    FLOAT LastRotationTime;                         // the name is invented
    _WORD ChType;                                   // 0x54
    _WORD OpenTemporary : 1;                        // 0x56
    _WORD OpenedLocally : 1;
    _WORD Broken : 1;
    _WORD bTornOff : 1;
    _WORD OpenAcked : 1;
    _WORD Closing : 1;
};

// The first channel, which also takes the lines of text meant for the other side. 0x5c bytes.
class UControlChannel : public UChannel, public FOutputDevice {
public:
    UControlChannel() {}
    virtual ~UControlChannel();
    virtual void Destroy();
    virtual void ReceivedBunch(FInBunch &Bunch);
    virtual void Serialize(const TCHAR *Text, EName Event);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
    void StaticConstructor();
};

#pragma pack(push, 4)

// Replicates one actor. 0xa4 bytes.
class UActorChannel : public UChannel {
public:
    UActorChannel() {}
    virtual ~UActorChannel();
    virtual void Destroy();
    virtual void Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally);
    virtual void SetClosingFlag();
    virtual void Close();
    virtual void ReceivedBunch(FInBunch &Bunch);
    virtual void ReceivedNak(INT NakPacketId);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
    void StaticConstructor();

    void ReplicateActor();
    void SetChannelActor(AActor *InActor);

    ULevel *Level;                                  // 0x58
    AActor *Actor;
    FClassNetCache *ActorClassCache;                // 0x60
    DOUBLE RelevantTime;                            // 0x64
    DOUBLE LastUpdateTime;
    DOUBLE LastFullUpdateTime;
    BYTE bSpawnAcked;                               // 0x7c
    BYTE bActorDirty;                               // set by a lost packet, the name is invented
    BYTE bActorMustStayDirty;                       // set while the list of properties is made
    BYTE bResendInitial;                            // the name is invented
    TArray<INT> Dirty;                              // 0x80
    TArray<BYTE> Recent;                            // 0x8c
    TArray<FPropertyRetirement> Retirement;         // 0x98
};

#pragma pack(pop)

#endif // VERSUS_NET_CHANNELS_H
