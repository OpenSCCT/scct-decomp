// w4_item_0145.cpp -- Versus RVA 0x15d390 (UGUIList::PreDraw)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../canvas/font.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appFloor(FLOAT F)
{
    return (INT)floor(F);
}

struct FGuid;
class UFunction;

struct FCharRemapPair {
    INT   HashNext;
    TCHAR Key;
    TCHAR Value;
};

#include "../canvas/canvas.h"
#include "../canvas/character_map_find.h"
#include "../canvas/font_char_size.h"

class UGUI : public UObject {
public:
    virtual ~UGUI();

    BYTE Controller[0x4];
};

struct UGUIFont_eventGetFont_Parms {
    INT    XRes;
    UFont *ReturnValue;
};

class UGUIFont : public UGUI {
public:
    virtual ~UGUIFont();

    UFont *eventGetFont(INT XRes);
};

class UGUIStyles : public UGUI {
public:
    BYTE      unk_2c[0x58];
    UGUIFont *Fonts[5];     // 0x84
};

class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();
    virtual void PreDraw(UCanvas *Canvas);
    virtual void Draw(UCanvas *Canvas);
    virtual void PerformHitTest();
    virtual void UpdateBounds();
    virtual void ActualWidth();
    virtual void ActualHeight();
    virtual void ActualLeft();
    virtual void ActualTop();
    virtual void SaveCanvasState();
    virtual void RestoreCanvasState();
    virtual void UnderCursor();
    virtual void VirtualSlot33();
    virtual void MousePressed();
    virtual void MouseReleased();
    virtual void VirtualSlot36();
    virtual void NativeKeyType();
    virtual void NativeKeyEvent();
    virtual void SetDims();
    virtual void CloneDims();
    virtual void SpecialHit();
    virtual void NativeInvalidate();
    virtual void MyTextLength();

    BYTE        MenuOwner[0x4];
    BYTE        MenuState;          // 0x30
    BYTE        unk_31[0x3];
    FString     IniDefault;
    FString     StyleName;
    BYTE        unk_4c[0x10];
    BITFIELD    bBoundToParent : 1;
    BITFIELD    bScaleToParent : 1;
    BITFIELD    bHasFocus : 1;
    BITFIELD    bVisible : 1;       // 0x5c bit 3
    BYTE        FocusInstead[0x4];
    FString     Hint;
    FLOAT       WinTop;             // 0x70
    FLOAT       WinLeft;            // 0x74
    FLOAT       WinWidth;           // 0x78
    FLOAT       WinHeight;          // 0x7c
    BYTE        unk_80[0x1c];
    UGUIStyles *Style;              // 0x9c
    FLOAT       Bounds[4];          // 0xa0
    FLOAT       ClientBounds[4];    // 0xb0
    BYTE        unk_c0[0xd0];
};

class UGUIListBase : public UGUIComponent {
public:
    virtual ~UGUIListBase();
    virtual void DrawItem();

    BYTE unk_190[0x18];
    INT  ItemsPerPage;              // 0x1a8
    INT  ItemHeight;                // 0x1ac
    BYTE unk_1b0[0x20];
};

class UGUIVertList : public UGUIListBase {
public:
    virtual ~UGUIVertList();
};

class UGUIList : public UGUIVertList {
public:
    UGUIList() {}
    virtual ~UGUIList();
    virtual void PreDraw(UCanvas *Canvas);

    BYTE unk_1d0[0x1c];
};

// UGUIList::PreDraw (RVA 0x15d390)
void UGUIList::PreDraw(UCanvas *Canvas)
{
    if (!bVisible || !Style)
        return;

    UGUIComponent::PreDraw(Canvas);

    Canvas->Font = Style->Fonts[MenuState]->eventGetFont(Canvas->SizeX);
    if (!Canvas->Font)
        return;

    INT XL, YL;
    Canvas->StrLen(Canvas->Font, 1.0f, 1.0f, XL, YL, L"WQ,2");
    ItemHeight = YL;
    ItemsPerPage = appFloor((ClientBounds[3] - ClientBounds[1]) / YL);
}

// Scaffolding for the LTCG link of 0x15d390, not part of the unit.
#pragma auto_inline(off)
void UCanvas::StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
                            INT &XL, INT &YL, const TCHAR *Text)
{
    XL = 0;
    YL = 0;
    if (!InFont) {
        InFont = Font;
        if (!InFont)
            return;
    }
    for (INT i = 0; Text[i]; i++) {
        INT W, H;
        InFont->GetCharSize(Text[i], W, H);
        if (Text[i + 1])
            W += InFont->Kerning;
        XL += (INT)(W * ScaleX);
        INT ScaledH = (INT)(H * ScaleY);
        if (YL < ScaledH)
            YL = ScaledH;
    }
}

UFont *UGUIFont::eventGetFont(INT XRes)
{
    UGUIFont_eventGetFont_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.XRes = XRes;
    ProcessEvent(FindFunctionChecked(NAME_GetFont), &Parms);
    return Parms.ReturnValue;
}
#pragma auto_inline(on)

inline void *operator new(unsigned int, void *Ptr) { return Ptr; }
void Escape(void *);
void Driver_15d390(void *Mem, UGUIList *List, UCanvas *Canvas, UGUIFont *GuiFont,
                   UFont *Font, INT XRes, const TCHAR *Text)
{
    Escape(new(Mem) UGUIList);
    Escape(GuiFont->eventGetFont(XRes));
    INT XL, YL;
    Canvas->StrLen(Font, 1.0f, 1.0f, XL, YL, Text);
    Escape(&XL);
    Escape(&YL);
    List->PreDraw(Canvas);
}
