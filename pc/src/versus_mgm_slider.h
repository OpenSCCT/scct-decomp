// versus_mgm_slider.h -- areas, area links and the slider of the Magma menu library
#ifndef VERSUS_MGM_SLIDER_H
#define VERSUS_MGM_SLIDER_H

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// The CRC32 of a lowercase name, or zero. Built and copied as an object, not as a number.
class MgmId {
public:
    MgmId() : Value(0) {}
    MgmId(const MgmId &Other) : Value(Other.Value) {}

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

// The animated state of one child. The virtual members are named in versus_mgm_keyframes.h.
class MgmKeyframe {
public:
    MgmKeyframe() : Rotation(0.0f), StateColor(0xffffffff) {}
    virtual ~MgmKeyframe();

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmPositionKeyframe : public MgmKeyframe {
public:
    MgmPositionKeyframe() { Position.X = 0; Position.Y = 0; }
    virtual ~MgmPositionKeyframe();

    MgmPoint Position;
};

// A named timeline of children.
class MgmArea {
public:
    MgmArea();
    virtual ~MgmArea();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Tick(FLOAT DeltaSeconds);
    virtual void Reset();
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
    virtual void TimingSlot1();
    virtual void Advance(FLOAT *Seconds, bool *Playing, MgmArea *Area, FLOAT DeltaSeconds);
    virtual void Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void TimingSlot4();
    virtual bool GetsPlaying();
};

class MgmTimingTable {
public:
    MgmTiming *GetTiming(INT Index);

private:
    MgmTiming *Timings[1];
};

extern MgmTimingTable *GMgmTimings;

class MgmFile;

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

// What a child of an area shows.
class MgmContent {
public:
    MgmContent() : Keyframe(0) {}
    virtual ~MgmContent();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Draw();
    virtual void Reset();
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void SetPlaying(BYTE Value);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(FLOAT Seconds);

    MgmKeyframe *Keyframe;
};

enum EMgmSliderPart {
    MGMSLIDER_None,
    MGMSLIDER_Header,
    MGMSLIDER_Footer,
    MGMSLIDER_Knob,
    MGMSLIDER_Handle
};

struct MgmMouseEvent {
    INT Button;
    MgmPoint Position;
};

// The widget that owns the content and hears about its changes.
class MgmWidget {
public:
    virtual void WidgetSlot0();
    virtual void WidgetSlot1();
    virtual void WidgetSlot2();
    virtual void WidgetSlot3();
    virtual void WidgetSlot4();
    virtual void ContentChanged();

    void MouseReleased(const MgmMouseEvent &Event);
    void MouseMoved(const MgmMouseEvent &Event);
    void MouseLeft();
};

class MgmSlider : public MgmContent {
public:
    MgmSlider();
    virtual ~MgmSlider();
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);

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
    MgmPoint GetPointerPosition();
    bool OnMouseReleased(MgmWidget &Widget, const MgmMouseEvent &Event);
    bool OnMouseMoved(MgmWidget &Widget, const MgmMouseEvent &Event);
    bool OnMouseLeft(MgmWidget &Widget);
    void SetRange(INT InMin, INT InMax);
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
    BYTE bLoops : 1;
    BYTE bEnabled : 1;
    BYTE bDragging : 1;
    BYTE bSnapping : 1;
    BYTE bUnk_10 : 1;
};

#endif
