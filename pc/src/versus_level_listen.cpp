// versus_level_listen.cpp -- a level that opens itself to players on other machines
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

    void *GetLinker() const { return Linker; }

    BYTE  unk_4[0xc];
    void *Linker;           // +0x10
    BYTE  unk_14[0x14];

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

class ULevel;
class UClient;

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
    virtual UBOOL InitListen(FNetworkNotify *InNotify, FURL &URL, FString &Error);      // +0x68

    BYTE  unk_28[0x60 - 0x28];
    FLOAT ServerTravelPause;        // +0x60, copied to LevelInfo.NextSwitchCountdown
};

class UEngine : public UObject {
public:
    virtual void Tick(); virtual void Init(); virtual void BrowseInitialMap();
    virtual void Exit(); virtual void VirtualSlot26(); virtual void Flush();
    virtual void UpdateGamma(); virtual void RestoreGamma(); virtual void Key();
    virtual void InputEvent(); virtual void Draw(); virtual void MouseDelta();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void SetClientTravel(); virtual void ChallengeResponse();
    virtual void GetMaxTickRate(); virtual void SetProgress(); virtual void VirtualSlot42();
    virtual void VirtualSlot43(); virtual void VirtualSlot44(); virtual void VirtualSlot45();
    virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void Browse();
    virtual void LoadMap(); virtual void SaveGame(); virtual void CancelPending();
    virtual void PaintProgress(); virtual void VirtualSlot53();
    virtual void SpawnServerActors(UNetDriver *Driver, ULevel *Level);  // +0xd8, name invented

    BYTE     unk_28[0x8];
    UClient *Client;                // +0x30
};

enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

// Engine.LevelInfo.
class ALevelInfo : public UObject {
public:
    BYTE  unk_28[0x4a8 - 0x28];
    BYTE  NetMode;                  // +0x4a8
    BYTE  unk_4a9[0x528 - 0x4a9];
    FLOAT NextSwitchCountdown;      // +0x528
};

class ULevel : public UObject, public FNetworkNotify {
public:
    UBOOL Listen(FString &Error);
    ALevelInfo *GetLevelInfo() { return ((ALevelInfo **)Actors.Data)[0]; }

    TArray<ALevelInfo *> Actors;    // +0x2c, the first one is the level's settings
    BYTE        unk_38[0xec - 0x38];
    UNetDriver *NetDriver;          // +0xec
    UEngine    *Engine;             // +0xf0
    FURL        URL;                // +0xf4
};

// ULevel::Listen
UBOOL ULevel::Listen(FString &Error)
{
    if (NetDriver) {
        Error = L"Already networking";
        return 0;
    }
    if (!GetLinker()) {
        Error = L"Listen failed: No linker context available";
        return 0;
    }

    UClass *DriverClass = StaticLoadClass(UNetDriver::StaticClass(), 0, NAME_NetDriverPackage,
                                          NAME_None, NAME_NetDriverClass, 0, 1, 0);
    NetDriver = ConstructObject<UNetDriver>(DriverClass, GObjTransientPkg);
    if (!NetDriver->InitListen(this, URL, Error)) {
        delete NetDriver;
        NetDriver = 0;
        return 0;
    }

    Engine->SpawnServerActors(NetDriver, this);
    GetLevelInfo()->NetMode = Engine->Client ? NM_ListenServer : NM_DedicatedServer;
    GetLevelInfo()->NextSwitchCountdown = NetDriver->ServerTravelPause;
    return 1;
}

// Scaffolding for the link, not part of the unit.
INT Driver_f76f0(ULevel *A, ULevel *B, FString &C, FString &D)
{
    return A->Listen(C) + B->Listen(D);
}
