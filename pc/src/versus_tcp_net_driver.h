// versus_tcp_net_driver.h -- IpDrv.TcpNetDriver and the connections it reads packets for
//
// Offsets come from the retail code at 0x180b80 and 0x180640. Class names come from the retail
// class registrations; the other names are ours.
#ifndef VERSUS_TCP_NET_DRIVER_H
#define VERSUS_TCP_NET_DRIVER_H

#include "versus_build.h"
#include "versus_malloc.h"

typedef double DOUBLE;
typedef unsigned int SOCKET;

class UClass;
class FOutputDevice;
extern FOutputDevice *GError;

double appSeconds();

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Realloc(const TCHAR *Tag)
    {
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * sizeof(T), Tag);
        else
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
    }
    INT Add(INT Count = 1)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            Realloc(L"FArray::Add");
        }
        return Index;
    }
    void Empty(INT Slack)
    {
        ArrayNum = 0;
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            Realloc(L"FArray::Empty");
        }
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void AddItem(const T &Item)
    {
        INT Index = Add();
        ((T *)Data)[Index] = Item;
    }
};

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *Text);
    ~FString() { Empty(); }
    FString &operator=(const FString &Other);
};

enum EName { NAME_None = 0, NAME_Unnamed_f27 = 0xf27 };

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
};

struct in_addr {
    DWORD s_addr;
};

struct sockaddr_in {
    short   sin_family;
    _WORD   sin_port;
    in_addr sin_addr;
    char    sin_zero[8];

    UBOOL operator==(const sockaddr_in &Other) const
    {
        return sin_addr.s_addr == Other.sin_addr.s_addr && sin_port == Other.sin_port
            && sin_family == Other.sin_family;
    }
};

struct sockaddr;

enum { SOCKET_ERROR = -1, WSAEWOULDBLOCK = 10035, WSAECONNRESET = 10054 };

extern "C" {
int __stdcall recvfrom(SOCKET Socket, char *Buffer, int Length, int Flags, sockaddr *From,
                       int *FromLen);
unsigned short __stdcall ntohs(unsigned short Value);
__declspec(dllimport) int __stdcall WSAGetLastError();
}

FString AddressText(in_addr Addr, INT Port = 0);
extern SOCKET GSpareSockets[];
extern INT GSocketState_10c74730;       // cleared when the socket fails; name invented

class UStruct;
class UFunction;

struct FFieldHash {
    void *Entries;
    INT   HashCount;
};

struct FStateFrame {
    BYTE     unk_0[0x18];
    UStruct *StateNode;
};

enum { CLASS_IsAUFunction = 0x80000 };

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);

    BYTE         unk_4[0xc - 0x4];
    FStateFrame *StateFrame;
    BYTE         unk_10[0x24 - 0x10];
    UClass      *Class;

    UFunction *FindFunction(FName InName, UBOOL bGlobal = 0);
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
        DWORD SetFlags, UObject *Template, FOutputDevice *Error, UObject *Ptr,
        UObject *SubobjectRoot);
};

extern UObject *GObjTransientPkg;

class UStruct : public UObject {
public:
    BYTE       unk_28[0x80 - 0x28];
    FFieldHash FieldHash;
};

class UClass : public UStruct {
public:
    DWORD ClassFlags;
};

extern UBOOL GScriptFunctionLookupEnabled;
UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

inline UFunction *UObject::FindFunction(FName InName, UBOOL bGlobal)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    UObject *Found = 0;
    if (StateFrame && StateFrame->StateNode && !bGlobal)
        Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash, InName);
    if (!Found)
        Found = FindFieldInHash(Class, &Class->FieldHash, InName);
    return Found && (Found->Class->ClassFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

class FURL {
public:
    FString Protocol;
    FString Host;
    INT     Port;                   // +0x18
    FString Map;                    // +0x1c
    TArray<FString> Op;             // +0x28
    FString Portal;                 // +0x34
    UBOOL   Valid;                  // +0x40

    static FString DefaultProtocol;
    static FString DefaultHost;
    static INT     DefaultPort;
    static FString DefaultMap;
    static FString DefaultPortal;

    FURL(const TCHAR *Filename = 0);
    ~FURL();
};

// The schedule of one key: 18 words, then four tables of 256.
struct UnnamedSlot_1048 {
    DWORD unk_0[0x412];
};

// Prepares a slot for a key.
void LoadSlot(UnnamedSlot_1048 *Slot, const void *Key, INT KeyLength);
// Decrypts a packet in place; name invented.
void DecryptPacket(BYTE *Data, INT Count, UnnamedSlot_1048 *Slot);
extern TArray<const BYTE *> GEncryptionKeySources;

// One of the eight objects that hear a connection's voice data.
class UVoiceListener : public UObject {
public:
    virtual void VirtualSlot5();  virtual void VirtualSlot6();  virtual void VirtualSlot7();
    virtual void VirtualSlot8();  virtual void VirtualSlot9();  virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22();
    virtual void VirtualSlot23(); virtual void VirtualSlot24(); virtual void VirtualSlot25();
    virtual void VirtualSlot26(); virtual void VirtualSlot27(); virtual void VirtualSlot28();
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual void VirtualSlot35(); virtual void VirtualSlot36(); virtual void VirtualSlot37();
    virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43();
    virtual void VirtualSlot44(); virtual void VirtualSlot45(); virtual void VirtualSlot46();
    virtual void VirtualSlot47(); virtual void VirtualSlot48(); virtual void VirtualSlot49();
    virtual void VirtualSlot50(); virtual void VirtualSlot51(); virtual void VirtualSlot52();
    virtual void VirtualSlot53(); virtual void VirtualSlot54(); virtual void VirtualSlot55();
    virtual void VirtualSlot56(); virtual void VirtualSlot57(); virtual void VirtualSlot58();
    virtual void VirtualSlot59(); virtual void VirtualSlot60(); virtual void VirtualSlot61();
    virtual void VirtualSlot62(); virtual void VirtualSlot63(); virtual void VirtualSlot64();
    virtual void VirtualSlot65(); virtual void VirtualSlot66(); virtual void VirtualSlot67();
    virtual void VirtualSlot68(); virtual void VirtualSlot69(); virtual void VirtualSlot70();
    virtual void VirtualSlot71(); virtual void VirtualSlot72(); virtual void VirtualSlot73();
    virtual void VirtualSlot74(); virtual void VirtualSlot75(); virtual void VirtualSlot76();
    virtual void VirtualSlot77(); virtual void VirtualSlot78(); virtual void VirtualSlot79();
    virtual UBOOL VirtualSlot80();
};

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };

class UNetDriver;

#pragma pack(push, 4)
class UNetConnection : public UObject {
public:
    BYTE             unk_28[0x30 - 0x28];
    UObject         *Actor;             // +0x30
    BYTE             unk_34[0x6c - 0x34];
    EConnectionState State;             // +0x6c
    FURL             URL;               // +0x70
    BYTE             unk_b4[0x208 - 0xb4];
    INT              NumBytes;          // +0x208
    BYTE             unk_20c[0x2714 - 0x20c];
    UnnamedSlot_1048 KeySlots[2];       // +0x2714
    BYTE             Keys[2];           // +0x47a4
    BYTE             unk_47a6[0x47ac - 0x47a6];
    INT              CurrentKey;        // +0x47ac
    BYTE             unk_47b0[0x49c0 - 0x47b0];
    UVoiceListener  *Listeners[8];      // +0x49c0

    void ReceivedRawPacket(void *Data, INT Count);
};

class UTcpipConnection : public UNetConnection {
public:
    sockaddr_in         RemoteAddr;     // +0x49e0
    SOCKET              Socket;         // +0x49f0
    UBOOL               OpenedLocally;  // +0x49f4
    class FResolveInfo *ResolveInfo;    // +0x49f8
    double              OpenTime;       // +0x49fc

    UTcpipConnection(SOCKET InSocket, UNetDriver *InDriver, sockaddr_in InRemoteAddr,
        EConnectionState InState, UBOOL InOpenedLocally, const FURL &InURL);
    void *operator new(unsigned int, UObject *Outer, FName Name = NAME_None, DWORD SetFlags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, Outer, Name, SetFlags, 0, GError, 0, 0);
    }
    void operator delete(void *) {}

    static UClass PrivateStaticClass;
};
#pragma pack(pop)

// What the driver asks and tells its owner.
class FNetworkNotify {
public:
    virtual INT NotifyAcceptingConnection() = 0;
    virtual void NotifyAcceptedConnection(UNetConnection *Connection) = 0;
};
enum { ACCEPTC_Accept = 1 };

// The class the ring buffer of received voice data is a member of.
class UnnamedNetOwner {
public:
    void Write(const BYTE *Source, DWORD Size);
};

struct FUbiHolePacket;

class FUbiClient {
public:
    void PacketReceived(const FUbiHolePacket *Packet, INT Size, UNetConnection *Connection,
        const sockaddr_in *Sender);
};

struct UGameServiceSubsystem {
    BYTE        unk_0[0x30];
    FUbiClient *Client;
};

struct UnkType_3923C0 {
    BYTE                   unk_0[0x40];
    UGameServiceSubsystem *GameService;
};
extern UnkType_3923C0 *unk_3923c0;

class UnnamedClass_eeff0 {
public:
    void Tick(FLOAT DeltaTime);
};

class UNetDriver : public UObject {
public:
    BYTE                       unk_28[0x2c - 0x28];
    TArray<UTcpipConnection *> ClientConnections;   // +0x2c
    UTcpipConnection          *ServerConnection;    // +0x38
    FNetworkNotify            *Notify;              // +0x3c
    BYTE                       unk_40[0x51c - 0x40];
    UBOOL                      unk_51c;
    BYTE                       unk_520[0x4];

    INT __stdcall NotifySlots(const BYTE *Data, INT Size, UNetConnection *Source);
};

class UTcpNetDriver : public UNetDriver {
public:
    SOCKET Socket;                      // +0x524
    INT    SpareSocket;                 // +0x528: an index into GSpareSockets, or -1

    void TickDispatch(FLOAT DeltaTime);
};

#endif // VERSUS_TCP_NET_DRIVER_H
