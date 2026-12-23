// versus_mgm_areas.h -- the areas and pages of a Magma menu file, and the references to them
//
// Class and member names are invented unless a comment says otherwise.
#ifndef VERSUS_MGM_AREAS_H
#define VERSUS_MGM_AREAS_H

#include "versus_mgm_handlers.h"
#include <list>

typedef std::vector<MgmChild *, MagmaAllocator<MgmChild *> > MgmChildVector;
typedef std::vector<MgmCursor *, MagmaAllocator<MgmCursor *> > MgmCursorVector;

// What GetType gives: an index into the library's name table 0.
enum EMgmAreaType {
    MGMAREA_Page,
    MGMAREA_Area,
    MGMAREA_Button,
    MGMAREA_CheckBox,
    MGMAREA_Cursor
};

// A named timeline of children. 0x40 bytes; vtable at VA 0x10bf0f20.
class MgmArea : public MgmInterface {
public:
    MgmArea();
    virtual ~MgmArea();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Tick(FLOAT DeltaSeconds);
    virtual void Render();
    virtual INT GetType() const;

    MgmId GetId() const;
    FLOAT GetTime() const { return Time; }
    INT GetFrame() const;
    INT NumChildren() const { return Children.size(); }
    MgmChild *GetElement(INT Index) const
    {
        MgmChildVector::const_iterator It = Children.begin();
        It += Index;
        return *It;
    }
    MgmImageRegion &GetBounds(MgmImageRegion &Bounds) const;
    MgmChild *FindChild(MgmId Id);
    MgmChild *GetChild(MgmId Id);
    MgmChild *GetChild(const char *ChildName);
    void AddChild(MgmChild *Child);
    void SetTime(FLOAT Seconds, bool bUpdate);
    void SetFrame(INT Frame, bool bUpdate);
    void SetFrameRate(INT Rate) { MillisecondsPerFrame = 1000 / Rate; }
    void SetPlaying(bool bValue);
    void SetVisible(bool bValue, bool bIncludeChildren);

    MagmaString Name;
    MgmId Id;
    MgmChildVector Children;
    FLOAT Time;
    INT MillisecondsPerFrame;
    bool Playing;
    bool Visible;
};

// An area drawn at the mouse, moved so that its hot spot is under the pointer. Vtable at VA
// 0x10bf0cd0.
class MgmCursor : public MgmArea {
public:
    MgmCursor();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Render();
    virtual INT GetType() const;

    void SetHotSpot(const MgmPoint &Point) { Origin = MgmPoint(-Point.X, -Point.Y); }

    MgmPoint Origin;
};

// An area that takes input. 0x70 bytes; vtable at VA 0x10bf141c.
class MgmPage : public MgmArea {
public:
    MgmPage();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Tick(FLOAT DeltaSeconds);
    virtual INT GetType() const;

    void DrawCursor(const MgmPoint &Position);
    MgmWidget *HitTest(const MgmPoint &Position) const;
    bool KeyDown(const MgmKeyEvent &Event);
    bool KeyUp(const MgmKeyEvent &Event);
    bool UpdateMouse(const MgmMouseEvent &Event);
    void Activate();
    void Deactivate();
    void SelectFocused();
    void PagePushed(MgmPage *Pushed);
    void PagePopped(MgmPage *Popped);
    MgmPageHandlerReference PopHandler();
    void PushHandler(MgmPageHandlerReference Handler);

    MgmWidget *Focused;
    MgmWidget *Hovered;
    MgmWidget *unk_48;
    MgmWidget *Captured;
    MgmPageHandlerVector Handlers;
    MgmCursorVector Cursors;
};

// An area whose timeline holds one stretch per button state. StateFrames gives the first frame
// of each state. 0x50 bytes; vtable at VA 0x10bf158c.
class MgmStateArea : public MgmArea {
public:
    MgmStateArea();
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetType() const;

    FLOAT GetStateTime(INT State) const
    {
        return StateFrames[State] * MillisecondsPerFrame * 0.001f;
    }
    void SetState(INT State, bool bUpdate, bool bPlay);

    std::vector<INT, MagmaAllocator<INT> > StateFrames;
};

// The same with ten states; vtable at VA 0x10bf1578.
class MgmToggleArea : public MgmStateArea {
public:
    MgmToggleArea();
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetType() const;
};

// How a linked area advances: an index into the library's name table 12.
enum EMgmTiming {
    MGMTIMING_None,
    MGMTIMING_Independent,
    MGMTIMING_Synchronized,
    MGMTIMING_Count
};

class MgmTiming {
public:
    MgmTiming() {}
    virtual ~MgmTiming() {}
    virtual void SetPlaying(MgmArea *Area, bool bValue) {}
    virtual void Advance(FLOAT *Seconds, bool *bPlaying, MgmArea *Area, FLOAT DeltaSeconds) {}
    virtual void Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds) {}
    virtual void SetTime(MgmArea *Area, FLOAT Seconds) {}
    virtual bool GetsPlaying() { return false; }
    virtual INT GetType() const = 0;
};

// Vtable at VA 0x10bf14b8.
class MgmNoTiming : public MgmTiming {
public:
    virtual INT GetType() const { return MGMTIMING_None; }
};

// Advances its area by the time that has passed. Vtable at VA 0x10bf14d4.
class MgmIndependentTiming : public MgmTiming {
public:
    virtual void Advance(FLOAT *Seconds, bool *bPlaying, MgmArea *Area, FLOAT DeltaSeconds);
    virtual void Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool GetsPlaying() { return true; }
    virtual INT GetType() const { return MGMTIMING_Independent; }
};

// Sets its area to the given time and playing state, whatever time has passed. Vtable at VA
// 0x10bf14f0.
class MgmSynchronizedTiming : public MgmTiming {
public:
    virtual void SetPlaying(MgmArea *Area, bool bValue);
    virtual void Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(MgmArea *Area, FLOAT Seconds);
    virtual INT GetType() const { return MGMTIMING_Synchronized; }
};

// One timing of each kind.
class MgmTimingTable {
public:
    MgmTimingTable();
    ~MgmTimingTable();

    MgmTiming *GetTiming(INT Index);

private:
    MgmTiming *Timings[MGMTIMING_Count];
};

extern MgmTimingTable *GMgmTimings;

typedef std::list<MgmPackage *, MagmaAllocator<MgmPackage *> > MgmPackageList;

// The names a link was read from: an area and the package it is in.
class MgmResourceName {
public:
    MgmResourceName();

    void SetId(MgmId InId);
    void SetName(const char *InName);
    void SetPackageName(const char *InName) { PackageName = InName; }
    bool Resolve(MgmPackage **OutPackage, MgmArea **OutArea, MgmPackage *Package,
        MgmPackageList &Packages);

    MgmId AreaId;
    MagmaString PackageName;
};

// A reference to an area of a package. The names are only kept until they are resolved. Vtable at
// VA 0x10bf0d00.
class MgmAreaLink : public MgmInterface {
public:
    MgmAreaLink();
    virtual ~MgmAreaLink();
    virtual void Accept(MgmVisitor &Visitor);

    void SetTiming(INT Index);
    void SetArea(MgmPackage *InPackage, MgmArea *InArea);
    void DeleteNames()
    {
        delete Names;
        Names = 0;
    }

    MgmTiming *Timing;
    MgmArea *Area;
    MgmPackage *Package;
    MgmResourceName *Names;
};

#endif
