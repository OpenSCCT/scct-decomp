// versus_net_pending_level.h -- a level being joined over the network, as its constructor sees it
//
// Class names are the engine's own registrations. Offsets come from the retail code at 0xca160 and
// 0xf4e30. Member names are the ones versus_net_connection_types.h and versus_travel_launch.h use.
#ifndef VERSUS_NET_PENDING_LEVEL_H
#define VERSUS_NET_PENDING_LEVEL_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
    }
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    ~TArray();
};

class FString : public FArray {
public:
    FString() {}
    FString(const FString &Other);                          // 0x4640
    ~FString();                                             // 0x48b0
    FString &operator=(const TCHAR *Other);                 // 0x4750
};

// The address of a level: protocol://host:port/map?option#portal
class FURL {
public:
    FURL(const FURL &Other);                                // 0xca9b0
    ~FURL();                                                // 0xa7d70

    FString         Protocol;       // +0x00
    FString         Host;           // +0x0c
    INT             Port;           // +0x18
    FString         Map;            // +0x1c
    TArray<FString> Op;             // +0x28
    FString         Portal;         // +0x34
    INT             Valid;          // +0x40
};

enum EName {
    NAME_None = 0,
    NAME_NetDriverPackage = 0x19,   // guessed from the class it loads, as is the next
    NAME_NetDriverClass = 0xd1
};

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush();
    void Logf(const TCHAR *Format, ...);                    // 0x118d0
};
extern FOutputDevice *GError;

class UClass;
class UPackageMap;

// The root of the object classes: 0x28 bytes, 22 virtual functions.
class UObject {
public:
    virtual void VirtualSlot00(); virtual void AddRef(); virtual void Release();
    virtual ~UObject();             // +0x0c
    virtual void ProcessEvent(); virtual void ProcessDelegate(); virtual void ProcessState();
    virtual void ProcessRemoteFunction(); virtual void PostLoad(); virtual void Destroy();
    virtual void Serialize(); virtual void VirtualSlot11(); virtual void GotoState();
    virtual void GotoLabel(); virtual void InitExecution(); virtual void ShutdownAfterError();
    virtual void PostEditChange(); virtual void CallFunction(); virtual void ScriptConsoleExec();
    virtual void Register(); virtual void LanguageChange(); virtual void VirtualSlot21();

    BYTE unk_4[0x24];

    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName,
                                   FName GroupName, FName ObjectName, const TCHAR *Filename,
                                   DWORD LoadFlags, UPackageMap *Sandbox);          // 0x1b390
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);     // 0x1d380
};
extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    BYTE unk_28[0x104 - 0x28];
    void (*ClassConstructor)(void *);                       // +0x104
};

template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer, FName Name = NAME_None,
                                             DWORD SetFlags = 0)
{
    UObject *Result = UObject::StaticAllocateObject(Class, Outer, Name, SetFlags, 0, GError, 0, 0);
    if (Result)
        Class->ClassConstructor(Result);
    return (T *)Result;
}

class UNetDriver;

// Engine.NetConnection.
class UNetConnection : public UObject, public FOutputDevice {
public:
    virtual void ReadInput(); virtual void VirtualSlot23(); virtual void LowLevelGetRemoteAddress();
    virtual void LowLevelSend(); virtual void InitOut(); virtual void SendAck();
    virtual void FlushNet();        // +0x70

    BYTE        unk_2c[0x68 - 0x2c];
    UNetDriver *Driver;             // +0x68
};

// Who hears about new connections.
class FNetworkNotify {
public:
    virtual void NotifyAcceptingConnection();
};

// Engine.NetDriver.
class UNetDriver : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot22(); virtual void LowLevelDestroy(); virtual void LowLevelGetNetworkNumber();
    virtual UBOOL InitConnect(FNetworkNotify *InNotify, FURL &URL, FString &Error);     // +0x64

    BYTE            unk_28[0x38 - 0x28];
    UNetConnection *ServerConnection;       // +0x38
    FNetworkNotify *Notify;                 // +0x3c
    BYTE            unk_40[0x4c - 0x40];
    FLOAT           ConnectionTimeout;      // +0x4c
    FLOAT           InitialConnectTimeout;  // +0x50
};

// The ubi.com client keeps a driver of its own for address queries.
class FUbiClient {
public:
    BYTE        unk_0[0x730];
    UNetDriver *AddressDriver;      // +0x730
    BYTE        unk_734[0x930 - 0x734];
    UBOOL       unk_930;            // +0x930
};

class UGameServiceSubsystem : public UObject {
public:
    BYTE        unk_28[0x8];
    FUbiClient *Client;             // +0x30
};

class UEngine : public UObject {
public:
    BYTE                   unk_28[0x40 - 0x28];
    UGameServiceSubsystem *GameService;     // +0x40
};

class ULevelBase : public UObject, public FNetworkNotify {
public:
    ULevelBase(UEngine *InEngine, const FURL &InURL);       // 0xf4e30
    virtual ~ULevelBase();
    virtual void NotifyAcceptingConnection();

    BYTE        unk_2c[0xec - 0x2c];
    UNetDriver *NetDriver;          // +0xec
    UEngine    *Engine;             // +0xf0
    FURL        URL;                // +0xf4
};

class UPendingLevel : public ULevelBase {
public:
    UPendingLevel(UEngine *InEngine, const FURL &InURL) : ULevelBase(InEngine, InURL) {}

    BYTE    unk_138[0x148 - 0x138];
    FString Error;                  // +0x148
};

class UNetPendingLevel : public UPendingLevel {
public:
    UNetPendingLevel(UEngine *InEngine, const FURL &InURL);
    virtual ~UNetPendingLevel();
    virtual void NotifyAcceptingConnection();
};

#endif // VERSUS_NET_PENDING_LEVEL_H
