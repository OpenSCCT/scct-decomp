// versus_property_item_controls.cpp -- what the buttons and controls of a property's line do
#include "versus_property_items.h"

// FPropertyItem::GetContents: the value of an array is the list it points to.
BYTE *FPropertyItem::GetContents(BYTE *Base)
{
    Base = GetBase(Base);
    if (Cast<UArrayProperty>(Property))
        Base = *(BYTE **)Base;
    return Base;
}

// FPropertyItem::OnItemKillFocus: takes the value from the control unless told to abandon it.
void FPropertyItem::OnItemKillFocus(UBOOL bAbort)
{
    if (!bAbort)
        ReceiveFromControl();
    delete EditControl;
    EditControl = 0;
    delete TrackControl;
    TrackControl = 0;
    delete ComboControl;
    ComboControl = 0;
    delete HolderControl;
    HolderControl = 0;
    FTreeItem::OnItemKillFocus(bAbort);
}

// FPropertyItem::OnTrackBarThumbTrack: the text follows the track bar.
void FPropertyItem::OnTrackBarThumbTrack()
{
    if (TrackControl && EditControl) {
        TCHAR Text[256];
        appSprintf(Text, L"%i", TrackControl->GetPos());
        EditControl->SetText(Text);
        EditControl->SetModify(1);
        UpdateWindow(*EditControl);
    }
}

// FPropertyItem::OnArrayEmpty
void FPropertyItem::OnArrayEmpty()
{
    TArray<BYTE> *Array = (TArray<BYTE> *)GetReadAddress(this, 1);
    if (Array) {
        Collapse();
        Array->Empty();
        Expand();
        NotifyChange();
    }
}

// FPropertyItem::OnUseColor
void FPropertyItem::OnUseColor()
{
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, L"USECOLOR");
    Collapse();
    Redraw();
}

// FPropertyItem::OnFindActor
void FPropertyItem::OnFindActor()
{
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, L"FINDACTOR");
    Collapse();
    Redraw();
}

// FPropertyItem::OnClear
void FPropertyItem::OnClear()
{
    SetValue(L"None");
    Redraw();
    if (EditInline) {
        Collapse();
        Expand();
    }
}

// FPropertyItem::Advance: a double click steps through the choices of a list.
void FPropertyItem::Advance()
{
    if (ComboControl && ComboControl->GetCurrent() >= 0) {
        ComboControl->SetCurrent((ComboControl->GetCurrent() + 1) % ComboControl->GetCount());
        ComboChanged = 1;
    }
    ReceiveFromControl();
    SendToControl();
    Redraw();
}
