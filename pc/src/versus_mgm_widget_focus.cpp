// versus_mgm_widget_focus.cpp -- lifetime, focus moves and handlers of Magma widgets

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmWidget::MgmWidget
MgmWidget::MgmWidget(MgmContent *InContent)
    : MgmChild(InContent), bDefault(false), bEnabled(true), bPressed(false), bFocused(false),
      bHovered(false)
{
    for (INT i = 0; i < MGMDIR_Count; i++)
        Neighbors[i] = 0;
}

// MgmWidget::~MgmWidget
MgmWidget::~MgmWidget()
{
    ClearNeighborNames();
}

// MgmWidget::ClearNeighborNames
void MgmWidget::ClearNeighborNames()
{
    for (INT i = 0; i < MGMDIR_Count; i++)
        NeighborNames[i].clear();
}

// MgmWidget::MoveFocus
MgmWidget *MgmWidget::MoveFocus(INT Direction)
{
    MgmWidget *Next = this;
    do {
        Next = Next->Neighbors[Direction];
    } while (Next && !Next->bEnabled && Next != this);
    if (Content->GetType() == 8) {
        if (!Next)
            Next = this;
    } else if (!Next || Next == this) {
        return this;
    }
    EndFocus();
    if (Direction == MGMDIR_Up)
        Next->BeginFocus(2);
    else if (Direction == MGMDIR_Down)
        Next->BeginFocus(1);
    else
        Next->BeginFocus(0);
    return Next;
}

// MgmWidget::PopHandler
MgmWidgetHandlerReference MgmWidget::PopHandler()
{
    MgmWidgetHandlerReference Result;
    if (!Handlers.empty()) {
        Result = Handlers.back();
        Handlers.pop_back();
    }
    return Result;
}

// MgmWidget::PushHandler
void MgmWidget::PushHandler(MgmWidgetHandlerReference Handler)
{
    Handlers.push_back(Handler);
}
