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
    Canvas = (UCanvas *)StaticConstructObject(CanvasClass, GObjTransientPkg, NAME_None, 0, 0,
                                              GError, 0);
    Canvas->Init(this);
    UClass *InputClass = StaticLoadClass(UInput::StaticClass(), 0, NAME_Engine, NAME_None,
                                         NAME_Input, 0, 1, 0);
    Input = (UInput *)StaticConstructObject(InputClass, GObjTransientPkg, NAME_None, 0, 0,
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
