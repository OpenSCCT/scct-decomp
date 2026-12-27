// interaction_master.cpp -- UInteractionMaster: it hands each event to the interactions of a player
// and to the global ones, first in script and then in native code

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_construct.h"
#include "interactions.h"
#include "../script/frame.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

template<class T> __declspec(noinline) TArray<T>::TArray(const TArray &Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new(&((T *)Data)[FArray::Add(1, sizeof(T))]) T(((T *)Other.Data)[i]);
}

template<class T> __declspec(noinline) TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

template<class T> __declspec(noinline) TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    if (this != &Other) {
        FArray::Empty(sizeof(T), Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new(&((T *)Data)[FArray::Add(1, sizeof(T))]) T(((T *)Other.Data)[i]);
    }
    return *this;
}

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;

// The members of the viewport that the interactions of a player and a travel use.
class UViewport : public UObject {
public:
    virtual void VirtualSlot22();
    BYTE unk_28[0x58 - 0x28];
    TArray<UInteraction *> LocalInteractions;       // 0x58
    BYTE unk_64[0x11c - 0x64];
    INT TravelType;                                 // 0x11c
    FString TravelURL;                              // 0x120
    UBOOL bTravelItems;                             // 0x12c
};

class UClient : public UObject {
public:
    virtual void VirtualSlot22();
    UObject *Engine;
    TArray<UViewport *> Viewports;                  // 0x2c
};

// UInteractionMaster::execTravel: script native, asks the first viewport to travel
void UInteractionMaster::execTravel(FFrame &Stack, void *const Result)
{
    P_GET_STR(URL);
    P_FINISH;
    if (Client && Client->Viewports.Num()) {
        FString &TravelURL = Client->Viewports(0)->TravelURL;
        TravelURL = URL;
        Client->Viewports(0)->TravelType = 0;      // TRAVEL_Absolute
        Client->Viewports(0)->bTravelItems = 0;
    }
}

// UInteractionMaster::MasterProcessKeyType
UBOOL UInteractionMaster::MasterProcessKeyType(EInputKey iKey, TCHAR Unicode)
{
    BYTE Key = iKey;
    if (eventProcess_KeyType(GlobalInteractions, Key, FString::Printf(L"%c", Unicode)))
        return 1;
    for (INT i = 0; i < GlobalInteractions.Num(); i++) {
        UInteraction *Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bActive
            && Interaction->NativeKeyType(Key, Unicode))
            return 1;
    }
    for (INT i = 0; i < Client->Viewports.Num(); i++) {
        if (eventProcess_KeyType(Client->Viewports(i)->LocalInteractions, Key,
            FString::Printf(L"%c", Unicode)))
            return 1;
    }
    return 0;
}

// UInteractionMaster::MasterProcessKeyEvent: the two axes of a joystick count as arrow keys, by the
// sign of Delta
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
    for (INT i = 0; i < GlobalInteractions.Num(); i++) {
        UInteraction *Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bActive
            && Interaction->NativeKeyEvent(Key, Action, Delta))
            return 1;
    }
    for (INT i = 0; i < Client->Viewports.Num(); i++) {
        if (eventProcess_KeyEvent(Client->Viewports(i)->LocalInteractions, Key, Action, Delta))
            return 1;
    }
    return 0;
}

// UInteractionMaster::MasterProcessTick
void UInteractionMaster::MasterProcessTick(FLOAT DeltaTime)
{
    eventProcess_Tick(GlobalInteractions, DeltaTime);
    for (INT i = 0; i < GlobalInteractions.Num(); i++) {
        UInteraction *Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bRequiresTick)
            Interaction->NativeTick(DeltaTime);
    }
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        eventProcess_Tick(Client->Viewports(i)->LocalInteractions, DeltaTime);
}

// UInteractionMaster::MasterProcessPreRender: the global interactions after those of the players
void UInteractionMaster::MasterProcessPreRender(UCanvas *Canvas)
{
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        eventProcess_PreRender(Client->Viewports(i)->LocalInteractions, Canvas);
    for (INT i = 0; i < GlobalInteractions.Num(); i++) {
        UInteraction *Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bVisible)
            Interaction->NativePreRender(Canvas);
    }
    eventProcess_PreRender(GlobalInteractions, Canvas);
}

// UInteractionMaster::MasterProcessPostRender
void UInteractionMaster::MasterProcessPostRender(UCanvas *Canvas)
{
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        eventProcess_PostRender(Client->Viewports(i)->LocalInteractions, Canvas);
    for (INT i = 0; i < GlobalInteractions.Num(); i++) {
        UInteraction *Interaction = GlobalInteractions(i);
        if (Interaction->bNativeEvents && Interaction->bVisible)
            Interaction->NativePostRender(Canvas);
    }
    eventProcess_PostRender(GlobalInteractions, Canvas);
}

// UInteractionMaster::MasterProcessMessage
void UInteractionMaster::MasterProcessMessage(const FString &Msg, FLOAT MsgLife)
{
    eventProcess_Message(Msg, MsgLife, GlobalInteractions);
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        eventProcess_Message(Msg, MsgLife, Client->Viewports(i)->LocalInteractions);
    for (INT i = 0; i < GlobalInteractions.Num(); i++)
        if (GlobalInteractions(i)->bNativeEvents)
            GlobalInteractions(i)->NativeMessage(Msg, MsgLife);
}

struct FInteractionMaster_Process_Message_Parms {
    FString Msg;
    FLOAT MsgLife;
    TArray<UInteraction *> InteractionArray;

    __declspec(noinline) ~FInteractionMaster_Process_Message_Parms() {}
};

// UInteractionMaster::eventProcess_Message
__declspec(noinline) void UInteractionMaster::eventProcess_Message(const FString &Msg,
    FLOAT MsgLife, TArray<UInteraction *> InteractionArray)
{
    FInteractionMaster_Process_Message_Parms Parms;
    Parms.Msg = Msg;
    Parms.MsgLife = MsgLife;
    Parms.InteractionArray = InteractionArray;
    ProcessEvent(FindFunctionChecked(NAME_Process_Message), &Parms);
}

struct FInteractionMaster_Process_PostRender_Parms {
    TArray<UInteraction *> InteractionArray;
    UCanvas *Canvas;
};

// UInteractionMaster::eventProcess_PostRender
__declspec(noinline) void UInteractionMaster::eventProcess_PostRender(
    TArray<UInteraction *> InteractionArray, UCanvas *Canvas)
{
    FInteractionMaster_Process_PostRender_Parms Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(NAME_Process_PostRender), &Parms);
}

struct FInteractionMaster_Process_PreRender_Parms {
    TArray<UInteraction *> InteractionArray;
    UCanvas *Canvas;
};

// UInteractionMaster::eventProcess_PreRender
__declspec(noinline) void UInteractionMaster::eventProcess_PreRender(
    TArray<UInteraction *> InteractionArray, UCanvas *Canvas)
{
    FInteractionMaster_Process_PreRender_Parms Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(NAME_Process_PreRender), &Parms);
}

struct FInteractionMaster_Process_Tick_Parms {
    TArray<UInteraction *> InteractionArray;
    FLOAT DeltaTime;
};

// UInteractionMaster::eventProcess_Tick
__declspec(noinline) void UInteractionMaster::eventProcess_Tick(
    TArray<UInteraction *> InteractionArray, FLOAT DeltaTime)
{
    FInteractionMaster_Process_Tick_Parms Parms;
    Parms.InteractionArray = InteractionArray;
    Parms.DeltaTime = DeltaTime;
    ProcessEvent(FindFunctionChecked(NAME_Process_Tick), &Parms);
}

struct FInteractionMaster_Process_KeyEvent_Parms {
    TArray<UInteraction *> InteractionArray;
    BYTE Key;
    BYTE Action;
    FLOAT Delta;
    UBOOL ReturnValue;
};

// UInteractionMaster::eventProcess_KeyEvent
__declspec(noinline) UBOOL UInteractionMaster::eventProcess_KeyEvent(
    TArray<UInteraction *> InteractionArray, BYTE &Key, BYTE &Action, FLOAT Delta)
{
    FInteractionMaster_Process_KeyEvent_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.InteractionArray = InteractionArray;
    Parms.Key = Key;
    Parms.Action = Action;
    Parms.Delta = Delta;
    ProcessEvent(FindFunctionChecked(NAME_Process_KeyEvent), &Parms);
    Key = Parms.Key;
    Action = Parms.Action;
    return Parms.ReturnValue;
}

struct FInteractionMaster_Process_KeyType_Parms {
    TArray<UInteraction *> InteractionArray;
    BYTE Key;
    FString Unicode;
    UBOOL ReturnValue;
};

// UInteractionMaster::eventProcess_KeyType
__declspec(noinline) UBOOL UInteractionMaster::eventProcess_KeyType(
    TArray<UInteraction *> InteractionArray, BYTE &Key, const FString &Unicode)
{
    FInteractionMaster_Process_KeyType_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.InteractionArray = InteractionArray;
    Parms.Key = Key;
    Parms.Unicode = Unicode;
    ProcessEvent(FindFunctionChecked(NAME_Process_KeyType), &Parms);
    Key = Parms.Key;
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
INT Driver_10fa00(UInteractionMaster *M, EInputKey K, TCHAR U, EInputAction S, FLOAT D, UCanvas *C,
    FFrame *F, void *R, const FString *T)
{
    Escape(&GMalloc);
    Escape(GNatives);
    void (UInteractionMaster::*Exec)(FFrame &, void *const) = &UInteractionMaster::execTravel;
    Escape(&Exec);
    (M->*Exec)(*F, R);
    M->MasterProcessMessage(*T, D);
    INT Result = M->MasterProcessKeyType(K, U);
    Result += M->MasterProcessKeyEvent(K, S, D);
    M->MasterProcessTick(D);
    M->MasterProcessPreRender(C);
    M->MasterProcessPostRender(C);
    return Result;
}
