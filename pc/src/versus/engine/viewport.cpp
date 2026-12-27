// viewport.cpp -- the viewport's constructor and the calls it takes from outside

#include "viewport_classes.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/array_construct.h"

// Entries of the name table. The values are retail's; the names are the packages and classes the
// calls load.
#define NAME_Engine ((EName)0x15)
#define NAME_EngineConsole ((EName)0x18)
#define NAME_Canvas ((EName)0xcd)
#define NAME_ConsoleClass ((EName)0xe7)
#define NAME_Input ((EName)0x289)

enum { CID_RenderViewport = 0xdd };     // the kind of cache entry, name invented

// FViewportRenderTarget::FViewportRenderTarget
inline FViewportRenderTarget::FViewportRenderTarget(UViewport *InViewport) : Viewport(InViewport)
{
    CacheId = (unsigned __int64)InViewport->GetIndex() * 0x100 + CID_RenderViewport;
}

// UViewport::UViewport
UViewport::UViewport() : unk_74(0), RenderTarget(this), unk_120(E_NoInit), unk_18c(0)
{
    ((UClient *)Outer)->Viewports.AddItem(this);

    UClass *CanvasClass = StaticLoadClass(UCanvas::StaticClass(), 0, NAME_Engine, NAME_None,
                                          NAME_Canvas, 0, 1, 0);
    Canvas = (UCanvas *)StaticConstructObject(CanvasClass, UObject::GObjTransientPkg, NAME_None, 0, 0,
                                              GError, 0);
    Canvas->Init(this);
    UClass *InputClass = StaticLoadClass(UInput::StaticClass(), 0, NAME_Engine, NAME_None,
                                         NAME_Input, 0, 1, 0);
    Input = (UInput *)StaticConstructObject(InputClass, UObject::GObjTransientPkg, NAME_None, 0, 0,
                                            GError, 0);

    unk_94 = unk_130 = appSeconds();
    unk_e0 = 0;
    unk_f4 = GMath_Zero;
    unk_100 = GMath_Zero;
    unk_a8 = 1.f;
    unk_ac = 1.f;
    unk_10c = 0;
    unk_110 = 0;
    ColorBytes = 4;
    unk_114 = 0;
    unk_118 = 1.66f;
    unk_9c = 0;

    UClient *Client = (UClient *)Outer;
    InteractionMaster = Client->InteractionMaster;
    if (InteractionMaster) {
        Console = InteractionMaster->Console;
        InteractionMaster->eventAddInteraction(NAME_EngineConsole, NAME_ConsoleClass, this);
    }
}

// UPlayer::~UPlayer
UPlayer::~UPlayer()
{
    ConditionalDestroy();
}

// UViewport::~UViewport
UViewport::~UViewport()
{
    ConditionalDestroy();
}

// UViewport::Serialize: a line of output becomes a message, shown for as many seconds as the
// event's number.
void UViewport::Serialize(const TCHAR *Text, EName Event)
{
    if (InteractionMaster) {
        FString Msg(Text);
        InteractionMaster->MasterProcessMessage(Msg, Event);
    }
}

// UViewport::ReadInput: a delta of -1 leaves the devices alone.
void UViewport::ReadInput(FLOAT DeltaSeconds)
{
    if (DeltaSeconds != -1.f)
        UpdateInput(0, DeltaSeconds);
    Input->ReadInput(DeltaSeconds, *GLog);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Viewport(void *Storage)
{
    Escape((void *)&GMath_Zero);
    Escape(new (Storage) UViewport);
}

// Context for the link, never a unit of its own. The bodies follow the recorded units in
// engine/interaction_master_more.cpp, engine/viewport_lifetime.cpp,
// engine/interaction_master_more_2.cpp and geometric/spark_data_array.cpp.

// The link reads the functions below as context. Other sources record them.

#define NAME_AddInteraction ((EName)0x13f4)
#define NAME_Process_Message ((EName)0x1404)

// UInteractionMaster::eventAddInteraction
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

// template  TArray::TArray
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

// template  TArray &TArray::operator=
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

// UInteractionMaster::eventProcess_Message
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

// UInteractionMaster::MasterProcessMessage
void UInteractionMaster::MasterProcessMessage(const FString &Msg, FLOAT MsgLife)
{
    eventProcess_Message(Msg, MsgLife, GlobalInteractions);
    for (INT i = 0; i < Client->Viewports.ArrayNum; i++)
        eventProcess_Message(Msg, MsgLife, Client->Viewports(i)->LocalInteractions);
    for (INT j = 0; j < GlobalInteractions.ArrayNum; j++)
        if (GlobalInteractions(j)->bNativeEvents)
            GlobalInteractions(j)->NativeMessage(Msg, MsgLife);
}

// Retail folds these with the arrays of other elements of their size.
template <> __declspec(noinline) TArray<UInteraction *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(UInteraction *));
}
template <> __declspec(noinline) TArray<FViewportRecord>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FViewportRecord));
}

// FViewportRecords::FViewportRecords
__declspec(noinline) FViewportRecords::FViewportRecords() : TArray<FViewportRecord>(4)
{
    Data = GMalloc->Malloc(ArrayMax * sizeof(FViewportRecord), L"operator<<(TArray)");
}
