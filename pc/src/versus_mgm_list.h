// versus_mgm_list.h -- the scrolling list of the Magma menu library
#ifndef VERSUS_MGM_LIST_H
#define VERSUS_MGM_LIST_H

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// The library's heap.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void operator delete(void *Pointer)
{
    MagmaFree(Pointer);
}

// The CRC32 of a lowercase name, or zero. Its destructor is why retail calls GetId instead of
// expanding it in place.
struct MgmId {
    ~MgmId() {}

    DWORD Value;
};

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}

    short X, Y;
};

struct MgmImageRegion {
    MgmImageRegion() : Left(0), Right(0), Top(0), Bottom(0) {}
    MgmImageRegion(short InLeft, short InRight, short InTop, short InBottom)
        : Left(InLeft), Right(InRight), Top(InTop), Bottom(InBottom) {}

    // An empty region at a point.
    MgmImageRegion(const MgmPoint &Point)
        : Left(Point.X), Right(Point.X), Top(Point.Y), Bottom(Point.Y) {}

    INT GetWidth() const { return Right - Left; }
    INT GetHeight() const { return Bottom - Top; }
    bool Contains(const MgmPoint &Point) const
    {
        return Point.X >= Left && Point.X <= Right && Point.Y >= Top && Point.Y <= Bottom;
    }
    void SetHeight(INT Height) { Bottom = Height + Top; }
    void SetPosition(const MgmPoint &Position);
    void SetUnion(const MgmImageRegion &First, const MgmImageRegion &Second);

    short Left, Right, Top, Bottom;
};

// The animated state of one element.
class MgmKeyframe {
public:
    MgmKeyframe() : Rotation(0.0f), StateColor(0xffffffff) {}
    virtual ~MgmKeyframe() {}
    virtual void Accept(void *Visitor);
    virtual void Interpolate(const void *Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmKeyframe &Offset);
    virtual void GetPosition(MgmPoint &Position) const;

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmPositionKeyframe : public MgmKeyframe {
public:
    MgmPositionKeyframe()
    {
        Position.X = 0;
        Position.Y = 0;
    }
    virtual ~MgmPositionKeyframe() {}

    MgmPoint Position;
};

// One element placed in an area.
class MgmElement {
public:
    MgmId GetId() const { return Id; }
    void Tick(FLOAT Seconds, FLOAT DeltaSeconds, INT MillisecondsPerFrame, BYTE Update);
    void Draw();

    BYTE unk_0[0x24];
    MgmId Id;
};

// A named timeline of elements.
class MgmArea {
public:
    virtual ~MgmArea();
    virtual void Accept(void *Visitor);
    virtual void Tick(FLOAT DeltaSeconds);
    virtual void Render();
    virtual INT GetType() const;

    FLOAT GetTime() const { return Time; }
    MgmElement *GetElement(INT Index) const { return Elements[Index]; }
    void SetPlaying(BYTE Value);
    void SetTime(FLOAT Seconds, BYTE Update);
    MgmImageRegion &GetBounds(MgmImageRegion &Bounds) const;

    MagmaString Name;
    MgmId Id;
    std::vector<MgmElement *, MagmaAllocator<MgmElement *> > Elements;
    FLOAT Time;
    INT MillisecondsPerFrame;
    BYTE Playing, Visible;
};

// An area whose states start at given frames.
class MgmStateArea : public MgmArea {
public:
    FLOAT GetStateTime(INT State) const
    {
        return StateFrames[State] * MillisecondsPerFrame * 0.001f;
    }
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

// A reference from a content to an area of a menu file.
class MgmAreaLink {
public:
    MgmAreaLink();
    virtual ~MgmAreaLink();

    MgmTiming *Timing;
    MgmArea *Area;
    void *File, *Names;
};

// What an element shows. It owns its keyframe.
class MgmDrawable {
public:
    MgmDrawable() : Keyframe(0) {}
    virtual ~MgmDrawable();
    virtual void Accept(void *Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);

    MgmKeyframe *Keyframe;
};

// What one column of a line shows in place of the element's own text and color.
struct MgmTextSpan {
    INT Text, Color;
};

struct MgmTextLine {
    MgmTextLine(INT InText, INT InUnk4) : unk_4(InUnk4), Time(0.0f), Playing(1)
    {
        Text = InText;
    }

    INT Text;
    INT unk_4;
    std::vector<MgmTextSpan, MagmaAllocator<MgmTextSpan> > Spans;
    FLOAT Time;
    BYTE Playing;
};

typedef std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> > MgmTextLineVector;

// Where the pointer can be in a list besides a line's number.
enum { MGMLIST_None = -1, MGMLIST_Up = -2, MGMLIST_Down = -3 };

enum { MGMLINE_Given, MGMLINE_First, MGMLINE_Last };

// The lines on screen: how many, and the first.
struct MgmLineRange {
    MgmLineRange() : Count(0), First(0) {}

    INT Count, First;
};

// 0xb4 bytes; vtable at VA 0x10bf1450.
class MgmList : public MgmDrawable {
public:
    MgmList(BYTE bInCentered, BYTE bInShowSelection, BYTE bInKeepSelection);
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);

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
    void SetSelectionFlags(BYTE bInShowSelection, BYTE bInKeepSelection);
    void TickElement(INT Line, INT InColumn, INT Element);
    void DrawLine(INT Line, const MgmPositionKeyframe &Position);
    void Select(INT Line, BYTE bForce);
    bool SelectPrevious();
    bool SelectNext();
    bool SelectFirst();
    bool SelectLast();
    void SetHovered(INT Line);
    void SetPressed(INT Line);
    INT FindLine(const MgmPoint &Position) const;
    INT AddLine(INT Text, INT InUnk4);
    void Clear();

    FLOAT UpTime, DownTime;
    BYTE UpPlaying, DownPlaying;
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
    short unk_86;
    MgmImageRegion UpBounds, ItemBounds, DownBounds;
    MgmLineRange Shown;
    INT DrawnLine, Column;
    BYTE bWholeLine;
};

#endif
