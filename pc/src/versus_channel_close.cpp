// versus_channel_close.cpp -- closing a network channel
//
// UChannel::Close (0xdfb90) is the first virtual a channel adds to UObject; UActorChannel::Close
// (0xe07c0) overrides it. The bunch, channel and connection offsets come from the code.
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };

class UChannel;

class FArchive {
public:
    virtual ~FArchive();
    BYTE unk_04[0x3c];
};

class FBitWriter : public FArchive {
public:
    BYTE unk_40[0x10];
};

class FOutBunch : public FBitWriter {
public:
    FOutBunch(UChannel *InChannel, UBOOL bInClose);
    ~FOutBunch();

    BYTE unk_50[0x20];
    BYTE bOpen;
    BYTE bClose;
    BYTE bReliable;
    BYTE unk_73;
};

class UNetConnection {
public:
    BYTE unk_00[0x6c];
    INT  State;
};

class AActor;

class UObject {
public:
    virtual ~UObject();
    BYTE unk_04[0x24];
};

class UChannel : public UObject {
public:
    virtual void Close();
    INT SendBunch(FOutBunch *Bunch, UBOOL Merge);

    UNetConnection *Connection;
    INT             ChIndex;
    BYTE            unk_30[0x26];
    _WORD           OpenTemporary : 1;
    _WORD           OpenedLocally : 1;
    _WORD           unk_56 : 3;
    _WORD           Closing : 1;
};

class UActorChannel : public UChannel {
public:
    virtual void Close();

    INT     unk_58;
    AActor *Actor;
};

// UChannel::Close
void UChannel::Close()
{
    if (!Closing && (Connection->State == USOCK_Open || Connection->State == USOCK_Pending)) {
        FOutBunch CloseBunch(this, 1);
        CloseBunch.bReliable = 1;
        SendBunch(&CloseBunch, 0);
    }
}

// UActorChannel::Close
void UActorChannel::Close()
{
    UChannel::Close();
    Actor = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_ChannelClose(UChannel *Channel, UActorChannel *ActorChannel)
{
    Channel->UChannel::Close();
    ActorChannel->UActorChannel::Close();
    Channel->Close();
    ActorChannel->Close();
}
