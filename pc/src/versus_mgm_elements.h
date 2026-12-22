// versus_mgm_elements.h -- areas, their elements and the contents of the Magma menu library
#ifndef VERSUS_MGM_ELEMENTS_H
#define VERSUS_MGM_ELEMENTS_H

#include "versus_mgm_heap.h"
#include "versus_mgm_reference.h"
#include "unreal_types.h"

// The CRC32 of a lowercase name, or zero. Built and copied as an object, not as a number.
class MgmId {
public:
    MgmId() : Value(0) {}
    MgmId(const MgmId &Other) : Value(Other.Value) {}
    bool operator<(const MgmId &Other) const { return Value < Other.Value; }

    DWORD Value;
};

// The Magma library's heap: the engine allocator with its default tag.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void operator delete(void *Pointer)
{
    MagmaFree(Pointer);
}

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}
    MgmPoint(short InX, short InY) : X(InX), Y(InY) {}

    short X, Y;
};

struct MgmImageRegion {
    MgmImageRegion() : Left(0), Right(0), Top(0), Bottom(0) {}
    MgmImageRegion(short InLeft, short InRight, short InTop, short InBottom)
        : Left(InLeft), Right(InRight), Top(InTop), Bottom(InBottom) {}

    INT GetWidth() const { return Right - Left; }
    INT GetHeight() const { return Bottom - Top; }
    void Translate(INT DeltaX, INT DeltaY)
    {
        Left += DeltaX;
        Right += DeltaX;
        Top += DeltaY;
        Bottom += DeltaY;
    }
    bool Contains(const MgmPoint &Point) const
    {
        return Point.X >= Left && Point.X <= Right && Point.Y >= Top && Point.Y <= Bottom;
    }
    void MoveTo(INT X, INT Y);
    void SetUnion(const MgmImageRegion &First, const MgmImageRegion &Second);

    short Left, Right, Top, Bottom;
};

class MgmVisitor;
class MgmChild;

// Anything a list owns: only the destructor is virtual here.
class MgmInterface {
public:
    virtual ~MgmInterface() {}
};

// The animated state of one child. The virtual members are named in versus_mgm_keyframes.h.
class MgmKeyframe {
public:
    MgmKeyframe() : Rotation(0.0f), StateColor(0xffffffff) {}
    virtual ~MgmKeyframe() {}
    virtual void KeyframeSlot1();
    virtual void KeyframeSlot2();
    virtual void CopyFrom(const MgmKeyframe *Other);
    virtual void KeyframeSlot4();
    virtual void GetPosition(MgmPoint &Position) const;

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmPositionKeyframe : public MgmKeyframe {
public:
    MgmPositionKeyframe() { Position.X = 0; Position.Y = 0; }
    MgmPoint Position;
};

// A named timeline of children.
class MgmArea {
public:
    MgmArea();
    virtual ~MgmArea();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Tick(FLOAT DeltaSeconds);
    virtual void Render();
    virtual INT GetType() const;

    MgmId GetId() const;
    FLOAT GetTime() const { return Time; }
    void SetTime(FLOAT Seconds, BYTE Update);
    void SetPlaying(BYTE Value);
    void SetVisible(BYTE Value, BYTE IncludeChildren);
    MgmImageRegion &GetBounds(MgmImageRegion &Bounds) const;

    MagmaString Name;
    MgmId Id;
    std::vector<MgmChild *, MagmaAllocator<MgmChild *> > Children;
    FLOAT Time;
    INT MillisecondsPerFrame;
    bool Playing;
    bool Visible;
};

// An area whose timeline holds one stretch per button state. StateFrames gives the first frame
// of each state.
class MgmStateArea : public MgmArea {
public:
    MgmStateArea();
    void SetState(INT State, BYTE Update, bool Play);

    std::vector<INT, MagmaAllocator<INT> > StateFrames;
};

// Decides how a linked area advances. The slots are named for what their callers use.
class MgmTiming {
public:
    virtual void TimingSlot0();
    virtual void SetPlaying(MgmArea *Area, BYTE Value);
    virtual void Advance(FLOAT *Seconds, bool *Playing, MgmArea *Area, FLOAT DeltaSeconds);
    virtual void Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(MgmArea *Area, FLOAT Seconds);
    virtual bool GetsPlaying();
};

class MgmTimingTable {
public:
    MgmTiming *GetTiming(INT Index);

private:
    MgmTiming *Timings[1];
};

extern MgmTimingTable *GMgmTimings;

// A menu file: its areas and the name it was loaded by.
class MgmFile {
public:
    BYTE unk_00[0x40];
    MagmaString Name;
};

// The names a link was read from.
struct MgmLinkNames {
    MgmLinkNames();

    MgmId AreaId;
    MagmaString FileName;
};

// A reference from one widget to an area of a menu file.
class MgmAreaLink {
public:
    MgmAreaLink();
    virtual ~MgmAreaLink();
    void SetTiming(INT Index);
    void SetArea(MgmFile *InFile, MgmArea *InArea);

    MgmTiming *Timing;
    MgmArea *Area;
    MgmFile *File;
    MgmLinkNames *Names;
};

class MgmWidget;

struct MgmMouseEvent {
    INT Button;
    MgmPoint Position;
};

// A key, or a character with no key.
struct MgmKeyEvent {
    INT Key;
    wchar_t Character;
};

// Virtual key codes. The two buttons are the library's own.
enum EMgmKey {
    MGMKEY_None = 0,
    MGMKEY_Backspace = 0x08,
    MGMKEY_Enter = 0x0d,
    MGMKEY_Escape = 0x1b,
    MGMKEY_End = 0x23,
    MGMKEY_Home = 0x24,
    MGMKEY_Left = 0x25,
    MGMKEY_Up = 0x26,
    MGMKEY_Right = 0x27,
    MGMKEY_Down = 0x28,
    MGMKEY_Delete = 0x7f,
    MGMKEY_ConfirmButton = 0x80,
    MGMKEY_CancelButton = 0x81
};

enum EMgmDirection { MGMDIR_Up, MGMDIR_Down, MGMDIR_Left, MGMDIR_Right };

enum EMgmContentType {
    MGMCONTENT_Text = 6
};

// What a child of an area shows. The slots are named for what their callers use them for.
class MgmContent {
public:
    MgmContent() : Keyframe(0) {}
    virtual ~MgmContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void SetPlaying(BYTE Value);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(FLOAT Seconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseReleased(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool ContentSlot12(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseMoved(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseEntered(MgmWidget &Widget);
    virtual bool OnMouseLeft(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT unk_08);
    virtual bool IsDragging();

    MgmKeyframe *Keyframe;
};

// Something an element does when its timeline reaches a key.
class MgmAction : public MgmInterface {
};

// A keyframe at a point of a timeline.
class MgmTimedKey : public MgmInterface {
public:
    std::vector<MgmAction *, MagmaAllocator<MgmAction *> > Actions;
    INT Frame;
    MgmKeyframe *Value;
    INT Interpolation;
};

struct MgmHandler : SharedObject {
};

typedef MgmReference<MgmHandler> MgmHandlerReference;

// One element of an area: a content and its timeline.
class MgmChild : public MgmInterface {
public:
    MgmChild(MgmContent *InContent);
    virtual ~MgmChild();
    virtual void Accept(MgmVisitor &Visitor);

    MgmId GetId() const;
    void Draw();
    void AddKey(MgmTimedKey *Key);
    void ReduceKeys();

    bool Visible;
    bool Suspended;
    MagmaString Name;
    MgmId Id;
    INT CurrentKey;
    MgmContent *Content;
    std::vector<MgmTimedKey *, MagmaAllocator<MgmTimedKey *> > Keys;
    std::vector<MgmHandlerReference, MagmaAllocator<MgmHandlerReference> > DrawHandlers;
    INT unk_50;
};

// An element that takes input.
class MgmWidget : public MgmChild {
public:
    MgmWidget(MgmContent *InContent);
    virtual ~MgmWidget();
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetState() const;
    virtual void BeginFocus(INT Direction);
    virtual void EndFocus();
    virtual bool Press();
    virtual bool Release();

    // Each tells the widget's handlers. True means one of them took the event.
    bool KeyDown(const MgmKeyEvent &Event);
    bool KeyUp(const MgmKeyEvent &Event);
    bool MousePressed(const MgmMouseEvent &Event);
    bool MouseReleased(const MgmMouseEvent &Event);
    bool MouseMoved(const MgmMouseEvent &Event);
    bool MouseEntered();
    bool MouseLeft();

    MgmWidget *MoveFocus(INT Direction);
    void SetPressed(bool Value);
    void SetHovered(bool Value);

    MagmaString NeighborNames[4];
    MgmWidget *Neighbors[4];
    BYTE bDefault : 1;
    BYTE bEnabled : 1;
    BYTE bPressed : 1;
    BYTE bFocused : 1;
    BYTE bHovered : 1;
    std::vector<MgmHandlerReference, MagmaAllocator<MgmHandlerReference> > Handlers;
};

// A widget that is on or off.
class MgmCheckButton : public MgmWidget {
public:
    MgmCheckButton(MgmContent *InContent);
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetState() const;
    virtual bool Press();
    virtual void SetChecked(bool Value);

    bool bChecked;
};

class MgmRadioButton;

typedef std::vector<MgmRadioButton *, MagmaAllocator<MgmRadioButton *> > MgmRadioButtonList;

// A check button that turns off the others it is linked to when it goes on.
class MgmRadioButton : public MgmCheckButton {
public:
    virtual void Accept(MgmVisitor &Visitor);
    virtual bool Press();
    virtual void SetChecked(bool Value);

    void ClearGroup(MgmRadioButtonList &Visited);
};

// Whether a widget is a radio button: its content is of one of three types.
bool IsRadioButton(const MgmWidget *Widget);

// The four color components of a draw call.
class FMagmaColor {
public:
    FLOAT B;
    FLOAT G;
    FLOAT R;
    FLOAT A;

    FMagmaColor() {}
    FMagmaColor(DWORD Color);
    FMagmaColor &operator*=(const FMagmaColor &Other)
    {
        B *= Other.B;
        G *= Other.G;
        R *= Other.R;
        A *= Other.A;
        return *this;
    }
};

// The state pages draw with: stacks of positions, colors and depth values, and what a link
// draws in place of an element's own text and image.
class MgmRenderState {
public:
    void CombinePosition(MgmPositionKeyframe &Result, const MgmKeyframe *Keyframe);
    void PushPosition(const MgmPositionKeyframe &Position);
    void PopPosition();
    void PushDepth();
    void PopDepth();
    void PushColor()
    {
        ++ColorCount;
        Colors[ColorCount] = Colors[ColorCount - 1];
    }
    void MultiplyColor(const FMagmaColor &Color) { Colors[ColorCount] *= Color; }
    void PopColor() { --ColorCount; }

    BYTE PositionCount;
    MgmPositionKeyframe Positions[10];
    const wchar_t *TextOverride;
    INT ImageOverride;
    short CanvasWidth;
    short CanvasHeight;
    BYTE ColorCount;
    FMagmaColor Colors[10];
};

extern MgmRenderState *GMgmRenderState;

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >
    MagmaWideString;

// What a link shows in place of an element's text or image, by element id.
typedef std::map<MgmId, MagmaWideString, std::less<MgmId>,
    MagmaAllocator<std::pair<const MgmId, MagmaWideString> > > MgmTextMap;
typedef std::map<MgmId, INT, std::less<MgmId>, MagmaAllocator<std::pair<const MgmId, INT> > >
    MgmImageMap;

// Shows another area.
class MgmAreaContent : public MgmContent {
public:
    MgmAreaContent();
    virtual void Draw();
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void SetPlaying(BYTE Value);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(FLOAT Seconds);

    void SetOverrides(MgmChild *Child);
    void ClearOverrides();

    MgmAreaLink Link;
    MgmTextMap Texts;
    MgmImageMap Images;
    INT DefaultImage;
    const wchar_t *DefaultText;
    BYTE unk_3c;
};

// Shows an area that follows the state of its widget.
class MgmButtonContent : public MgmAreaContent {
public:
    MgmButtonContent();
    virtual void Draw();
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseReleased(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseEntered(MgmWidget &Widget);
    virtual bool OnMouseLeft(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT unk_08);

    FLOAT Time;
    bool bPlaying;
    bool bTakesInput;
};

// A font, as a label uses it.
class MgmFont {
public:
    virtual void FontSlot0();
    virtual void FontSlot1();
    virtual void FontSlot2();
    virtual void FontSlot3();
    virtual INT GetCharacterWidth(wchar_t Character);
    virtual INT GetTextWidth(const wchar_t *Text);

    BYTE unk_04[0x45];
    BYTE LineHeight;
};

// A line of text.
class MgmLabel : public MgmContent {
public:
    FLOAT GetScale() const;
    INT GetIndent(const wchar_t *Text) const;

    MgmFont *Font;
};

// A text the player types into: a background, a caret and the text being edited.
class MgmTextEntry : public MgmContent {
public:
    MgmTextEntry();
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseEntered(MgmWidget &Widget);
    virtual bool OnMouseLeft(MgmWidget &Widget);
    virtual void OnStateChanged(MgmWidget &Widget, INT unk_08);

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
