// w4_item_0036.cpp -- Versus work item 0036: AGameInfo script natives (0x129ab0-0x129e5f)
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_destroy_plain.h"
#include "../core/array_free.h"
#include "../core/string_in_str.h"

#pragma pack(push, 4)

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src, unsigned int Count);

inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

template<class T> inline T Clamp(T X, T Min, T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// Writable .data literals in retail Versus
extern const TCHAR GEmptyString[];        // 0x10c92310: L""

class UStruct;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame : public FOutputDevice
{
    UStruct *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;

    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UNetDriver : public UObject
{
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual FString LowLevelGetNetworkNumber();
};

class ULevel : public UObject
{
public:
    BYTE unk_28[0xec - 0x28];
    UNetDriver *NetDriver;
};

class AActor : public UObject
{
public:
    BYTE unk_28[0x1a4 - 0x28];
    ULevel *XLevel;
};

class AInfo : public AActor
{
};

class AGameInfo : public AInfo
{
public:
    void execGetNetworkNumber(FFrame &Stack, void *const Result);
    void execParseKillMessage(FFrame &Stack, void *const Result);
};

// AGameInfo::execGetNetworkNumber (RVA 0x129ab0)
void AGameInfo::execGetNetworkNumber(FFrame &Stack, void *const Result)
{
    P_FINISH;
    *(FString *)Result = XLevel->NetDriver
        ? XLevel->NetDriver->LowLevelGetNetworkNumber()
        : FString(GEmptyString);
}

// AGameInfo::execParseKillMessage (RVA 0x129b70)
void AGameInfo::execParseKillMessage(FFrame &Stack, void *const Result)
{
    P_GET_STR(KillerName);
    P_GET_STR(VictimName);
    P_GET_STR(DeathMessage);
    P_FINISH;

    FString OutMsg;
    FString Msg;
    Msg = DeathMessage;

    INT Offset = Msg.InStr(L"%k");
    if (Offset != -1)
    {
        OutMsg = Msg.Left(Offset);
        OutMsg += KillerName;
        OutMsg += Msg.Right(Msg.Len() - Offset - 2);
        Msg = OutMsg;
    }

    Offset = Msg.InStr(L"%o");
    if (Offset != -1)
    {
        OutMsg = Msg.Left(Offset);
        OutMsg += VictimName;
        OutMsg += Msg.Right(Msg.Len() - Offset - 2);
    }

    *(FString *)Result = OutMsg;
}

#pragma pack(pop)

// Core string operations used by execParseKillMessage and the script string intrinsics.
// RVA 0x4af0
__declspec(noinline) FString::FString(INT InCount, const TCHAR *InSrc)
    : TArray<TCHAR>(InCount ? InCount + 1 : 0)
{
    if (ArrayNum)
        appStrncpy((TCHAR *)Data, InSrc, InCount + 1);
}

// RVA 0xf7d0
FString FString::Left(INT Count) const
{
    return FString(Clamp(Count, 0, Len()), **this);
}
