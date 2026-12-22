// versus_mgm_widgets.h -- what the elements of a Magma area show and how they take input
#ifndef VERSUS_MGM_WIDGETS_H
#define VERSUS_MGM_WIDGETS_H

#include "versus_mgm_heap.h"
#include "versus_mgm_objects.h"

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

    short Left, Right, Top, Bottom;
};

struct MgmKeyEvent {
    INT Key;
};

class MgmKeyframe : public MgmInterface {
};

// What an element shows. Slots are named for what their callers use them for.
class MgmContent : public MgmInterface {
public:
    MgmContent() : Keyframe(0) {}
    virtual ~MgmContent();
    virtual void Accept(void *Visitor);
    virtual void Draw();
    virtual INT GetType() const;
    virtual MgmImageRegion GetBounds();
    virtual void SetPlaying(BYTE Value);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(FLOAT Seconds);
    virtual bool OnKeyDown(MgmWidget *Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget *Widget, const MgmKeyEvent &Event);
    virtual bool OnMouseDown(MgmWidget *Widget, const MgmMouseEvent &Mouse);
    virtual bool OnMouseUp(MgmWidget *Widget, const MgmMouseEvent &Mouse);
    virtual bool ContentSlot12(MgmWidget *Widget, const MgmMouseEvent &Mouse);
    virtual bool OnMouseMove(MgmWidget *Widget, const MgmMouseEvent &Mouse);
    virtual bool OnMouseEnter(MgmWidget *Widget);
    virtual bool OnMouseLeave(MgmWidget *Widget);

    MgmKeyframe *Keyframe;
};

// 0x54 bytes; vtable at VA 0x10bf171c.
class MgmElement : public MgmInterface {
public:
    MgmElement(MgmContent *InContent);
    virtual ~MgmElement();
    virtual void Accept(void *Visitor);

    BYTE Visible, Suspended;
    MagmaString Name;
    DWORD Id;
    INT CurrentKey;
    MgmContent *Content;
    std::vector<MgmKeyframe *, MagmaAllocator<MgmKeyframe *> > Keys;
    MgmHandlerVector DrawHandlers;
    INT unk_50;
};

enum EMgmDirection {
    MGMDIR_Up,
    MGMDIR_Down,
    MGMDIR_Left,
    MGMDIR_Right,
    MGMDIR_Count
};

// An element that takes input. 0xe8 bytes; vtable at VA 0x10bf1430.
class MgmWidget : public MgmElement {
public:
    MgmWidget(MgmContent *InContent);
    virtual ~MgmWidget();
    virtual void Accept(void *Visitor);
    virtual void WidgetSlot2();
    virtual void BeginFocus(INT Direction);
    virtual void EndFocus();
    virtual void Press();
    virtual void Release();

    MgmWidget *MoveFocus(INT Direction);
    void ClearNeighborNames();
    MgmHandlerReference PopHandler();
    void PushHandler(MgmHandlerReference Handler);
    bool KeyDown(const MgmKeyEvent &Event);
    bool KeyUp(const MgmKeyEvent &Event);
    bool MouseUp(const MgmMouseEvent &Mouse);
    bool MouseLeave();

    MagmaString NeighborNames[MGMDIR_Count];
    MgmWidget *Neighbors[MGMDIR_Count];
    BYTE bDefault : 1;
    BYTE bEnabled : 1;
    BYTE bUnk_4 : 1;
    BYTE bFocused : 1;
    BYTE bUnk_10 : 1;
    MgmHandlerVector Handlers;
};

#endif
