// versus_property_item_view.cpp -- the mouse, the focus and the text of a property's line
#include "versus_property_items.h"
#include "versus_window_cursor.inl"

#define EM_GETMODIFY 0x00b8
#define IDC_SPLITTER ((const TCHAR *)1103)

typedef struct HICON__ *HCURSOR;
extern "C" {
__declspec(dllimport) LONG __stdcall SendMessageW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) HCURSOR __stdcall LoadCursorW(HINSTANCE Instance, const TCHAR *Name);
__declspec(dllimport) HCURSOR __stdcall SetCursor(HCURSOR Cursor);
}

inline INT Abs(INT A) { return A >= 0 ? A : -A; }

// FPropertyItem::GetCaption: the property's name.
FString FPropertyItem::GetCaption()
{
    return FString(*Name);
}

// FPropertyItem::SetCursor: a splitter cursor over the line between name and value.
UBOOL FPropertyItem::SetCursor()
{
    INT X = OwnerProperties->GetCursorPos().X - GetRect().Min.X;
    X -= OwnerProperties->GetDividerWidth();
    if (Abs(X) <= 2) {
        ::SetCursor(LoadCursorW(hInstanceWindow, IDC_SPLITTER));
        return 1;
    }
    return 0;
}

// FTreeItem::OnItemLeftMouseDown again. The executable has it as a function of its own too, and the
// one below has it expanded, so its body must be visible here.
inline void FTreeItem::OnItemLeftMouseDown(FPoint Point)
{
    if (Expandable)
        ToggleExpansion();
}

// FPropertyItem::OnItemLeftMouseDown: a press on the line between name and value drags it.
void FPropertyItem::OnItemLeftMouseDown(FPoint Point)
{
    INT X = OwnerProperties->GetCursorPos().X - GetRect().Min.X;
    X -= OwnerProperties->GetDividerWidth();
    if (Abs(X) <= 2) {
        OwnerProperties->BeginSplitterDrag();
        throw (TCHAR *)L"NoRoute";
    }
    FTreeItem::OnItemLeftMouseDown(Point);
}

// FPropertyItem::GetBase
BYTE *FPropertyItem::GetBase(BYTE *Base)
{
    return Parent->GetContents(Base) + _Offset;
}

// FPropertyItem::SetFocusToItem
void FPropertyItem::SetFocusToItem()
{
    if (EditControl)
        SetFocus(*EditControl);
    else if (TrackControl)
        SetFocus(*TrackControl);
    else if (ComboControl)
        SetFocus(*ComboControl);
}

// FPropertyItem::OnTrackBarThumbPosition: takes the value the track bar was left at.
void FPropertyItem::OnTrackBarThumbPosition()
{
    OnTrackBarThumbTrack();
    ReceiveFromControl();
    if (EditControl) {
        SetFocus(*EditControl);
        SendMessageW(*EditControl, EM_SETSEL, 0, EditControl->GetText().Len());
        Redraw();
    }
}

// FPropertyItem::OnBrowse
void FPropertyItem::OnBrowse()
{
    TCHAR Command[256];
    UClass *PropertyClass = ((UObjectProperty *)Property)->PropertyClass;
    appSprintf(Command, L"BROWSECLASS CLASS=%s",
        PropertyClass ? *PropertyClass->GetFName() : L"Texture");
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, Command);
    Redraw();
}

// FPropertyItem::OnUseCurrent
void FPropertyItem::OnUseCurrent()
{
    TCHAR Command[256];
    UClass *PropertyClass = ((UObjectProperty *)Property)->PropertyClass;
    appSprintf(Command, L"USECURRENT CLASS=%s",
        PropertyClass ? *PropertyClass->GetFName() : L"Texture");
    if (OwnerProperties->NotifyHook)
        OwnerProperties->NotifyHook->NotifyExec(OwnerProperties, Command);
    Redraw();
    if (EditInline) {
        Collapse();
        Expand();
        if (Children.Num())
            Children(0)->Expand();
    }
}

// FPropertyItem::ReceiveFromControl: stores what was typed or chosen.
void FPropertyItem::ReceiveFromControl()
{
    if (EditControl) {
        if (SendMessageX(*EditControl, EM_GETMODIFY, 0, 0)) {
            SetValue(*EditControl->GetText());
            if (EditInline)
                Collapse();
        }
    } else if (ComboControl) {
        if (ComboChanged)
            SetValue(*ComboControl->GetString(ComboControl->GetCurrent()));
        ComboChanged = 0;
    }
}
