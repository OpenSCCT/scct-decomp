// versus_lan_links.h -- the script classes SBase.SLANClientLink and SBase.SLANServerLink and the
// datagrams they exchange on a local network
//
// Member names and offsets come from the retail script package. The packets and the entry of the
// server list are laid out from the natives that fill and read them; their names are invented.
#ifndef VERSUS_LAN_LINKS_H
#define VERSUS_LAN_LINKS_H

#include "versus_build.h"
#include "unreal_types.h"

class UObject;
class UClass;
class UFunction;
class UProperty;
struct FFrame;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.
extern BYTE      *GPropAddr;
extern UObject   *GPropObject;
extern UProperty *GProperty;

typedef unsigned int   SOCKET;
typedef unsigned short USHORT;
typedef unsigned long  ULONG;

// Script functions the links call, by their index in the global name table.
enum EName {
    NAME_EventSLANClientLink = 0x1006c,
    NAME_refreshInfos        = 0x4b5f5,
    NAME_getMaxPlayers       = 0x4b5f7,
    NAME_getNbPlayers        = 0x4b5f8,
    NAME_getTimeLimit        = 0x4b5f9,
    NAME_getMatchHasBegun    = 0x4b5fa,
    NAME_getPlayerName       = 0x4b5fb,
    NAME_getLevelName        = 0x4b5fc,
    NAME_getLevelPublicName  = 0x72dc3,
    NAME_getPBServerSetting  = 0x9fd31,
    NAME_GetServerPort       = 0x125f16
};

// An index into the global name table.
class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
};

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Num() const { return ArrayNum; }
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public FArray {
public:
    FString() {}
    FString(const FString &Other);
    ~FString();
    FString &operator=(const FString &Other);
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

// A script delegate: a function name and the object it is called on.
struct FScriptDelegate {
    UObject *Object;
    FName    FunctionName;
};

class UStruct;
struct FStateFrame;

// The root of the object classes: 0x28 bytes, 22 virtual functions.
class UObject {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);  // +0x10
    virtual void VirtualSlot5(); virtual void VirtualSlot6(); virtual void VirtualSlot7();
    virtual void VirtualSlot8(); virtual void VirtualSlot9(); virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void NetDirty(UProperty *Property);     // +0x54

    BYTE         unk_4[0x8];
    FStateFrame *StateFrame;        // +0x0c: set while the object runs state code
    BYTE         unk_10[0x14];
    UClass      *Class;             // +0x24

    UObject *FindObjectField(FName InName, UBOOL bGlobal = 0);
    UFunction *FindFunction(FName InName, UBOOL bGlobal = 0);
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
};

// The fields of one structure by name.
struct FFieldHash {
    INT   HashCount;
    void *Entries;
};

class UStruct;
UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

class UStruct : public UObject {
public:
    BYTE       unk_28[0x80 - 0x28];
    FFieldHash FieldHash;           // +0x80

    // Finds a field of this structure or of one it extends; name invented.
    UObject *FindField(FName InName) { return FindFieldInHash(this, &FieldHash, InName); }
};

enum { CLASS_IsAUFunction = 0x80000 };  // name inferred

class UClass : public UStruct {
public:
    DWORD ClassFlags;               // +0x88
};

// The state of one executing script function.
struct FFrame {
    void    *VTable;
    UStruct *Node;                  // the function or state being executed
    UObject *Object;                // the object it executes on
    BYTE    *Code;                  // next bytecode to read
    BYTE    *Locals;

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// The frame of an object that runs state code.
struct FStateFrame : public FFrame {
    BYTE     unk_14[0x4];
    UStruct *StateNode;             // +0x18
};

extern UBOOL GScriptFunctionLookupEnabled;

// Finds a field in the object's state, then in its class.
inline UObject *UObject::FindObjectField(FName InName, UBOOL bGlobal)
{
    if (StateFrame && StateFrame->StateNode && !bGlobal) {
        UObject *Found = StateFrame->StateNode->FindField(InName);
        if (Found)
            return Found;
    }
    return Class->FindField(InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    return Found && (Found->Class->ClassFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

// Finds a function in the object's state, then in its class.
inline UFunction *UObject::FindFunction(FName InName, UBOOL bGlobal)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(FindObjectField(InName, bGlobal));
}

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_STRUCT(Type, Var) Type Var; Stack.Step(Stack.Object, &Var)
// An array out parameter: Var points at the script variable, or at a local when the expression was
// not a variable. The variable's owner hears that a network client may need the new value.
#define P_GET_ARRAY_REF(Type, Var, Count) Type Var##T[Count]; \
    GPropAddr = 0; Stack.Step(Stack.Object, Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : Var##T
#define P_FINISH Stack.Code++

// Engine.LevelInfo, as far as the links use it.
class ALevelInfo {
public:
    BYTE   unk_0[0x190];
    DOUBLE TimeSeconds;             // +0x190
};

// Engine.Actor, as far as the links use it.
class AActor : public UObject {
public:
    BYTE        unk_28[0x1a4 - 0x28];
    ALevelInfo *Level;              // +0x1a4
    BYTE        unk_1a8[0x2f8 - 0x1a8];
};

struct FIpAddr {
    INT Addr;
    INT Port;
};

struct in_addr {
    union {
        ULONG S_addr;
    } S_un;
};

struct sockaddr_in {
    short   sin_family;
    USHORT  sin_port;
    in_addr sin_addr;
    char    sin_zero[8];
};

struct sockaddr;
enum { INVALID_SOCKET = -1, SOCKET_ERROR = -1, AF_INET = 2 };

extern "C" {
int __stdcall sendto(SOCKET Socket, const char *Buffer, int Length, int Flags, const sockaddr *To,
                     int ToLen);
USHORT __stdcall htons(USHORT Value);
__declspec(dllimport) ULONG __stdcall htonl(ULONG Value);
__declspec(dllimport) int __stdcall WSAGetLastError();
}
const TCHAR *SocketErrorText(INT Code = -1);    // name invented

class AInternetLink : public AActor {
public:
    BYTE   LinkMode;                // +0x2f8
    SOCKET Socket;                  // +0x2fc
    INT    Port;                    // +0x300
    SOCKET RemoteSocket;            // +0x304
    void  *PrivateResolveInfo;      // +0x308
    INT    DataPending;             // +0x30c
    BYTE   ReceiveMode;             // +0x310

    SOCKET &GetSocket() { return Socket; }
};

class AUdpLink : public AInternetLink {
public:
    INT   BroadcastAddr;            // +0x314
    UBOOL debugUseAnonymousPlateform : 1;   // +0x318
    FLOAT lastFrameTime;            // +0x31c
    FLOAT cumFrameTime;             // +0x320
    INT   nbFrameTimes;             // +0x324
    FLOAT currentFrameTime;         // +0x328

    void sendData(void *data, int dataSize, DWORD addr, DWORD port);

    // The platform the packets name; name invented.
    INT GetPlatform() const
    {
        if (debugUseAnonymousPlateform)
            return -1;
        return 1;
    }
};

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) int __cdecl wcsncmp(const TCHAR *A, const TCHAR *B, unsigned int Count);
__declspec(dllimport) int __cdecl rand();
int __cdecl memcmp(const void *A, const void *B, unsigned int Count);
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memcmp, memset)
}

DOUBLE appSeconds();
void appMemcpy(void *Dest, const void *Src, INT Count);

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline INT appStrncmp(const TCHAR *A, const TCHAR *B, INT Count) { return wcsncmp(A, B, Count); }
inline INT appRand() { return rand(); }

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

enum { NONCE_BYTES = 8, LAN_PORT = 7776 };
enum { LAN_ENGINE_VERSION = 0xa7 };

#pragma pack(push, 4)
// What a client broadcasts to find the servers.
struct FLanPing {
    TCHAR  Tag[10];
    INT    NonceSize;
    BYTE   Nonce[NONCE_BYTES];
    DOUBLE SendTime;
};

// What a server answers. A server that stops sends the same packet with only the tag set.
struct FLanServerInfo {
    TCHAR  Tag[10];
    INT    NonceSize;
    BYTE   Nonce[NONCE_BYTES];
    INT    Platform;            // 1, or -1 for an anonymous platform
    INT    MaxPlayers;
    INT    NbPlayers;
    INT    TimeLimit;
    INT    bMatchHasBegun;
    INT    bGamesInARowPlaying;
    TCHAR  LevelName[8];
    TCHAR  LevelPublicName[32];
    TCHAR  PlayerName[16];
    INT    EngineVersion;
    DOUBLE PingSendTime;
    DOUBLE ProcessTime;
    INT    PBEnabled;
    INT    GamePort;
};
#pragma pack(pop)

// One server a client link has heard of.
struct FLanServer {
    INT   MaxPlayers;
    INT   NbPlayers;
    INT   TimeLimit;
    INT   bMatchHasBegun;
    INT   bGamesInARowPlaying;
    TCHAR LevelName[8];
    TCHAR LevelPublicName[32];
    TCHAR PlayerName[16];
    INT   Addr;
    INT   GamePort;
    INT   Port;
    INT   EngineVersion;
    INT   PingSum;
    INT   PingCount;
    INT   AveragePing;
    FLOAT LastSeenTime;
    INT   PBEnabled;
};

// The array of the servers.
// FAKEMATCH: the original is TArray<FLanServer>; this class and its name are invented.
class FLanServerList : public FArray {
public:
    FLanServer &operator()(INT Index) { return ((FLanServer *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Insert(INT Index, INT Count = 1) { FArray::Insert(Index, Count, sizeof(FLanServer)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(FLanServer)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
        ArrayNum = 0;
    }
};
extern FLanServerList GLanServers;

struct SLANClientLink_eventEventSLANClientLink_Parms {
    BYTE EventType;
};

class ASLANClientLink : public AUdpLink {
public:
    enum SLANClientLinkEvent {
        EVTSLANClientLink_SERVER_ADDED,
        EVTSLANClientLink_SERVER_DELETED,
        EVTSLANClientLink_SERVER_UPDATED
    };

    INT             NbServers;              // +0x32c
    BYTE            sentNonce[24];          // +0x330
    BYTE            nonceId;                // +0x348
    BYTE            nbNonceToRemember;      // +0x349
    INT             nbSentNonce;            // +0x34c
    FScriptDelegate __OnEvent__Delegate;    // +0x350

    INT FindServer(INT Addr, INT Port, UBOOL *bFound, bool bAdd);
    bool IsKnownNonce(BYTE *Nonce);
    void eventEventSLANClientLink(BYTE EventType);

    DECLARE_NATIVE(execGetPingTime)
    DECLARE_NATIVE(execGetbMatchHasBegun)
    DECLARE_NATIVE(execgetMaxPlayers)
    DECLARE_NATIVE(execGetNbPlayerInGame)
    DECLARE_NATIVE(execGetPBEnabled)
    DECLARE_NATIVE(execGetIpAsString)
    DECLARE_NATIVE(execGetGamePort)
    DECLARE_NATIVE(execgetLevelName)
    DECLARE_NATIVE(execgetLevelPublicName)
    DECLARE_NATIVE(execgetPlayerName)
    DECLARE_NATIVE(execGetServerEngineVersion)
    DECLARE_NATIVE(execClearServerList)
    DECLARE_NATIVE(execPingServers)
    DECLARE_NATIVE(execReceivedBinary)
};

struct SLANServerLink_IntReturn_Parms {         // of the events that return a number
    INT ReturnValue;
};

class ASLANServerLink : public AUdpLink {
public:
    INT      MaxPlayers;                // +0x32c
    INT      nbPlayers;                 // +0x330
    INT      TimeLimit;                 // +0x334
    BITFIELD matchHasBegun : 1;         // +0x338
    BITFIELD bGamesInARowPlaying : 1;
    FString  PlayerName;                // +0x33c
    FString  LevelName;                 // +0x348
    FString  levelPublicName;           // +0x354
    INT      ServerPort;                // +0x360: the script calls it Port
    UObject *Controller;                // +0x364

    void eventrefreshInfos() { ProcessEvent(FindFunctionChecked(NAME_refreshInfos), 0, 0); }
    FString eventgetPlayerName();
    FString eventgetLevelName();
    FString eventgetLevelPublicName();
    UBOOL eventgetMatchHasBegun()
    {
        SLANServerLink_IntReturn_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_getMatchHasBegun), &Parms, 0);
        return Parms.ReturnValue != 0;
    }
    INT eventgetMaxPlayers()
    {
        SLANServerLink_IntReturn_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_getMaxPlayers), &Parms, 0);
        return Parms.ReturnValue;
    }
    INT eventgetNbPlayers()
    {
        SLANServerLink_IntReturn_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_getNbPlayers), &Parms, 0);
        return Parms.ReturnValue;
    }
    INT eventgetTimeLimit()
    {
        SLANServerLink_IntReturn_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_getTimeLimit), &Parms, 0);
        return Parms.ReturnValue;
    }
    INT eventgetPBServerSetting()
    {
        SLANServerLink_IntReturn_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_getPBServerSetting), &Parms, 0);
        return Parms.ReturnValue;
    }
    INT eventGetServerPort()
    {
        SLANServerLink_IntReturn_Parms Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(NAME_GetServerPort), &Parms, 0);
        return Parms.ReturnValue;
    }

    DECLARE_NATIVE(execReceivedBinary)
    DECLARE_NATIVE(execStopServer)
};

#endif // VERSUS_LAN_LINKS_H
