// versus_tcp_link_accept.cpp -- IpDrv.TcpLink taking a connection

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef float FLOAT;
typedef unsigned int SOCKET;

enum { INVALID_SOCKET = 0xffffffff, SOCKET_ERROR = -1 };

enum EName { NAME_None };

struct FName {
    INT Index;
    FName(EName N) : Index(N) {}
};

struct FVector {
    FLOAT X, Y, Z;
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct in_addr {
    union {
        struct { BYTE s_b1, s_b2, s_b3, s_b4; } S_un_b;
        struct { WORD s_w1, s_w2; } S_un_w;
        DWORD S_addr;
    } S_un;
};

struct sockaddr_in {
    short   sin_family;
    WORD    sin_port;
    in_addr sin_addr;
    char    sin_zero[8];
};

struct sockaddr;

struct timeval {
    long tv_sec;
    long tv_usec;
};

struct fd_set {
    unsigned int fd_count;
    SOCKET       fd_array[64];
};

class UStruct;
class UClass;
class APawn;
class ATcpLink;

class UObject {
public:
    BYTE    unk_0[0x24];
    UClass *Class;                  // +0x24

    UBOOL IsA(const UClass *Base) const;
};

class UStruct : public UObject {
public:
    UStruct *SuperField;            // +0x28

    UBOOL IsChildOf(const UStruct *SomeBase) const;
};

class UClass : public UStruct {
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (const UStruct *Type = Class; Type; Type = Type->SuperField)
        if (Type == Base)
            return 1;
    return 0;
}

class AActor : public UObject {
public:
    BYTE          unk_28[0x58];
    FVector       Location;         // +0x80
    BYTE          unk_8c[0x54];
    FRotator      Rotation;         // +0xe0
    BYTE          unk_ec[0xa8];
    APawn        *Instigator;       // +0x194
    BYTE          unk_198[0xc];
    class ULevel *XLevel;           // +0x1a4
};

class ULevel {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
};

// The part of the link this file touches; the natives see it in versus_tcp_link.h.
class ATcpLink : public AActor {
public:
    BYTE    unk_1a8[0x150];
    BYTE    LinkMode;               // +0x2f8
    BYTE    unk_2f9[3];
    SOCKET  Socket;                 // +0x2fc
    INT     Port;                   // +0x300
    SOCKET  RemoteSocket;           // +0x304
    BYTE    unk_308[0xc];
    BYTE    LinkState;              // +0x314
    BYTE    unk_315[3];
    DWORD   RemoteAddress;          // +0x318
    INT     RemotePort;             // +0x31c
    UClass *AcceptClass;            // +0x320

    static UClass PrivateStaticClass;

    void CheckConnectionQueue();
    void eventAccepted();
};

enum { STATE_Connected = 4 };

extern "C" int __stdcall select(int Count, fd_set *Read, fd_set *Write, fd_set *Except,
                                const timeval *Timeout);
extern "C" SOCKET __stdcall accept(SOCKET Listener, sockaddr *From, int *FromLen);

extern "C" __declspec(dllimport) DWORD __stdcall htonl(DWORD Host);
UBOOL SetNonBlocking(SOCKET Socket);
void Escape(const void *Pointer);

// Cast<ATcpLink>
ATcpLink *CastTcpLink(UObject *Object)
{
    return Object && Object->IsA(&ATcpLink::PrivateStaticClass) ? (ATcpLink *)Object : 0;
}

// ATcpLink::CheckConnectionQueue: takes a waiting connection (name inferred).
void ATcpLink::CheckConnectionQueue()
{
    fd_set SocketSet;
    timeval SelectTime = { 0, 0 };
    SocketSet.fd_count = 0;
    SocketSet.fd_array[SocketSet.fd_count++] = Socket;
    INT Status = select(Socket + 1, &SocketSet, 0, 0, &SelectTime);
    if (Status == SOCKET_ERROR || Status == 0)
        return;

    sockaddr_in From;
    INT FromLen = sizeof(From);
    SOCKET NewSocket = accept(Socket, (sockaddr *)&From, &FromLen);
    if (NewSocket == INVALID_SOCKET)
        return;
    if (!AcceptClass && RemoteSocket != INVALID_SOCKET)
        return;
    SetNonBlocking(NewSocket);
    if (AcceptClass) {
        if (AcceptClass->IsChildOf(&PrivateStaticClass)) {
            AActor *Spawned = XLevel->SpawnActor(AcceptClass, NAME_None, Location, Rotation, 0, 0, 0,
                                                 this, Instigator);
            ATcpLink *Child = CastTcpLink(Spawned);
            if (Child) {
                Child->LinkState = STATE_Connected;
                Child->LinkMode = LinkMode;
                Child->Socket = NewSocket;
                Child->RemoteAddress = From.sin_addr.S_un.S_addr;
                Child->RemoteAddress = htonl(Child->RemoteAddress);
                Child->RemotePort = From.sin_port;
                Child->eventAccepted();
            }
        }
    } else {
        RemoteSocket = NewSocket;
        RemoteAddress = From.sin_addr.S_un.S_addr;
        RemoteAddress = htonl(RemoteAddress);
        RemotePort = From.sin_port;
        eventAccepted();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_tcp_accept(ATcpLink *Link)
{
    Link->CheckConnectionQueue();
    Escape(CastTcpLink(Link));
    (Link + 1)->CheckConnectionQueue();
}
