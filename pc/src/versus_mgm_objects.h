// versus_mgm_objects.h -- the Magma areas and the elements placed in them
#ifndef VERSUS_MGM_OBJECTS_H
#define VERSUS_MGM_OBJECTS_H

#include "versus_mgm_heap.h"
#include "versus_mgm_reference.h"
#include "unreal_types.h"

// Class and member names are invented unless a comment says otherwise.
class MgmArea;
class MgmElement;
class MgmWidget;

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}

    short X, Y;
};

struct MgmMouseEvent {
    INT Button;
    MgmPoint Position;
};

// Anything a list owns: only the destructor is virtual here.
class MgmInterface {
public:
    virtual ~MgmInterface() {}
};

// Hears about an area's or an element's events. A true result ends the walk over the handlers.
struct MgmHandler : SharedObject {
    virtual bool OnActivate(MgmArea *Area);
    virtual bool OnDeactivate(MgmArea *Area);

    BYTE bActive;
};

typedef MgmReference<MgmHandler> MgmHandlerReference;
typedef std::vector<MgmHandlerReference, MagmaAllocator<MgmHandlerReference> > MgmHandlerVector;

// 0x40 bytes; vtable at VA 0x10bf0f20.
class MgmArea : public MgmInterface {
public:
    MgmArea();
    virtual ~MgmArea();
    virtual void Accept(void *Visitor);
    virtual void Tick(FLOAT DeltaSeconds);
    virtual void Render();
    virtual INT GetType() const;

    MagmaString Name;
    DWORD Id;
    std::vector<MgmElement *, MagmaAllocator<MgmElement *> > Elements;
    FLOAT Time;
    INT MillisecondsPerFrame;
    BYTE Playing, Visible;
};

// 0x70 bytes; vtable at VA 0x10bf141c.
class MgmPage : public MgmArea {
public:
    MgmPage();
    virtual void Accept(void *Visitor);
    virtual void Tick(FLOAT DeltaSeconds);

    MgmWidget *Focused, *Hovered, *unk_48, *Captured;
    MgmHandlerVector Handlers;
    std::vector<MgmInterface *, MagmaAllocator<MgmInterface *> > unk_60;

    bool UpdateMouse(const MgmMouseEvent &Mouse);
    MgmWidget *HitTest(const MgmPoint &Position) const;
    MgmHandlerReference PopHandler();
    void PushHandler(MgmHandlerReference Handler);
    void Deactivate();
};

// Areas whose states start at given frames: 0x50 bytes; vtable at VA 0x10bf158c.
class MgmStateArea : public MgmArea {
public:
    MgmStateArea();
    virtual void Accept(void *Visitor);
    virtual INT GetType() const;

    std::vector<INT, MagmaAllocator<INT> > StateFrames;

    void SetState(INT State, BYTE Update, BYTE Play);
};

// The same with ten states; vtable at VA 0x10bf1578.
class MgmToggleArea : public MgmStateArea {
public:
    MgmToggleArea();
    virtual void Accept(void *Visitor);
    virtual INT GetType() const;
};

#endif
