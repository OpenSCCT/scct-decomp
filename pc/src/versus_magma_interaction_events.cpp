// versus_magma_interaction_events.cpp -- what the menus' interaction does with drawing and keys
//
// The object was compiled with /GL and linked with /LTCG. The names of the methods are invented.
#include "versus_texture_layout.h"
#include "versus_interaction_types.h"
#include "versus_magma_interaction.h"
#include "versus_mgm_menu_system.h"
#include "versus_render_interface.h"

enum EInputAction { IST_None = 0, IST_Press = 1, IST_Hold = 2, IST_Release = 3 };

class FCanvasUtil {
public:
    void BeginBatch();
    void FlushBatch();

    BYTE unk_0[0x10];
    FRenderInterface *RI;                       // 0x10
};

// Engine.Canvas, with the members the menus touch.
class UCanvas : public UObject {
public:
    BYTE unk_28[0x3c - 0x28];
    FLOAT CurX, CurY;                           // 0x3c
    FLOAT Z;
    BYTE Style;                                 // 0x48
    BYTE unk_49[0x7c - 0x49];
    FCanvasUtil *pCanvasUtil;                   // 0x7c
};

// What the engine keeps at +0x44: it sees a key before the menus do. Its name is not known.
class UEnginePart_44 : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL InputEvent(INT Key, INT Action, FLOAT Delta);
};

class UGameEngine : public UObject {
public:
    BYTE unk_28[0x44 - 0x28];
    UEnginePart_44 *unk_44;
};

extern UGameEngine *GEngine;

// Turns a key of the engine into a key of the menus; 0 if they have no use for it.
UBOOL MapKeyCode_10c310(INT Key, DWORD *Out);

// UMagmaInteraction::NativePostRender
void UMagmaInteraction::NativePostRender(UCanvas *Canvas)
{
    Canvas->Style = 1;
    Canvas->CurX = 0.f;
    Canvas->CurY = 0.f;
    DrawPages(Canvas);
}

// UMagmaInteraction::Serialize
void UMagmaInteraction::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    GMgmMenuSystem->Serialize(Ar);
}

// UMagmaInteraction::DrawPages
void UMagmaInteraction::DrawPages(UCanvas *Canvas)
{
    Canvas->pCanvasUtil->BeginBatch();
    Canvas->pCanvasUtil->RI->Clear(0, FColor(0, 0, 0, 255), 1, 1.f, 0, 0);
    GMgmMenuSystem->Pages.Draw();
    FCanvasUtil *CanvasUtil = Canvas->pCanvasUtil;
    CanvasUtil->FlushBatch();
    CanvasUtil->RI->PopState();
}

// UMagmaInteraction::InputEvent
UBOOL UMagmaInteraction::InputEvent(INT Key, INT Action, FLOAT Delta)
{
    if (GEngine->unk_44->InputEvent(Key, Action, Delta))
        return 1;
    if (bInHud)
        return 0;
    switch (Action) {
    case IST_Press:
        return KeyPressed(Key, Delta);
    case IST_Hold:
        return KeyHeld(Key, Delta);
    case IST_Release:
        return KeyReleased(Key, Delta);
    default:
        return 0;
    }
}

// UMagmaInteraction::KeyHeld: the arrow keys repeat.
UBOOL UMagmaInteraction::KeyHeld(INT Key, FLOAT Delta)
{
    FMagmaManager *System = GMgmMenuSystem;
    if (System->Pages.Entries.size() && MapKeyCode_10c310(Key, (DWORD *)&Key) && Key >= MGMKEY_Left
        && Key <= MGMKEY_Down) {
        MgmKeyEvent Event;
        Event.Key = Key;
        Event.Character = 0;
        System->Pages.KeyDown(Event);
        return 1;
    }
    return 0;
}

// UMagmaInteraction::KeyReleased
UBOOL UMagmaInteraction::KeyReleased(INT Key, FLOAT Delta)
{
    FMagmaManager *System = GMgmMenuSystem;
    if (System->Pages.Entries.size() && MapKeyCode_10c310(Key, (DWORD *)&Key)) {
        MgmKeyEvent Event;
        Event.Key = Key;
        Event.Character = 0;
        System->Pages.KeyUp(Event);
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the units: an object that is made emits the vtable, which
// keeps the virtual methods on the standard convention.
void Escape(void *);
void Driver_magma_interaction()
{
    Escape(&GEngine);
    Escape(new UMagmaInteraction);
}
