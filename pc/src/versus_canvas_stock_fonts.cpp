// versus_canvas_stock_fonts.cpp -- UCanvas: attaching to a viewport and loading the stock fonts
#include "versus_core_objects.h"

// The names the engine package registers. The values are retail's; the names follow their use.
#define NAME_Engine ((EName)0x183)
#define NAME_DefaultFont ((EName)0xda)
#define ANY_PACKAGE ((UObject *)-1)

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void operator delete(void *Ptr, const TCHAR *Tag) { GMalloc->Free(Ptr); }

class FRenderTarget {
public:
    virtual unsigned __int64 GetCacheId();
};

class FRenderInterface;

class UFont : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UViewport : public UObject {
public:
    BYTE unk_28[0xe4 - 0x28];
    FRenderTarget RenderTarget;
    BYTE unk_e8[0x140 - 0xe8];
    FRenderInterface *RI;
};

class FCanvasUtil {
public:
    BYTE unk_0[0xa8];

    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI);
};

class UCanvas : public UObject {
public:
    BYTE unk_28[0x60 - 0x28];
    UFont *TinyFont, *SmallFont, *MedFont;
    FName TinyFontName, SmallFontName, MedFontName;
    UViewport *Viewport;
    FCanvasUtil *pCanvasUtil;

    void Init(UViewport *InViewport);
};

// The object the names lead to, as a T. A macro, because retail builds the name arguments in place.
#define LoadObject(T, Outer, PackageName, GroupName, Name, Filename, LoadFlags, Sandbox) \
    Cast<T>(UObject::StaticLoadObject(T::StaticClass(), Outer, PackageName, GroupName, Name, \
        Filename, LoadFlags, Sandbox))

// UCanvas::Init
void UCanvas::Init(UViewport *InViewport)
{
    Viewport = InViewport;
    pCanvasUtil = new(L"new") FCanvasUtil(&Viewport->RenderTarget, Viewport->RI);

    TinyFont = LoadObject(UFont, 0, NAME_Engine, NAME_None, TinyFontName, 0, 2, 0);
    if (!TinyFont) {
        GWarn->Logf(L"Could not load stock Tiny font %s", *TinyFontName);
        TinyFont = FindObject<UFont>(ANY_PACKAGE, NAME_Engine, NAME_None, NAME_DefaultFont);
    }
    SmallFont = LoadObject(UFont, 0, NAME_Engine, NAME_None, SmallFontName, 0, 2, 0);
    if (!SmallFont) {
        GWarn->Logf(L"Could not load stock Small font %s", *SmallFontName);
        SmallFont = FindObject<UFont>(ANY_PACKAGE, NAME_Engine, NAME_None, NAME_DefaultFont);
    }
    MedFont = LoadObject(UFont, 0, NAME_Engine, NAME_None, MedFontName, 0, 2, 0);
    if (!MedFont) {
        GWarn->Logf(L"Could not load stock Medium font %s", *MedFontName);
        MedFont = FindObject<UFont>(ANY_PACKAGE, NAME_Engine, NAME_None, NAME_DefaultFont);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_CanvasInit(UCanvas *Canvas, UViewport *Viewport)
{
    Canvas->Init(Viewport);
    Canvas[1].Init(Viewport + 1);
}
