// w4_item_0128.cpp -- UGUIController join-IP script natives (Versus RVA 0x158320-0x15847b)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../service/travel_globals.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

struct FGuid;
struct FFrame;
struct FStateFrame;
class UClass;
class UStruct;
class UViewport;

struct FFrame : public FOutputDevice
{
    UStruct *Node;
    class UObject *Object;
    BYTE *Code;
    BYTE *Locals;
};

#define P_FINISH Stack.Code++

#include "../service/matchmaking_subsystem.h"
#include "../engine/interactions.h"

class UClient : public UObject
{
public:
    DWORD unk_28;
    TArray<UViewport *> Viewports; // 0x2c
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
