// versus_mgm_contents.h -- what the children of a Magma area show
//
// Class and member names are invented unless a comment says otherwise. The methods for the events
// of a widget have the names of the library's own table (versus_mgm_handlers.h).
#ifndef VERSUS_MGM_CONTENTS_H
#define VERSUS_MGM_CONTENTS_H

#include "versus_mgm_children.h"
#include <map>
#include <string.h>
#include "versus_mgm_memory.h"

// What GetType gives: an index into the library's name table 2.
enum EMgmContentType {
    MGMCONTENT_Area,
    MGMCONTENT_Button,
    MGMCONTENT_CheckBox,
    MGMCONTENT_RadioButton,
    MGMCONTENT_Image,
    MGMCONTENT_Movie,
    MGMCONTENT_Text,
    MGMCONTENT_EditBox,
    MGMCONTENT_List,
    MGMCONTENT_Placeholder,
    MGMCONTENT_Slider
};

// Whether a type of content fills the rectangle of its own keyframe.
bool HasRectKeyframe(INT Type);

// What a child shows. It owns its keyframe. Vtable at VA 0x10bf0e60.
class MgmContent : public MgmInterface {
public:
    MgmContent() : Keyframe(0) {}
    virtual ~MgmContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw() = 0;
    virtual INT GetType() const = 0;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void SetPlaying(bool bValue) {}
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds) {}
    virtual void SetTime(FLOAT Seconds) {}
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseDblClick(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseMove(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseEnter(MgmWidget &Widget);
    virtual bool OnMouseLeave(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT Place) {}
    virtual bool IsDragging() { return false; }
    virtual MgmPoint GetAnchor();

    MgmKeyframe *GetKeyframe() const { return Keyframe; }

    MgmKeyframe *Keyframe;
};

// How a text is aligned: an index into the library's name table 3.
enum EMgmTextAlignment {
    MGMALIGN_Left,
    MGMALIGN_Center,
    MGMALIGN_Right,
    MGMALIGN_Justified
};

// Told of a text as it is drawn, so that it can change the keyframe of each line.
class MgmTextObserver {
public:
    virtual void BeginText(MgmTextKeyframe &Key);
    virtual void BeginParagraph(MgmTextKeyframe &Key);
    virtual void BeginLine(MgmTextKeyframe &Key);
};

// The number of characters in one line of a text.
INT GetLineLength(const TCHAR *Text, INT Line);

// A line or a block of text. 0x1c bytes; vtable at VA 0x10bf1bf0.
class MgmText : public MgmContent {
public:
    MgmText();
    virtual ~MgmText();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);

    MgmTextKeyframe *GetKeyframe() const { return static_cast<MgmTextKeyframe *>(Keyframe); }
    FLOAT GetScale() const;
    FLOAT GetSpacing() const;
    INT GetIndent(const TCHAR *Line) const;
    INT CountLines(const MagmaWideString &String) const;
    FLOAT GetSpaceWidth(const MagmaWideString &String, INT Index);
    INT Wrap(MagmaWideString &String) const;
    INT Shorten(MagmaWideString &String) const;
    void Measure(MgmImageRegion &Bounds) const;

    // Drops the text unless a name in the menu file gave it.
    void ClearText();
    void SetText(const TCHAR *InText)
    {
        Text = InText;
        bNamedText = false;
    }
    void SetBold(bool bValue) { bBold = bValue; }
    void SetItalics(bool bValue) { bItalics = bValue; }
    void SetUnderlined(bool bValue) { bUnderlined = bValue; }
    void SetWrapping(bool bValue) { bWrapping = bValue; }
    void SetClipping(bool bValue) { bClipping = bValue; }
    void SetEllipsis(bool bValue) { bEllipsis = bValue; }
    void SetAutoSized(bool bValue) { bAutoSized = bValue; }

    // The allocation looks at the class name: a name with a backslash in it would get 0xe4
    // bytes. This one has none.
    static void *operator new(unsigned int Bytes)
    {
        if (strchr("magma::Text", '\\'))
            Bytes = 0xe4;
        return MagmaMalloc(Bytes, 0);
    }
    static void operator delete(void *Pointer) { MagmaFree(Pointer); }

    MgmFontBase *Font;
    const TCHAR *Text;
    INT Alignment : 3;
    BYTE bBold : 1;
    BYTE bUnderlined : 1;
    BYTE bItalics : 1;
    BYTE bWrapping : 1;
    BYTE bClipping : 1;
    BYTE bEllipsis : 1;
    BYTE bAutoSized : 1;
    BYTE bDrewLastLine : 1;
    BYTE bOverflowed : 1;
    BYTE bNamedText : 1;
    MgmTextObserver *Observer;
};

// A rectangle of a material. 0x10 bytes; vtable at VA 0x10bf0eb0.
class MgmImage : public MgmContent {
public:
    MgmImage();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;

    void SetMaterial(MgmMaterial *Value) { Material = Value; }
    MgmImageKeyframe *GetKeyframe() const { return static_cast<MgmImageKeyframe *>(Keyframe); }

    MgmMaterial *Material;
    INT Blending;
};

// Nothing to draw but a size. Vtable at VA 0x10bf1c48.
class MgmRectContent : public MgmContent {
public:
    MgmRectContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
};

// What a link shows in place of a child's own text or material, by the child's ID.
typedef std::map<MgmId, MagmaWideString, std::less<MgmId>,
    MagmaAllocator<std::pair<const MgmId, MagmaWideString> > > MgmTextMap;
typedef std::map<MgmId, MgmMaterial *, std::less<MgmId>,
    MagmaAllocator<std::pair<const MgmId, MgmMaterial *> > > MgmMaterialMap;

// Shows another area. 0x40 bytes; vtable at VA 0x10bf1690.
class MgmAreaContent : public MgmContent {
public:
    MgmAreaContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void SetPlaying(bool bValue);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(FLOAT Seconds);

    void SetOverrides(MgmChild *Child);
    void ClearOverrides();

    // Drops the text unless a name in the menu file gave it.
    void ClearDefaultText();
    void SetDefaultText(const TCHAR *InText)
    {
        DefaultText = InText;
        bNamedText = false;
    }

    MgmAreaLink Link;
    MgmTextMap Texts;
    MgmMaterialMap Materials;
    MgmMaterial *DefaultMaterial;
    const TCHAR *DefaultText;
    bool bNamedText;
};

// Shows an area that follows the state of its widget. 0x48 bytes; vtable at VA 0x10bf15a0.
class MgmButtonContent : public MgmAreaContent {
public:
    MgmButtonContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseEnter(MgmWidget &Widget);
    virtual bool OnMouseLeave(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT Place);

    FLOAT Time;
    bool bPlaying;
    bool bTakesInput;
};

// Vtable at VA 0x10bf0d08.
class MgmCheckBoxContent : public MgmButtonContent {
public:
    MgmCheckBoxContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetType() const;
};

class MgmRadioButtonContent : public MgmCheckBoxContent {
public:
    MgmRadioButtonContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetType() const;
};

// What one column of a line shows in place of the element's own text and material.
struct MgmTextSpan {
    const TCHAR *Text;
    MgmMaterial *Material;
};

// A class of its own: copying a line copies this through a constructor the compiler expands, which
// calls the vector's.
class MgmTextSpanVector : public std::vector<MgmTextSpan, MagmaAllocator<MgmTextSpan> > {};

struct MgmTextLine {
    MgmTextLine(const TCHAR *InText, MgmMaterial *InMaterial)
        : Material(InMaterial), Time(0.0f), bPlaying(true)
    {
        Text = InText;
    }

    const TCHAR *Text;
    MgmMaterial *Material;
    MgmTextSpanVector Spans;
    FLOAT Time;
    bool bPlaying;
};

typedef std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> > MgmTextLineVector;

// Where the pointer can be in a list besides a line's number.
enum EMgmListPart {
    MGMLIST_None = -1,
    MGMLIST_Up = -2,
    MGMLIST_Down = -3
};

enum EMgmListPlace {
    MGMLINE_Given,
    MGMLINE_First,
    MGMLINE_Last
};

// The lines on screen: how many, and the first.
struct MgmLineRange {
    MgmLineRange() : Count(0), First(0) {}

    INT Count, First;
};

// A scrolling list: lines that share one item area, between an up and a down button. 0xb4 bytes;
// vtable at VA 0x10bf1450.
class MgmList : public MgmContent {
public:
    MgmList(BYTE bInCentered, BYTE bInShowSelection, BYTE bInKeepSelection);
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseMove(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseLeave(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT Place);
    virtual MgmPoint GetAnchor();

    INT GetLineCount() const { return Lines.size(); }
    bool IsLine(INT Line) const { return Line >= 0 && Line <= (INT)Lines.size() - 1; }

    // The state the shared item area takes for a line.
    INT GetLineState(INT Line) const
    {
        if (Line == Pressed)
            return 1;
        if (Line == Hovered)
            return 4;
        if (Line == Selected && bShowSelection && (bKeepSelection || bSelecting))
            return 3;
        return 0;
    }
    void AdvancePosition(MgmPoint &Position, const MgmImageRegion &Bounds);
    void Center(MgmImageRegion &Bounds);
    void Layout();
    bool PreviousColumn();
    bool NextColumn();
    void RefreshUp();
    void RefreshDown();
    void RefreshLine(INT Line, INT Place);
    void RefreshPart(INT Part);
    void SetSelectionFlags(BYTE bInShowSelection, BYTE bInKeepSelection);
    void TickElement(INT Line, INT InColumn, INT Element);
    void DrawLine(INT Line, const MgmPositionKeyframe &Position);
    void Select(INT Line, bool bForce);
    bool SelectPrevious();
    bool SelectNext();
    bool SelectFirst();
    bool SelectLast();
    void SetHovered(INT Part);
    void SetPressed(INT Part);
    INT FindLine(const MgmPoint &Position) const;

    // The part of the list under a point: a line, a button or nothing.
    INT FindPart(const MgmPoint &Position) const;
    INT AddLine(const TCHAR *Text, MgmMaterial *Material);
    void Clear();

    FLOAT UpTime, DownTime;
    bool bUpPlaying, bDownPlaying;
    MgmAreaLink Item, Up, Down;
    INT VisibleCount;
    INT Selected, Pressed, Hovered;
    INT Orientation;
    MgmTextLineVector Lines;
    std::vector<MgmId, MagmaAllocator<MgmId> > Columns;
    BYTE bEnabled : 1;
    BYTE bShowSelection : 1;
    BYTE bKeepSelection : 1;
    BYTE bCentered : 1;
    BYTE bSelecting : 1;
    BYTE bUnk_20 : 1;
    BYTE unk_85[3];
    MgmImageRegion UpBounds, ItemBounds, DownBounds;
    MgmLineRange Shown;
    INT DrawnLine, Column;
    bool bWholeLine;
};

enum EMgmSliderPart {
    MGMSLIDER_None,
    MGMSLIDER_Header,
    MGMSLIDER_Footer,
    MGMSLIDER_Knob,
    MGMSLIDER_Handle
};

// A knob the player drags between two ends. Vtable at VA 0x10bf15f0.
class MgmSlider : public MgmContent {
public:
    MgmSlider();
    virtual ~MgmSlider();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseMove(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseLeave(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT Place);
    virtual bool IsDragging();
    virtual MgmPoint GetAnchor();

    INT GetNearestValue() const { return INT(Value + 0.5f); }
    __forceinline bool IsReversed() const
    {
        return (Orientation == 1 && Order == 0) || (Orientation == 0 && Order == 1);
    }
    bool IsBelowMax() const;
    bool IsAboveMin() const;
    bool CanMoveHeader() const;
    bool CanMoveFooter() const;
    void UpdateHeader();
    void UpdateFooter();
    void UpdateKnob();
    void UpdateHandle();
    void UpdatePart(INT Part);
    void Layout();
    void SetRange(INT InMin, INT InMax);
    void SetSnapping(bool bValue) { bSnapping = bValue; }
    void SetWholeValue(INT NewValue);
    void SetValue(FLOAT NewValue);
    void DragTo(const MgmPoint &Position);
    INT FindPart(const MgmPoint &Position) const;
    void Increase();
    void Decrease();
    void SetHoverPart(INT Part);
    void SetPressedPart(INT Part);

    FLOAT HeaderTime;
    FLOAT FooterTime;
    FLOAT KnobTime;
    FLOAT HandleTime;
    MgmAreaLink Header;
    MgmAreaLink Footer;
    MgmAreaLink Knob;
    MgmAreaLink Handle;
    INT RangeMin;
    INT RangeMax;
    FLOAT Value;
    INT Margin;
    INT PressedPart;
    INT HoverPart;
    INT Orientation;
    INT Order;
    MgmImageRegion HeaderBounds;
    MgmImageRegion FooterBounds;
    MgmImageRegion KnobBounds;
    MgmImageRegion HandleBounds;
    bool HeaderPlaying;
    bool FooterPlaying;
    bool KnobPlaying;
    bool HandlePlaying;
    BYTE bFocused : 1;
    BYTE bEnabled : 1;
    BYTE bDragging : 1;
    BYTE bSnapping : 1;
    BYTE bEndsChanged : 1;
};

// A text the player types into: a background, a caret and the text being edited. Vtable at VA
// 0x10bf1640.
class MgmTextEntry : public MgmContent {
public:
    MgmTextEntry();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseEnter(MgmWidget &Widget);
    virtual bool OnMouseLeave(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT Place);

    MgmChild *FindLabel() const;
    void PlaceCaret(MgmWidget &Widget, const MgmPoint &Position);
    void BeginEdit();
    void EndEdit(bool bRestore);

    FLOAT Time;
    bool bPlaying;
    MgmAreaLink Background;
    MgmAreaLink Caret;
    MagmaWideString Text;
    short Limit;
    short CaretIndex;
    bool bEditing;
    MagmaWideString SavedText;
};

#endif
