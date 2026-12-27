// areas.h -- the areas and pages of a menu file, and the references to them
//
// The names of the area types come from the library's own name table. Other names are invented.
#ifndef CAMPAIGN_MAGMA_AREAS_H
#define CAMPAIGN_MAGMA_AREAS_H

#include "block_pool.h"
#include "handlers.h"
#include <list>

namespace magma {

// What GetType gives: an index into the library's name table.
enum AreaType {
    AREA_Page,
    AREA_Area,
    AREA_Button,
    AREA_CheckBox,
    AREA_Cursor
};

typedef std::list<Package *, Allocator<Package *> > PackageList;
typedef std::vector<Child *, Allocator<Child *> > ChildVector;

// A timeline of children. Times are in milliseconds. Vtable at VA 0x1113a87c.
class Area : public Object {
public:
    DECLARE_MAGMA_POOL(Area)

    Area();
    virtual ~Area();
    virtual void Accept(Visitor &visitor);
    virtual void Tick(int elapsed);
    virtual void Draw();
    virtual int GetType() const;

    Id GetId() const { return id; }
    void SetId(Id value) { id = value; }
    int GetTime() const { return time; }
    int GetMillisecondsPerFrame() const { return millisecondsPerFrame; }
    void SetFramesPerSecond(int rate);
    void SetMillisecondsPerFrame(int value) { millisecondsPerFrame = value; }
    bool IsPlaying() const { return playing; }
    int GetChildCount() const { return children.size(); }
    Child *GetChild(int index) const { return children[index]; }
    Region &GetBounds(Region &bounds) const;
    void SetVisible(bool value, bool includeChildren);
    void SetPlaying(bool value);
    void SetTime(int milliseconds, bool update);
    void SetFrame(int frame) { SetTime(frame * millisecondsPerFrame, false); }
    Child *FindChild(Id childId) const;
    int FindChildIndex(Child *child) const;
    Child *RemoveChild(Child *child);
    void ReserveChildren(int count);
    void InsertChild(Child *child, int index);
    void AddChild(Child *child);
    // Takes the draw handlers of every child away.
    inline void RemoveDrawHandlers();

    ChildVector children;
    Id id;
    int time;
    int millisecondsPerFrame;
    bool playing : 1;
    bool visible : 1;
};

// An area drawn at the mouse, moved so that its hot spot is under the pointer. Vtable at VA
// 0x1113a6ec.
class Cursor : public Area {
public:
    DECLARE_MAGMA_POOL(Cursor)

    virtual void Accept(Visitor &visitor) { visitor.VisitCursor(*this); }
    virtual int GetType() const { return AREA_Cursor; }

    void SetHotSpot(const Point &position) { hotSpot = Point(-position.x, -position.y); }

    Point hotSpot;
};

// An area with a frame for each state of a button. Vtable at VA 0x1113b690.
class ButtonArea : public Area {
public:
    DECLARE_MAGMA_POOL(ButtonArea)

    ButtonArea();
    virtual void Accept(Visitor &visitor);
    virtual int GetType() const;

    void SetStateFrame(int state, int frame) { stateFrames[state] = frame; }
    int GetStateTime(int state) const { return stateFrames[state] * millisecondsPerFrame; }
    void SetState(int state, bool update, bool play);

    std::vector<int, Allocator<int> > stateFrames;
};

// The same with the five checked states. Vtable at VA 0x1113b7cc.
class CheckBoxArea : public ButtonArea {
public:
    DECLARE_MAGMA_POOL(CheckBoxArea)

    CheckBoxArea();
    virtual void Accept(Visitor &visitor);
    virtual int GetType() const;
};

typedef std::vector<Cursor *, Allocator<Cursor *> > CursorVector;

// An area that takes input. Vtable at VA 0x1113a890.
class Page : public Area {
public:
    DECLARE_MAGMA_POOL(Page)

    Page();
    virtual void Accept(Visitor &visitor);
    virtual void Tick(int elapsed);
    virtual int GetType() const;

    // Keeps the mouse with a widget while its content is dragged.
    inline void SetCaptured(Widget *widget);
    inline void SetFocused(Widget *widget);
    void SelectFocused();
    void PushWidgetHandler(WidgetHandlerReference handler);
    void ClearWidgetHandlers();
    void PushDrawHandler(DrawHandlerReference handler);
    void ClearDrawHandlers();
    void DrawCursor(const Point &position);
    Widget *HitTest(const Point &position) const;
    bool KeyDown(const KeyEvent &event);
    bool KeyUp(const KeyEvent &event);
    bool MouseDown(const MouseEvent &event);
    bool MouseUp(const MouseEvent &event);
    bool MouseDblClick(const MouseEvent &event);
    bool MouseMove(const MouseEvent &event);
    Cursor *PopCursor();
    void Activate();
    void Deactivate();
    void PagePushed(Page *pushed);
    void PagePopped(Page *popped);
    PageHandlerReference PopHandler();
    void ClearHandlers();
    void PushCursor(Cursor *cursor, bool play);
    bool HasCursor() const;                 // 0x431710
    void PushHandler(PageHandlerReference handler);
    // Take the handlers of the page and of every widget away.
    void RemoveHandlers()
    {
        bool removed;
        do {
            PageHandlerReference handler = PopHandler();
            removed = handler.IsValid();
        } while (removed);
    }
    inline void RemoveWidgetHandlers();

    Widget *focused;
    Widget *hovered;
    Widget *pressed;
    Widget *captured;
    PageHandlerVector handlers;
    CursorVector cursors;
};

// The library's name table for how a linked area advances, in its order.
enum TimingType {
    TIMING_None,
    TIMING_Independent,
    TIMING_Synchronized,
    TIMING_Count
};

class Timing {
public:
    virtual ~Timing() {}
    virtual void SetPlaying(Area *area, bool value) {}
    virtual void Advance(int *time, bool *playing, Area *area, int milliseconds, int elapsed) {}
    virtual void Start(Area *area, int milliseconds, int elapsed) {}
    virtual void SetTime(Area *area, int milliseconds) {}
    virtual bool GetsPlaying() = 0;
    virtual int GetType() const = 0;
};

// Leaves its area alone. Vtable at VA 0x1113b84c.
class NoTiming : public Timing {
public:
    DECLARE_MAGMA_ALLOCATION

    virtual bool GetsPlaying() { return false; }
    virtual int GetType() const { return TIMING_None; }
};

// Advances its area by the time that has passed. Vtable at VA 0x1113b868.
class IndependentTiming : public Timing {
public:
    DECLARE_MAGMA_ALLOCATION

    virtual void Advance(int *time, bool *playing, Area *area, int milliseconds, int elapsed);
    virtual void Start(Area *area, int milliseconds, int elapsed);
    virtual bool GetsPlaying() { return true; }
    virtual int GetType() const { return TIMING_Independent; }
};

// Sets its area to the time and playing state it is given. Vtable at VA 0x1113b884.
class SynchronizedTiming : public Timing {
public:
    DECLARE_MAGMA_ALLOCATION

    virtual void SetPlaying(Area *area, bool value);
    virtual void Advance(int *time, bool *playing, Area *area, int milliseconds, int elapsed);
    virtual void Start(Area *area, int milliseconds, int elapsed);
    virtual void SetTime(Area *area, int milliseconds);
    virtual bool GetsPlaying() { return false; }
    virtual int GetType() const { return TIMING_Synchronized; }
};

// One timing of each kind.
class TimingTable {
public:
    DECLARE_MAGMA_ALLOCATION

    TimingTable();
    ~TimingTable();
    Timing *GetTiming(int type);

private:
    Timing *timings[TIMING_Count];
};

extern TimingTable *timingTable;

// The names a link was read from: the package and the area in it.
class ResourceName {
public:
    DECLARE_MAGMA_ALLOCATION

    ResourceName();

    // Finds what the names stand for, first in the package they were read in. False means that it
    // is missing.
    bool Resolve(Package **outPackage, Area **outArea, Package *package,
                 const PackageList &packages) const;

    String packageName;
    Id areaId;
};

// A reference to an area of a package. The names are only kept until they are resolved. Vtable at
// VA 0x110de38c.
class AreaLink : public Object {
public:
    AreaLink();
    virtual ~AreaLink() { DeleteNames(); }
    virtual void Accept(Visitor &visitor) { visitor.VisitAreaLink(*this); }

    Timing *GetTiming() const { return timing; }
    Area *GetArea() const { return area; }
    ResourceName *GetNames() const { return names; }
    void SetTiming(int type);
    void SetArea(Package *inPackage, Area *inArea);
    void DeleteNames()
    {
        delete names;
        names = 0;
    }

    Timing *timing;
    Area *area;
    Package *package;
    ResourceName *names;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_AREAS_H
