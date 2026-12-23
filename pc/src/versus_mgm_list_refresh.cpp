// versus_mgm_list_refresh.cpp -- puts one line of the Magma list in the state it should show

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmList::RefreshLine
void MgmList::RefreshLine(INT Line, INT Place)
{
    INT State = 0;
    if (IsLine(Line)) {
        if (Place == MGMLINE_First) {
            Line = 0;
            Selected = Line;
        } else if (Place == MGMLINE_Last) {
            Line = Lines.size() - 1;
            Selected = Line;
        }
        if (Item.Area->GetType() == MGMAREA_Button || Item.Area->GetType() == MGMAREA_CheckBox) {
            MgmStateArea *Button = (MgmStateArea *)Item.Area;
            State = GetLineState(Line);
            Button->SetState(State, true, Item.Timing->GetsPlaying());
            Lines[Line].Time = Button->GetTime();
            Lines[Line].bPlaying = Button->Playing;
        }
    }
}
