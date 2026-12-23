// versus_mgm_list_state.cpp -- selection, part states and lines of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmList::MgmList
MgmList::MgmList(BYTE bInCentered, BYTE bInShowSelection, BYTE bInKeepSelection)
    : UpTime(0.0f), DownTime(0.0f), bUpPlaying(true), bDownPlaying(true), VisibleCount(0), Selected(-1),
      Pressed(MGMLIST_None), Hovered(MGMLIST_None), Orientation(0), bEnabled(1),
      bShowSelection(bInShowSelection), bKeepSelection(bInKeepSelection), bCentered(bInCentered),
      bSelecting(0), bUnk_20(1), DrawnLine(0), Column(-1), bWholeLine(true)
{
    Keyframe = new MgmPositionKeyframe;
}

// MgmList::NextColumn
bool MgmList::NextColumn()
{
    if (Lines.empty() || Columns.empty() || Column == Columns.size() - 1)
        return false;
    Column++;
    return true;
}

// MgmList::RefreshUp
void MgmList::RefreshUp()
{
    if (Up.Area && (Up.Area->GetType() == MGMAREA_Button || Up.Area->GetType() == MGMAREA_CheckBox)) {
        MgmStateArea *Button = (MgmStateArea *)Up.Area;
        INT State;
        if (Selected != 0 && !Lines.empty()) {
            if (Pressed == MGMLIST_Up)
                State = 1;
            else
                State = Hovered == MGMLIST_Up ? 4 : 0;
        } else {
            State = 2;
        }
        Button->SetState(State, true, Up.Timing->GetsPlaying());
        UpTime = Button->GetTime();
        bUpPlaying = Button->Playing;
    }
}

// MgmList::RefreshDown
void MgmList::RefreshDown()
{
    if (Down.Area && (Down.Area->GetType() == MGMAREA_Button || Down.Area->GetType() == MGMAREA_CheckBox)) {
        MgmStateArea *Button = (MgmStateArea *)Down.Area;
        INT State;
        if (Selected != Lines.size() - 1 && !Lines.empty()) {
            if (Pressed == MGMLIST_Down)
                State = 1;
            else
                State = Hovered == MGMLIST_Down ? 4 : 0;
        } else {
            State = 2;
        }
        Button->SetState(State, true, Down.Timing->GetsPlaying());
        DownTime = Button->GetTime();
        bDownPlaying = Button->Playing;
    }
}

// MgmList::SetSelectionFlags
void MgmList::SetSelectionFlags(BYTE bInShowSelection, BYTE bInKeepSelection)
{
    bShowSelection = bInShowSelection;
    bKeepSelection = bInKeepSelection;
    if (Selected >= 0)
        RefreshLine(Selected, MGMLINE_Given);
}

// MgmList::Select
void MgmList::Select(INT Line, bool bForce)
{
    INT Previous = Selected;
    bool bWasFirst = Selected == 0;
    bool bWasLast = Selected == Lines.size() - 1;
    Selected = Line;
    if (Line != Previous || bForce) {
        RefreshLine(Previous, MGMLINE_Given);
        RefreshLine(Selected, MGMLINE_Given);
    }
    if (Selected == 0 || bWasFirst)
        RefreshUp();
    if (Selected == Lines.size() - 1 || bWasLast)
        RefreshDown();
}

// MgmList::SelectNext
bool MgmList::SelectNext()
{
    if (Lines.empty() || Selected == Lines.size() - 1)
        return false;
    Select(Selected + 1, false);
    return true;
}

// MgmList::SelectLast
bool MgmList::SelectLast()
{
    if (Lines.empty() || Selected == Lines.size() - 1)
        return false;
    Select(Lines.size() - 1, false);
    return true;
}

// MgmList::Clear
void MgmList::Clear()
{
    Lines.clear();
    Select(-1, false);
    Shown.First = 0;
    Shown.Count = 0;
}

// MgmList::AddLine
INT MgmList::AddLine(const TCHAR *Text, MgmMaterial *Material)
{
    Lines.push_back(MgmTextLine(Text, Material));
    if (Lines.size() == 1) {
        if (Item.Timing->GetsPlaying() && !bSelecting) {
            bSelecting = 1;
            Select(0, false);
            bSelecting = 0;
        } else {
            Select(0, false);
        }
        if (!bWholeLine)
            Column = 0;
    } else if (Lines.size() == 2) {
        RefreshDown();
    }
    return Lines.size() - 1;
}
