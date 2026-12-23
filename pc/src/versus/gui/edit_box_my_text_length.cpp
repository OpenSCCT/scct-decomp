// Work item 0143: Versus RVA 0x15ca90-0x15cb2e.
// UGUIEditBox vtable slot 43 (0x15ca90).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../canvas/font.h"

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

// Out-of-line helper at retail 0x1009d0. Compiled with /GL so LTCG passes
// InFont in ECX, Text in EAX, and (this, ScaleX, ScaleY, &XL, &YL) on the stack.
void UCanvas::StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text)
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

    UFont *eventGetFont(INT XRes)
    {
        UGUIFont_eventGetFont_Parms Parms;
        Parms.ReturnValue = 0;
        Parms.XRes = XRes;
        ProcessEvent(FindFunctionChecked(NAME_GetFont), &Parms);
        return Parms.ReturnValue;
    }
};

class UGUIStyles : public UGUI {
public:
    BYTE      unk_2c[0x58];
    UGUIFont *Fonts[5];     // 0x84
};

class UGUIComponent : public UGUI {
public:
    virtual ~UGUIComponent();
    virtual void PreDraw();
    virtual void Draw();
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
    virtual INT  MyTextLength(UCanvas *Canvas);

    BYTE        MenuOwner[0x4];
    BYTE        MenuState;  // 0x30
    BYTE        unk_31[0x3];
    FString     IniDefault;
    FString     StyleName;
    BYTE        unk_4c[0x18];
    FString     Hint;
    BYTE        unk_70[0x2c];
    UGUIStyles *Style;      // 0x9c
    BYTE        unk_a0[0xf0];
};

class UGUIButton : public UGUIComponent {
public:
    virtual ~UGUIButton();

    BYTE    CaptionLeft[0x4];
    FString Caption;
    BYTE    unk_1a0[0x10];
};

class UGUIEditBox : public UGUIButton {
public:
    UGUIEditBox() {}
    virtual ~UGUIEditBox();
    virtual INT MyTextLength(UCanvas *Canvas);

    FString TextStr;        // 0x1b0
    FString AllowedCharSet;
    BYTE    unk_1c8[0x40];
};

// RVA 0x15ca90: UGUIEditBox::MyTextLength
INT UGUIEditBox::MyTextLength(UCanvas *Canvas)
{
    if (!Style)
        return 0;

    INT XL, YL;
    UFont *Font = Style->Fonts[MenuState]->eventGetFont(Canvas->SizeX);
    Canvas->StrLen(Font, 1.0f, 1.0f, XL, YL, *TextStr);
    return XL;
}

// Scaffolding for the LTCG link of 0x15ca90, not part of the unit.
inline void *operator new(unsigned int, void *Ptr) { return Ptr; }
void Escape(void *);
INT Driver_15ca90(void *Mem, UGUIEditBox *Box, UCanvas *Canvas, UFont *Font, const TCHAR *Text)
{
    Escape(new(Mem) UGUIEditBox);
    INT XL, YL;
    Canvas->StrLen(Font, 1.0f, 1.0f, XL, YL, Text);
    Escape(&XL);
    Escape(&YL);
    return Box->MyTextLength(Canvas);
}
