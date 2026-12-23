// Work item 0342: Versus RVA 0x10f940-0x10fe4e, UInteractionMaster natives.
// UInteractionMaster (UE2 UnInteractionMaster.cpp): Client at 0x28,
// BaseMenu 0x2c, Console 0x30, GlobalInteractions 0x34. 0x10f940 is
// execTravel (annotated); the others are the C++ Master* dispatchers, which
// call the script events Process_* (by-value TArray copy) and the native
// handlers of interactions with bNativeEvents set.
//
// The object was compiled with link-time code generation: the Master*
// functions take `this` in ESI, the Process_* events take `this` on the
// stack, and the TArray copy constructor (RVA 0x10ff00) takes `this` on the
// stack and the source in EBX. Functions marked "stand-in" are only there so
// the linker picks the same conventions as retail; their addresses bind to
// the retail functions and their bodies are not part of the unit.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_construct.h"
#include "interactions.h"

inline void* operator new(unsigned int, void* Mem) { return Mem; }

template<class T> __declspec(noinline) TArray<T>::TArray(const TArray& Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new(&((T*)Data)[FArray::Add(1, sizeof(T))]) T(((T*)Other.Data)[i]);
}

template<class T> __declspec(noinline) TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

template<class T> __declspec(noinline) TArray<T>& TArray<T>::operator=(const TArray& Other)
{
    if (this != &Other)
    {
        FArray::Empty(sizeof(T), Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new(&((T*)Data)[FArray::Add(1, sizeof(T))]) T(((T*)Other.Data)[i]);
    }
    return *this;
}

struct FFrame;
class UFunction;

typedef void (UObject::*Native)(FFrame& TheStack, void* const Result);
extern Native GNatives[];                          // retail 0x10c819d8

struct FFrame
{
    void* VfTable;
    class UStruct* Node;
    UObject* Object;
    BYTE* Code;
    BYTE* Locals;
    void Step(UObject* Context, void* const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};
#define RESULT_DECL void* const Result
#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;

class UCanvas;

class UViewport : public UObject
{
public:
    virtual void VirtualSlot22();
BYTE unk_28[0x58 - 0x28];
    TArray<UInteraction*> LocalInteractions;       // 0x58
    BYTE unk_64[0x11c - 0x64];
    INT TravelType;                                // 0x11c
    FString TravelURL;                             // 0x120
    UBOOL bTravelItems;                            // 0x12c
};

class UClient : public UObject
{
public:
    virtual void VirtualSlot22();
DWORD Field28;
    TArray<UViewport*> Viewports;                  // 0x2c
};

// Strings live in writable .data in retail.

// RVA 0x1103e0 (this on the stack): stand-in body
__declspec(noinline) UBOOL UInteractionMaster::eventProcess_KeyType(TArray<UInteraction*> InteractionArray, BYTE& Key, const FString& Unicode)
{
    struct FKeyTypeParms { TArray<UInteraction*> InteractionArray; BYTE Key; FString Unicode; UBOOL ReturnValue; } Parms;
    Parms.ReturnValue = 0;
    Parms.InteractionArray = InteractionArray;
    Parms.Key = Key;
    Parms.Unicode = Unicode;
    ProcessEvent(FindFunctionChecked(FName(NAME_Process_KeyType)), &Parms);
    Key = Parms.Key;
    return Parms.ReturnValue;
}

// RVA 0x110310 (this on the stack): stand-in body
__declspec(noinline) UBOOL UInteractionMaster::eventProcess_KeyEvent(TArray<UInteraction*> InteractionArray, BYTE& Key, BYTE& Action, FLOAT Delta)
{
    struct FKeyEventParms { TArray<UInteraction*> InteractionArray; BYTE Key; BYTE Action; FLOAT Delta; UBOOL ReturnValue; } Parms;
    Parms.ReturnValue = 0;
    Parms.InteractionArray = InteractionArray;
    Parms.Key = Key;
    Parms.Action = Action;
    Parms.Delta = Delta;
    ProcessEvent(FindFunctionChecked(FName(NAME_Process_KeyEvent)), &Parms);
    Key = Parms.Key;
    Action = Parms.Action;
    return Parms.ReturnValue;
}

// RVA 0x110260 (this on the stack): stand-in body
__declspec(noinline) void UInteractionMaster::eventProcess_Tick(TArray<UInteraction*> InteractionArray, FLOAT DeltaTime)
{
    struct FTickParms { TArray<UInteraction*> InteractionArray; FLOAT DeltaTime; } Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.DeltaTime = DeltaTime;
    ProcessEvent(FindFunctionChecked(FName(NAME_Process_Tick)), &Parms);
}

// RVA 0x1101b0 (this on the stack): stand-in body
__declspec(noinline) void UInteractionMaster::eventProcess_PreRender(TArray<UInteraction*> InteractionArray, UCanvas* Canvas)
{
    struct FPreRenderParms { TArray<UInteraction*> InteractionArray; UCanvas* Canvas; } Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(FName(NAME_Process_PreRender)), &Parms);
}

// RVA 0x110100 (this on the stack): stand-in body
__declspec(noinline) void UInteractionMaster::eventProcess_PostRender(TArray<UInteraction*> InteractionArray, UCanvas* Canvas)
{
    struct FPostRenderParms { TArray<UInteraction*> InteractionArray; UCanvas* Canvas; } Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(FName(NAME_Process_PostRender)), &Parms);
}

// RVA 0x10f940
void UInteractionMaster::execTravel(FFrame& Stack, RESULT_DECL)
{
    P_GET_STR(URL);
    P_FINISH;
    if (Client && Client->Viewports.Num())
    {
        FString& TravelURL = Client->Viewports(0)->TravelURL;
        TravelURL = URL;
        Client->Viewports(0)->TravelType = 0;      // TRAVEL_Absolute
        Client->Viewports(0)->bTravelItems = 0;
    }
}

// RVA 0x10fa00
UBOOL UInteractionMaster::MasterProcessKeyType(EInputKey iKey, TCHAR Unicode)
{
    BYTE Key = iKey;
    if (eventProcess_KeyType(GlobalInteractions, Key, FString::Printf(L"%c", Unicode)))
        return 1;
    for (INT i = 0; i < GlobalInteractions.Num(); i++)
    {
        UInteraction* Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bActive && Interaction->NativeKeyType(Key, Unicode))
            return 1;
    }
    for (INT i = 0; i < Client->Viewports.Num(); i++)
    {
        if (eventProcess_KeyType(Client->Viewports(i)->LocalInteractions, Key,
            FString::Printf(L"%c", Unicode)))
            return 1;
    }
    return 0;
}

// RVA 0x10fb70: the analog axis keys 0xf0/0xf1 become arrow keys by the
// sign of Delta.
UBOOL UInteractionMaster::MasterProcessKeyEvent(EInputKey iKey, EInputAction State, FLOAT Delta)
{
    BYTE Key = iKey;
    BYTE Action = State;
    if (Key == IK_JoyX)
        Key = (Delta < 0.0f) ? IK_Left : IK_Right;
    else if (Key == IK_JoyY)
        Key = (Delta < 0.0f) ? IK_Down : IK_Up;
    if (eventProcess_KeyEvent(GlobalInteractions, Key, Action, Delta))
        return 1;
    for (INT i = 0; i < GlobalInteractions.Num(); i++)
    {
        UInteraction* Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bActive && Interaction->NativeKeyEvent(Key, Action, Delta))
            return 1;
    }
    for (INT i = 0; i < Client->Viewports.Num(); i++)
    {
        if (eventProcess_KeyEvent(Client->Viewports(i)->LocalInteractions, Key, Action, Delta))
            return 1;
    }
    return 0;
}

// RVA 0x10fc90
void UInteractionMaster::MasterProcessTick(FLOAT DeltaTime)
{
    eventProcess_Tick(GlobalInteractions, DeltaTime);
    for (INT i = 0; i < GlobalInteractions.Num(); i++)
    {
        UInteraction* Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bRequiresTick)
            Interaction->NativeTick(DeltaTime);
    }
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        eventProcess_Tick(Client->Viewports(i)->LocalInteractions, DeltaTime);
}

// RVA 0x10fd30
void UInteractionMaster::MasterProcessPreRender(UCanvas* Canvas)
{
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        eventProcess_PreRender(Client->Viewports(i)->LocalInteractions, Canvas);
    for (INT i = 0; i < GlobalInteractions.Num(); i++)
    {
        UInteraction* Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bVisible)
            Interaction->NativePreRender(Canvas);
    }
    eventProcess_PreRender(GlobalInteractions, Canvas);
}

// RVA 0x10fdc0
void UInteractionMaster::MasterProcessPostRender(UCanvas* Canvas)
{
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        eventProcess_PostRender(Client->Viewports(i)->LocalInteractions, Canvas);
    for (INT i = 0; i < GlobalInteractions.Num(); i++)
    {
        UInteraction* Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bVisible)
            Interaction->NativePostRender(Canvas);
    }
    eventProcess_PostRender(GlobalInteractions, Canvas);
}

// Scaffolding for the link, not part of the unit: calls each function the
// way retail does and makes the retail globals address-taken.
void Escape(void*);
INT Driver_10fa00(UInteractionMaster* M, EInputKey K, TCHAR U, EInputAction S, FLOAT D, UCanvas* C, FFrame* F, void* R)
{
    Escape(&GMalloc);
    Escape(GNatives);
    void (UInteractionMaster::*Exec)(FFrame&, void* const) = &UInteractionMaster::execTravel;
    Escape(&Exec);
    (M->*Exec)(*F, R);
    INT Result = M->MasterProcessKeyType(K, U);
    Result += M->MasterProcessKeyEvent(K, S, D);
    M->MasterProcessTick(D);
    M->MasterProcessPreRender(C);
    M->MasterProcessPostRender(C);
    return Result;
}
