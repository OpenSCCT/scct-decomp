// versus_mgm_list_events.h -- the events of the Magma list no other header declares
#ifndef VERSUS_MGM_LIST_EVENTS_H
#define VERSUS_MGM_LIST_EVENTS_H

#include "versus_mgm_list.h"

// Class and member names are invented. The slots are numbered from the table at VA 0x10bf1450.

struct MgmMouseEvent {
    INT Button;
    MgmPoint Position;
};

// The widget that owns the list. Each of its members offers an event to the widget's handlers.
class MgmListOwner {
public:
    virtual ~MgmListOwner();

    bool MousePressed(const MgmMouseEvent &Event);
    bool MouseMoved(const MgmMouseEvent &Event);

    BYTE unk_04[0xd0];
    BYTE bDefault : 1;
    BYTE bWidgetEnabled : 1;
    BYTE bPressed : 1;
    BYTE bFocused : 1;
};

// The list with the slots this lane recovered.
class MgmListContent : public MgmList {
public:
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual bool OnMousePressed(MgmListOwner &Owner, const MgmMouseEvent &Event);
    virtual bool OnMouseMoved(MgmListOwner &Owner, const MgmMouseEvent &Event);
    virtual void OnStateChanged(MgmListOwner &Owner, INT Place);

    // The part of the list under a point: a line, a button or nothing.
    INT FindPart(const MgmPoint &Position) const;
};

#endif
