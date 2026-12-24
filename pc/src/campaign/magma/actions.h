// actions.h -- what a timeline or an event can run
//
// The classes have the names of the library's own name table. Other names are invented.
#ifndef CAMPAIGN_MAGMA_ACTIONS_H
#define CAMPAIGN_MAGMA_ACTIONS_H

#include "areas.h"

namespace magma {

// Takes the linked area to a frame. Vtable at VA 0x1113a9b4.
class GotoFrameAction : public Action {
public:
    DECLARE_MAGMA_POOL(GotoFrameAction)

    GotoFrameAction() : frame(0) {}
    virtual void Accept(Visitor &visitor) { visitor.VisitGotoFrameAction(*this); }
    virtual void Execute();
    virtual int GetType() const { return ACTION_GotoFrame; }

    AreaLink &GetLink() { return link; }
    void SetFrame(int value) { frame = value; }

    AreaLink link;
    int frame;
};

// Vtable at VA 0x1113a9c4.
class ContinueAction : public Action {
public:
    DECLARE_MAGMA_POOL(ContinueAction)

    virtual void Accept(Visitor &visitor) { visitor.VisitContinueAction(*this); }
    virtual void Execute();
    virtual int GetType() const { return ACTION_Continue; }

    AreaLink &GetLink() { return link; }

    AreaLink link;
};

// Vtable at VA 0x1113a9d4.
class StopAction : public Action {
public:
    DECLARE_MAGMA_POOL(StopAction)

    virtual void Accept(Visitor &visitor) { visitor.VisitStopAction(*this); }
    virtual void Execute();
    virtual int GetType() const { return ACTION_Stop; }

    AreaLink &GetLink() { return link; }

    AreaLink link;
};

// Opens the linked page. Vtable at VA 0x1113ad04.
class PushPageAction : public Action {
public:
    DECLARE_MAGMA_POOL(PushPageAction)

    PushPageAction();
    virtual void Accept(Visitor &visitor);
    virtual void Execute();
    virtual int GetType() const;

    AreaLink &GetLink() { return link; }
    void SetTopLevel(bool value) { topLevel = value; }
    bool IsTopLevel() const { return topLevel; }
    void SetPriority(unsigned char value) { priority = value; }

    AreaLink link;
    bool topLevel;
    unsigned char priority;
};

// Closes the pages above a priority. Vtable at VA 0x1113acf4.
class PopPageAction : public Action {
public:
    DECLARE_MAGMA_POOL(PopPageAction)

    PopPageAction();
    virtual void Accept(Visitor &visitor);
    virtual void Execute();
    virtual int GetType() const;

    void SetMaxPriority(unsigned char value) { maxPriority = value; }

    unsigned char maxPriority;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_ACTIONS_H
