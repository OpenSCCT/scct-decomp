// magma_list.cpp -- selection, part states and lines of the Magma list
#include "heap.h"
#include "contents.h"
#include "../../unreal_types.h"
#include "draw_state.h"
#include "inlines.h"
#include "draw_colors.h"

// MgmList::AdvancePosition
void MgmList::AdvancePosition(MgmPoint &Position, const MgmImageRegion &Bounds)
{
    switch (Orientation) {
    case 0:
        Position.Y += Bounds.GetHeight();
        break;
    case 1:
        Position.X += Bounds.GetWidth();
        break;
    }
}

// MgmList::Center
void MgmList::Center(MgmImageRegion &Bounds)
{
    switch (Orientation) {
    case 0:
        if (Bounds.GetWidth() < ItemBounds.GetWidth()) {
            INT Offset = (ItemBounds.GetWidth() - Bounds.GetWidth()) / 2;
            Bounds.Left += Offset;
            Bounds.Right += Offset;
        } else {
            INT Offset = (Bounds.GetWidth() - ItemBounds.GetWidth()) / 2;
            ItemBounds.Left += Offset;
            ItemBounds.Right += Offset;
        }
        break;
    case 1:
        if (Bounds.GetHeight() < ItemBounds.GetHeight()) {
            INT Offset = (ItemBounds.GetHeight() - Bounds.GetHeight()) / 2;
            Bounds.Top += Offset;
            Bounds.Bottom += Offset;
        } else {
            INT Offset = (Bounds.GetHeight() - ItemBounds.GetHeight()) / 2;
            ItemBounds.Top += Offset;
            ItemBounds.Bottom += Offset;
        }
        break;
    }
}

// MgmList::FindLine
INT MgmList::FindLine(const MgmPoint &Position) const
{
    if (Item.Area && ItemBounds.Contains(Position)) {
        MgmImageRegion Line;
        Item.Area->GetBounds(Line);
        Line.MoveTo(ItemBounds.Left, ItemBounds.Top);
        for (INT i = 0; i < Shown.Count; i++) {
            if (Line.Contains(Position))
                return Shown.First + i;
            INT Height = Line.GetHeight();
            Line.Top += Height;
            Line.Bottom += Height;
        }
    }
    return MGMLIST_None;
}

// MgmList::PreviousColumn
bool MgmList::PreviousColumn()
{
    if (Lines.empty() || Columns.empty() || Column == 0)
        return false;
    Column--;
    return true;
}

// MgmList::NextColumn
bool MgmList::NextColumn()
{
    if (Lines.empty() || Columns.empty() || Column == Columns.size() - 1)
        return false;
    Column++;
    return true;
}

// MgmList::FindPart
INT MgmList::FindPart(const MgmPoint &Position) const
{
    if (Up.Area && UpBounds.Contains(Position) && Selected != 0)
        return MGMLIST_Up;
    if (Down.Area && DownBounds.Contains(Position) && Selected != Lines.size() - 1)
        return MGMLIST_Down;
    return FindLine(Position);
}

// Class and member names are invented.

// MgmList::GetAnchor
MgmPoint MgmList::GetAnchor()
{
    Layout();
    if (Item.Area && Selected != -1) {
        INT Row = Selected - Shown.First;
        MgmImageRegion Bounds;
        Item.Area->GetBounds(Bounds);
        Bounds.MoveTo(ItemBounds.Left, ItemBounds.Top);
        INT Offset = Bounds.GetHeight() * Row;
        Bounds.Bottom += Offset;
        Bounds.Top += Offset;
        return MgmPoint(Bounds.Left + Bounds.GetWidth() / 2,
            Bounds.Bottom - Bounds.GetHeight() / 4);
    }
    return MgmContent::GetAnchor();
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

// MgmList::GetBounds
MgmImageRegion &MgmList::GetBounds(MgmImageRegion &Bounds)
{
    Layout();
    Bounds = UpBounds;
    Bounds.SetUnion(Bounds, ItemBounds);
    Bounds.SetUnion(Bounds, DownBounds);
    return Bounds;
}

// MgmList::Tick
void MgmList::Tick(FLOAT Seconds, FLOAT DeltaSeconds)
{
    if (Up.Area)
        Up.Timing->Advance(&UpTime, &bUpPlaying, Up.Area, DeltaSeconds);
    MgmArea *Area = Item.Area;
    if (Area) {
        for (DWORD i = 0; i < Lines.size(); i++) {
            MgmTiming *Timing = Item.Timing;
            Timing->Advance(&Lines[i].Time, &Lines[i].bPlaying, Area, DeltaSeconds);
        }
    }
    if (Down.Area)
        Down.Timing->Advance(&DownTime, &bDownPlaying, Down.Area, DeltaSeconds);
}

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

// MgmList::SetSelectionFlags
void MgmList::SetSelectionFlags(BYTE bInShowSelection, BYTE bInKeepSelection)
{
    bShowSelection = bInShowSelection;
    bKeepSelection = bInKeepSelection;
    if (Selected >= 0)
        RefreshLine(Selected, MGMLINE_Given);
}

// MgmList::DrawLine
void MgmList::DrawLine(INT Line, const MgmPositionKeyframe &Position)
{
    if (Line >= Lines.size())
        return;
    if (bWholeLine && Item.Area && Lines.size() > 0)
        Item.Area->SetTime(Lines[Line].Time, false);
    DrawnLine = Line;
    GMgmRenderState->PushPosition(Position);
    GMgmRenderState->TextOverride = Lines[Line].Text;
    if (Columns.empty()) {
        GMgmRenderState->PushDepth();
        Item.Area->Render();
        GMgmRenderState->PopDepth();
    } else {
        GMgmRenderState->PushDepth();
        MgmArea *Area = Item.Area;
        for (INT i = 0; i < (INT)Area->Children.size(); i++) {
            std::vector<MgmId, MagmaAllocator<MgmId> >::iterator It = Columns.begin();
            std::vector<MgmTextSpan, MagmaAllocator<MgmTextSpan> >::iterator Span
                = Lines[Line].Spans.begin();
            MgmTextLine &Entry = Lines[Line];
            INT Index = 0;

            for (; It != Columns.end(); ++It, ++Span, ++Index) {
                if (It->Value == Area->GetElement(i)->GetId().Value)
                    goto Found;
            }
            GMgmRenderState->TextOverride = Entry.Text;
            Area->GetElement(i)->Draw();
            continue;

Found:
            GMgmRenderState->TextOverride = Span->Text;
            GMgmRenderState->MaterialOverride = Span->Material;
            if (!bWholeLine)
                TickElement(Line, Index, i);
            Area->GetElement(i)->Draw();
            GMgmRenderState->TextOverride = 0;
            GMgmRenderState->MaterialOverride = 0;
        }
        GMgmRenderState->PopDepth();
    }
    GMgmRenderState->TextOverride = 0;
    GMgmRenderState->PopPosition();
}

// MgmList::OnStateChanged
void MgmList::OnStateChanged(MgmWidget &Owner, INT Place)
{
    bSelecting = Owner.bFocused;
    RefreshLine(Selected, Place);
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

// MgmList::RefreshPart
void MgmList::RefreshPart(INT Part)
{
    if (Part >= 0)
        RefreshLine(Part, MGMLINE_Given);
    else if (Part == MGMLIST_Up)
        RefreshUp();
    else if (Part == MGMLIST_Down)
        RefreshDown();
}

// MgmList::SelectPrevious
bool MgmList::SelectPrevious()
{
    if (Lines.empty() || Selected == 0)
        return false;
    Select(Selected - 1, false);
    return true;
}

// MgmList::SelectNext
bool MgmList::SelectNext()
{
    if (Lines.empty() || Selected == Lines.size() - 1)
        return false;
    Select(Selected + 1, false);
    return true;
}

// MgmList::SelectFirst
bool MgmList::SelectFirst()
{
    if (Lines.empty() || Selected == 0)
        return false;
    Select(0, false);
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

// MgmList::Draw
void MgmList::Draw()
{
    DrawnLine = 0;
    if (bUnk_20) {
        RefreshUp();
        RefreshDown();
        bUnk_20 = 0;
    }
    Layout();
    GMgmRenderState->PushColor();
    GMgmRenderState->MultiplyColor(FMagmaColor(GetStateColor(*GetKeyframe())));
    MgmPositionKeyframe Position;
    if (Up.Area) {
        Up.Area->SetTime(UpTime, false);
        Position.Position.X = UpBounds.Left;
        Position.Position.Y = UpBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Up.Area->Render();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
    }
    if (Item.Area) {
        MgmImageRegion Bounds;
        Item.Area->GetBounds(Bounds);
        INT Height = Bounds.GetHeight();
        Position.Position.X = ItemBounds.Left;
        Position.Position.Y = ItemBounds.Top;
        for (INT i = 0; i < Shown.Count; i++) {
            DrawLine(Shown.First + i, Position);
            Position.Position.Y += Height;
        }
    }
    if (Down.Area) {
        Down.Area->SetTime(DownTime, false);
        Position.Position.X = DownBounds.Left;
        Position.Position.Y = DownBounds.Top;
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        Down.Area->Render();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
    }
    GMgmRenderState->PopColor();
}

// MgmList::OnKeyDown
bool MgmList::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyDown(Event);
    if (!bHandled && bEnabled) {
        switch (Event.Key) {
        case MGMKEY_Up:
            if (SelectPrevious()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            } else {
                Widget.MoveFocus(MGMDIR_Up);
            }
            bHandled = true;
            break;
        case MGMKEY_Down:
            if (SelectNext()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            } else {
                Widget.MoveFocus(MGMDIR_Down);
            }
            bHandled = true;
            break;
        case MGMKEY_Left:
            if (bWholeLine)
                Widget.MoveFocus(MGMDIR_Left);
            else if (PreviousColumn())
                Widget.BeginFocus(0);
            else
                Widget.MoveFocus(MGMDIR_Left);
            bHandled = true;
            break;
        case MGMKEY_Right:
            if (bWholeLine)
                Widget.MoveFocus(MGMDIR_Right);
            else if (NextColumn())
                Widget.BeginFocus(0);
            else
                Widget.MoveFocus(MGMDIR_Right);
            bHandled = true;
            break;
        case MGMKEY_Home:
            if (SelectFirst()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            }
            bHandled = true;
            break;
        case MGMKEY_End:
            if (SelectLast()) {
                Widget.BeginFocus(0);
                SetPressed(MGMLIST_None);
                SetHovered(MGMLIST_None);
            }
            bHandled = true;
            break;
        }
    }
    return bHandled;
}

// MgmList::OnKeyUp
bool MgmList::OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyUp(Event);
    if (!bHandled && bEnabled) {
        switch (Event.Key) {
        case MGMKEY_Enter:
        case MGMKEY_ConfirmButton:
            Widget.Press();
            SetPressed(MGMLIST_None);
            SetHovered(MGMLIST_None);
            bHandled = true;
            break;
        case MGMKEY_Escape:
        case MGMKEY_CancelButton:
            Widget.Cancel();
            SetPressed(MGMLIST_None);
            SetHovered(MGMLIST_None);
            bHandled = true;
            break;
        }
    }
    return bHandled;
}

// MgmList::OnMouseDown
bool MgmList::OnMouseDown(MgmWidget &Owner, const MgmMouseEvent &Event)
{
    Owner.MouseDown(Event);
    if (bEnabled) {
        SetPressed(FindPart(Event.Position));
        SetHovered(Pressed);
    }
    return !bEnabled;
}

// MgmList::OnMouseUp
bool MgmList::OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    Widget.MouseUp(Event);
    if (bEnabled) {
        if (Up.Area && UpBounds.Contains(Event.Position) && Pressed == MGMLIST_Up) {
            if (SelectPrevious())
                Widget.BeginFocus(0);
        } else if (Down.Area && DownBounds.Contains(Event.Position) && Pressed == MGMLIST_Down) {
            if (SelectNext())
                Widget.BeginFocus(0);
        } else {
            INT Line = FindLine(Event.Position);
            if (Line >= 0 && Line == Pressed) {
                Select(Line, false);
                Widget.BeginFocus(0);
                Widget.Press();
            }
        }
        SetPressed(MGMLIST_None);
    }
    return !bEnabled;
}

// MgmList::OnMouseMove
bool MgmList::OnMouseMove(MgmWidget &Owner, const MgmMouseEvent &Event)
{
    Owner.MouseMove(Event);
    if (bEnabled) {
        SetHovered(FindPart(Event.Position));
        if (Pressed != Hovered)
            SetPressed(MGMLIST_None);
    }
    return !bEnabled;
}

// MgmList::OnMouseLeave
bool MgmList::OnMouseLeave(MgmWidget &Widget)
{
    Widget.MouseLeave();
    if (bEnabled) {
        SetPressed(MGMLIST_None);
        SetHovered(MGMLIST_None);
    }
    return !bEnabled;
}

// MgmList::Clear
void MgmList::Clear()
{
    Lines.clear();
    Select(-1, false);
    Shown.First = 0;
    Shown.Count = 0;
}

// MgmList::MgmList
MgmList::MgmList(BYTE bInCentered, BYTE bInShowSelection, BYTE bInKeepSelection)
    : UpTime(0.0f), DownTime(0.0f), bUpPlaying(true), bDownPlaying(true), VisibleCount(0), Selected(-1),
      Pressed(MGMLIST_None), Hovered(MGMLIST_None), Orientation(0), bEnabled(1),
      bShowSelection(bInShowSelection), bKeepSelection(bInKeepSelection), bCentered(bInCentered),
      bSelecting(0), bUnk_20(1), DrawnLine(0), Column(-1), bWholeLine(true)
{
    Keyframe = new MgmPositionKeyframe;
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
