// w4_item_0128.cpp -- UGUIController join-IP script natives (Versus RVA 0x158320-0x15847b)

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_unknown.h"
#include "versus_travel_globals.h"
#include "versus_core_output_device.h"

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

struct FGuid;
struct FFrame;
struct FStateFrame;
class UClass;
class UStruct;
class UViewport;
class UInteractionMaster;

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T>
class TArray : public FArray
{
public:
    T &operator()(INT i)
    {
        return ((T *)Data)[i];
    }
    const T &operator()(INT i) const
    {
        return ((T *)Data)[i];
    }
};

class FString : public FArray
{
public:
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    static FString __cdecl Printf(const TCHAR *Fmt, ...);
};

struct FFrame : public FOutputDevice
{
    UStruct *Node;
    class UObject *Object;
    BYTE *Code;
    BYTE *Locals;
};

#define P_FINISH Stack.Code++

class UObject : public FUnknown
{
public:
    virtual ~UObject();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();

    INT Index;
    BYTE unk_8[0x4];
    FStateFrame *StateFrame;
    BYTE unk_10[0xc];
    DWORD ObjectFlags;
    BYTE Name[0x4];
    UClass *Class;
};

#include "versus_matchmaking_subsystem.h"

class UClient : public UObject
{
public:
    DWORD unk_28;
    TArray<UViewport *> Viewports; // 0x2c
};

class UInteractions : public UObject
{
public:
    virtual ~UInteractions();
};

class UInteraction : public UInteractions
{
public:
    virtual ~UInteraction();
    virtual void VirtualSlot22();
    virtual void NativeKeyType();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void NativePreRender();
    virtual void VirtualSlot27();

    DWORD bActive : 1;
    DWORD bVisible : 1;
    DWORD bRequiresTick : 1;
    DWORD bNativeEvents : 1;
    UViewport *ViewportOwner;      // 0x2c
    UInteractionMaster *Master;    // 0x30
};

class UInteractionMaster : public UInteractions
{
public:
    virtual ~UInteractionMaster();

    UClient *Client;               // 0x28
    UInteraction *BaseMenu;        // 0x2c
    UInteraction *Console;         // 0x30
    TArray<UInteraction *> GlobalInteractions; // 0x34
};

class UBaseGUIController : public UInteraction
{
public:
    virtual ~UBaseGUIController();
};

class UGUIController : public UBaseGUIController
{
public:
    virtual ~UGUIController();

    DECLARE_NATIVE(execTryJoinIp)
    DECLARE_NATIVE(execGetJoinIpIp)
    DECLARE_NATIVE(execGetJoinIpPort)
};

// UGUIController::execTryJoinIp (RVA 0x158320)
void UGUIController::execTryJoinIp(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    unk_3923c0->Matchmaking->RequestServerWithIp(
        FString(GJoinIpAddress),
        GJoinIpPort,
        (INT)Master->Client->Viewports(0));
}

// UGUIController::execGetJoinIpIp (RVA 0x1583a0)
void UGUIController::execGetJoinIpIp(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = FString(GJoinIpAddress);
}

// UGUIController::execGetJoinIpPort (RVA 0x158410)
void UGUIController::execGetJoinIpPort(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = FString::Printf(L"%d", GJoinIpPort);
}
