// viewport_link.cpp -- the engine functions a viewport calls while it is built and torn down
//
// Context for the link, never a unit of its own. The bodies follow the recorded units in
// engine/interaction_master_more.cpp, engine/viewport_lifetime.cpp,
// engine/interaction_master_more_2.cpp and geometric/spark_data_array.cpp.
#include "viewport_classes.h"

#define NAME_AddInteraction ((EName)0x13f4)
#define NAME_Process_Message ((EName)0x1404)

// UInteractionMaster::eventAddInteraction (0xee1c0)
__declspec(noinline) UInteraction *UInteractionMaster::eventAddInteraction(FName PackageName, FName InteractionName,
                                                      UPlayer *AttachTo)
{
    struct FParms {
        FParms() {}
        FName PackageName;
        FName InteractionName;
        UPlayer *AttachTo;
        UInteraction *ReturnValue;
    } Parms;
    Parms.PackageName = PackageName;
    Parms.InteractionName = InteractionName;
    Parms.AttachTo = AttachTo;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_AddInteraction), &Parms);
    return Parms.ReturnValue;
}

// 0x10ff00
template <> __declspec(noinline) TArray<UInteraction *>::TArray(const TArray &Other)
{
    ArrayNum = ArrayMax = Other.ArrayNum;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(UInteraction *), L"operator<<(TArray)");
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) UInteraction *(((UInteraction **)Other.Data)[i]);
}

// 0x1100b0
template <> __declspec(noinline)
TArray<UInteraction *> &TArray<UInteraction *>::operator=(const TArray &Other)
{
    if (this != &Other) {
        FArray::Empty(sizeof(UInteraction *), Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) UInteraction *(((UInteraction **)Other.Data)[i]);
    }
    return *this;
}

// UInteractionMaster::eventProcess_Message (0x10ffa0)
void UInteractionMaster::eventProcess_Message(const FString &Msg, FLOAT MsgLife,
                                              TArray<UInteraction *> InteractionArray)
{
    struct FParms {
        FParms() {}
        __declspec(noinline) ~FParms() {}
        FString Msg;
        FLOAT MsgLife;
        TArray<UInteraction *> InteractionArray;
    } Parms;
    Parms.Msg = Msg;
    Parms.MsgLife = MsgLife;
    Parms.InteractionArray = InteractionArray;
    ProcessEvent(FindFunctionChecked(NAME_Process_Message), &Parms);
}

// UInteractionMaster::MasterProcessMessage (0x10fe50)
void UInteractionMaster::MasterProcessMessage(const FString &Msg, FLOAT MsgLife)
{
    eventProcess_Message(Msg, MsgLife, GlobalInteractions);
    for (INT i = 0; i < Client->Viewports.ArrayNum; i++)
        eventProcess_Message(Msg, MsgLife, Client->Viewports(i)->LocalInteractions);
    for (INT j = 0; j < GlobalInteractions.ArrayNum; j++)
        if (GlobalInteractions(j)->bNativeEvents)
            GlobalInteractions(j)->NativeMessage(Msg, MsgLife);
}

// 0x17bf30 and 0x1fb4d0: retail folds these with the arrays of other elements of their size.
template <> __declspec(noinline) TArray<UInteraction *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(UInteraction *));
}
template <> __declspec(noinline) TArray<FViewportRecord>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FViewportRecord));
}

// FViewportRecords::FViewportRecords (0x10bda0)
__declspec(noinline) FViewportRecords::FViewportRecords() : TArray<FViewportRecord>(4)
{
    Data = GMalloc->Malloc(ArrayMax * sizeof(FViewportRecord), L"operator<<(TArray)");
}
