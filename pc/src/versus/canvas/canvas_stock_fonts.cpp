// canvas_stock_fonts.cpp -- UCanvas: attaching to a viewport and loading the stock fonts
#include "../object/objects.h"
#include "../math/core_math.h"
#include "../core/name.h"
#include "font.h"
#include "../materials/base_texture.h"
#include "canvas_util.h"

// The names the engine package registers. The values are retail's; the names follow their use.
#define ANY_PACKAGE ((UObject *)-1)

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void operator delete(void *Ptr, const TCHAR *Tag) { GMalloc->Free(Ptr); }

class FRenderInterface;

#include "../render/render_targets.h"

class UViewport : public UObject {
public:
    BYTE unk_28[0xe4 - 0x28];
    FViewportRenderTarget RenderTarget;
    BYTE unk_f4[0x140 - 0xf4];
    FRenderInterface *RI;
};

#include "canvas.h"

// The object the names lead to, as a T. A macro, because retail builds the name arguments in place.
#define LoadObject(T, Outer, PackageName, GroupName, Name, Filename, LoadFlags, Sandbox) \
    Cast<T>(UObject::StaticLoadObject(T::StaticClass(), Outer, PackageName, GroupName, Name, \
        Filename, LoadFlags, Sandbox))

// UCanvas::Init
void UCanvas::Init(UViewport *InViewport)
{
    Viewport = InViewport;
    pCanvasUtil = new(L"new") FCanvasUtil(&Viewport->RenderTarget, Viewport->RI);

    TinyFont = LoadObject(UFont, 0, NAME_GUIFont, NAME_None, TinyFontName, 0, 2, 0);
    if (!TinyFont) {
        GWarn->Logf(L"Could not load stock Tiny font %s", *TinyFontName);
        TinyFont = FindObject<UFont>(ANY_PACKAGE, NAME_GUIFont, NAME_None, NAME_GUIDefaultFont);
    }
    SmallFont = LoadObject(UFont, 0, NAME_GUIFont, NAME_None, SmallFontName, 0, 2, 0);
    if (!SmallFont) {
        GWarn->Logf(L"Could not load stock Small font %s", *SmallFontName);
        SmallFont = FindObject<UFont>(ANY_PACKAGE, NAME_GUIFont, NAME_None, NAME_GUIDefaultFont);
    }
    MedFont = LoadObject(UFont, 0, NAME_GUIFont, NAME_None, MedFontName, 0, 2, 0);
    if (!MedFont) {
        GWarn->Logf(L"Could not load stock Medium font %s", *MedFontName);
        MedFont = FindObject<UFont>(ANY_PACKAGE, NAME_GUIFont, NAME_None, NAME_GUIDefaultFont);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_CanvasInit(UCanvas *Canvas, UViewport *Viewport)
{
    Canvas->Init(Viewport);
    Canvas[1].Init(Viewport + 1);
}
