// versus_mgm_children.h -- the children of a Magma area: their timelines, and those that take
// input
//
// Class and member names are invented unless a comment says otherwise.
#ifndef VERSUS_MGM_CHILDREN_H
#define VERSUS_MGM_CHILDREN_H

#include "versus_mgm_areas.h"
#include "versus_mgm_key_states.h"

// What GetType gives an action: an index into the library's name table 7.
enum EMgmActionType {
    MGMACTION_GotoFrame,
    MGMACTION_Stop,
    MGMACTION_Continue,
    MGMACTION_PushPage,
    MGMACTION_PopPage,
    MGMACTION_PlaySound
};

// Something a timeline or an event of a widget runs.
class MgmAction : public MgmInterface {
public:
    virtual void Execute() = 0;
    virtual INT GetType() const = 0;
};

// Takes the linked area to a frame. Vtable at VA 0x10bf0dc4.
class MgmFrameAction : public MgmAction {
public:
    MgmFrameAction();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
    virtual INT GetType() const;

    MgmAreaLink Link;
    INT Frame;
};

// Vtable at VA 0x10bf0dd4.
class MgmContinueAction : public MgmAction {
public:
    MgmContinueAction();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
    virtual INT GetType() const;

    MgmAreaLink Link;
};

// Vtable at VA 0x10bf0de4.
class MgmStopAction : public MgmAction {
public:
    MgmStopAction();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
    virtual INT GetType() const;

    MgmAreaLink Link;
};

// Opens the linked page. Vtable at VA 0x10bf1cb4.
class MgmPushPageAction : public MgmAction {
public:
    MgmPushPageAction();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
    virtual INT GetType() const;

    void SetTopLevel(bool bValue) { bTopLevel = bValue; }

    MgmAreaLink Link;
    bool bTopLevel;
    signed char Priority;
};

// Closes the pages above a priority.
class MgmPopPageAction : public MgmAction {
public:
    MgmPopPageAction();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
    virtual INT GetType() const;

    signed char MaxPriority;
};

// Plays a sound of the menus. Vtable at VA 0x10bf1ca4.
class MgmSoundAction : public MgmAction {
public:
    MgmSoundAction();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();
    virtual INT GetType() const;

    INT Sound;
};

// A keyframe at a frame, with the actions run there. 0x20 bytes; vtable at VA 0x10bf1530.
class MgmTimedKey : public MgmInterface {
public:
    MgmTimedKey(MgmKeyframe *InValue);
    virtual ~MgmTimedKey();
    virtual void Accept(MgmVisitor &Visitor);

    INT GetFrame() const { return Frame; }

    MgmActionVector Actions;
    INT Frame;
    MgmKeyframe *Value;
    EMgmInterpolationMode Interpolation;
};

typedef std::vector<MgmTimedKey *, MagmaAllocator<MgmTimedKey *> > MgmTimedKeyVector;

// One element of an area: a content and its timeline. 0x54 bytes; vtable at VA 0x10bf171c.
class MgmChild : public MgmInterface {
public:
    MgmChild(MgmContent *InContent);
    virtual ~MgmChild();
    virtual void Accept(MgmVisitor &Visitor);

    MgmId GetId() const;
    INT GetNumKeys() const { return Keys.size(); }
    INT FindKey(FLOAT Seconds, INT MillisecondsPerFrame) const;
    void EvaluateTime(FLOAT Seconds, INT MillisecondsPerFrame, bool bUpdate);
    void SetTime(FLOAT Seconds, INT MillisecondsPerFrame, bool bUpdate);
    void Tick(FLOAT Seconds, FLOAT DeltaSeconds, INT MillisecondsPerFrame, bool bUpdate);
    void Draw();
    void AddKey(MgmTimedKey *Key);
    void ReduceKeys();
    void SetSuspended(bool bValue) { Suspended = bValue; }

    bool Visible;
    bool Suspended;
    MagmaString Name;
    MgmId Id;
    INT CurrentKey;
    MgmContent *Content;
    MgmTimedKeyVector Keys;
    MgmDrawHandlerVector DrawHandlers;
    INT MaskMode;
};

enum EMgmDirection {
    MGMDIR_Up,
    MGMDIR_Down,
    MGMDIR_Left,
    MGMDIR_Right,
    MGMDIR_Count
};

// A child that takes input. 0xe8 bytes; vtable at VA 0x10bf1430.
class MgmWidget : public MgmChild {
public:
    MgmWidget(MgmContent *InContent);
    virtual ~MgmWidget();
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetState() const;
    virtual bool BeginFocus(INT Direction);
    virtual bool EndFocus();
    virtual bool Press();
    virtual bool Cancel();

    // Each tells the widget's handlers. True means one of them took the event.
    bool SetFocus();
    bool KillFocus();
    bool Activate();
    bool Escape();
    bool KeyDown(const MgmKeyEvent &Event);
    bool KeyUp(const MgmKeyEvent &Event);
    bool MouseDown(const MgmMouseEvent &Event);
    bool MouseUp(const MgmMouseEvent &Event);
    bool MouseDblClick(const MgmMouseEvent &Event);
    bool MouseMove(const MgmMouseEvent &Event);
    bool MouseEnter();
    bool MouseLeave();

    MgmWidget *MoveFocus(INT Direction);
    void SetDefault(bool bValue) { bDefault = bValue; }
    void SetPressed(bool bValue);
    void SetHovered(bool bValue);
    void ClearNeighborNames();
    INT GetNumHandlers() const { return Handlers.size(); }
    MgmWidgetHandlerReference GetHandler(INT Index) const;
    MgmWidgetHandlerReference PopHandler();
    void PushHandler(MgmWidgetHandlerReference Handler);

    MagmaString NeighborNames[MGMDIR_Count];
    MgmWidget *Neighbors[MGMDIR_Count];
    bool bDefault : 1;
    bool bEnabled : 1;
    bool bPressed : 1;
    bool bFocused : 1;
    bool bHovered : 1;
    MgmWidgetHandlerVector Handlers;
};

// A widget that is on or off. Vtable at VA 0x10bf16fc.
class MgmCheckButton : public MgmWidget {
public:
    MgmCheckButton(MgmContent *InContent);
    virtual void Accept(MgmVisitor &Visitor);
    virtual INT GetState() const;
    virtual bool Press();
    virtual void SetChecked(bool bValue);

    bool bChecked;
};

typedef std::vector<MgmRadioButton *, MagmaAllocator<MgmRadioButton *> > MgmRadioButtonVector;

// A check button that turns off the others it is linked to when it goes on.
class MgmRadioButton : public MgmCheckButton {
public:
    MgmRadioButton(MgmContent *InContent);
    virtual void Accept(MgmVisitor &Visitor);
    virtual bool Press();
    virtual void SetChecked(bool bValue);

    void ClearGroup(MgmRadioButtonVector &Visited);
};

// Whether a child takes input, by the type of its content.
bool IsWidget(const MgmChild *Child);

// Whether a child is a radio button: its content is of that type.
bool IsRadioButton(const MgmChild *Child);

// Focuses the page's default widget, or the first enabled one.
void SelectDefaultWidget(MgmPage *Page);

MgmId MgmNameId(const char *Name);

#endif
