// context_menu.cpp -- the list that opens at the mouse
//
// The names are invented. Those of the page and its widgets are the program's.
#include "../core/compiled_out_check.h"
#include "context_menu.h"
#include "widget_access.h"
#include "../magma/interface/magma_manager.h"

// CContextMenu::CContextMenu
CContextMenu::CContextMenu(CMenuManager *InManager)
    : Manager(InManager), Package(0), Page(0), Menu(0), Lines(0), Listener(0), bInitialized(false)
{
}

// CContextMenu::~CContextMenu
CContextMenu::~CContextMenu()
{
}

// CContextMenu::Reset
bool CContextMenu::Reset()
{
    Package = 0;
    Page = 0;
    Menu = 0;
    Lines = 0;
    Manager = 0;
    Listener = 0;
    bInitialized = false;
    return true;
}

// CContextMenu::GetMenuPosition
void CContextMenu::GetMenuPosition(magma::List *List, magma::Point &Position)
{
    if (bInitialized && Lines) {
        magma::Region Bounds(0, 0, 0, 0);
        Lines->GetBounds(Bounds);
        magma::Point Mouse = Manager->GetPageStack()->mousePosition;
        int Width = 640;
        int Height = 480;
        GetMagmaManager()->GetScreenSize(Width, Height);
        if (Mouse.x - Bounds.left + Bounds.right > Width)
            Position.x = Width - Bounds.right + Bounds.left;
        else
            Position.x = Mouse.x;
        if (Mouse.y - Bounds.top + Bounds.bottom > Height)
            Position.y = Height - Bounds.bottom + Bounds.top;
        else
            Position.y = Mouse.y;
    }
}

// CContextMenu::Close
void CContextMenu::Close()
{
    if (Manager->IsTopPage("P_ContextMenu"))
        Manager->ShowPage(Page, false, true, 0);
}

// CContextMenu::Initialize
bool CContextMenu::Initialize()
{
    if (bInitialized)
        return false;
    Package = Manager->FindPackage("system_PC");
    if (!Package)
        return false;
    Page = static_cast<magma::Page *>(FindArea(Package, "P_ContextMenu"));
    if (!Page)
        return false;
    magma::Area *Cursor = FindArea(Package, "A_Cursor");
    if (Cursor)
        Page->PushCursor(static_cast<magma::Cursor *>(Cursor), true);
    Menu = FindChild(Page, ContextMenuListName);
    if (!Menu)
        return false;
    Lines = static_cast<magma::List *>(Menu->content);
    Page->PushWidgetHandler(new CContextMenuHandler(this));
    bInitialized = true;
    return true;
}

// CContextMenu::OnActivate
bool CContextMenu::OnActivate(magma::Widget &Widget)
{
    if (Widget.GetId() == magma::HashName(ContextMenuListName)) {
        Close();
        if (Listener) {
            INT Line = Lines->selected;
            Listener->OnLineChosen(Line, GetLineNumber(Lines, Line), Lines->GetLineText(Line));
            Listener = 0;
        }
        return true;
    }
    return false;
}

// CContextMenu::OnEscape
bool CContextMenu::OnEscape(magma::Widget &Widget)
{
    Close();
    if (Listener) {
        INT Line = Lines->selected;
        Listener->OnMenuCanceled(Line, GetLineNumber(Lines, Line), Lines->GetLineText(Line));
        Listener = 0;
    }
    return true;
}

// CContextMenu::OnMouseDown: a click beside the menu closes it
bool CContextMenu::OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Widget.GetId() == magma::HashName(ContextMenuCatchAllName)) {
        Close();
        if (Listener) {
            INT Line = Lines->selected;
            if (Line >= 0 && Lines->GetLineCount() > Line)
                Listener->OnMenuCanceled(Line, GetLineNumber(Lines, Line), Lines->GetLineText(Line));

            Listener = 0;
        }
        return true;
    }
    return false;
}

// CContextMenuHandler::OnActivate
bool CContextMenuHandler::OnActivate(magma::Widget &Widget)
{
    return Menu->OnActivate(Widget);
}

// CContextMenuHandler::OnEscape
bool CContextMenuHandler::OnEscape(magma::Widget &Widget)
{
    return Menu->OnEscape(Widget);
}

// CContextMenuHandler::OnMouseDown
bool CContextMenuHandler::OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    return Menu->OnMouseDown(Widget, Event);
}

// CContextMenu::Open
void CContextMenu::Open(const TArray<FString> &Texts, CContextMenuListener *InListener,
                        const TArray<FLOAT> *TimeOffsets, DWORD EnabledLines)
{
    if (bInitialized && Lines) {
        Page->focused = 0;
        Listener = InListener;
        Lines->Clear();
        for (INT i = 0; i < Texts.Num(); i++) {
            INT Line = Lines->AddLine(*Texts(i), 0);
            if (TimeOffsets)
                Lines->SetLineTimeOffset(Line, (INT)(*TimeOffsets)(i));
            if (!(EnabledLines & (1 << Line)))
                Lines->SetLineDisabled(Line, true);
        }
        Lines->SetLineLimit(Texts.Num());
        magma::Point Origin(0, 0);
        magma::Keyframe *Frame = Lines->keyframe;
        if (Frame)
            Frame->SetPosition(Origin);
        magma::Point Position(0, 0);
        GetMenuPosition(Lines, Position);
        Frame->SetPosition(Position);
        for (INT Key = 0; Key < Menu->GetKeyCount(); Key++) {
            magma::TimedKey *Timed = Menu->GetKey(Key);
            if (Timed) {
                magma::Keyframe *Value = Timed->value;
                if (Value)
                    Value->SetPosition(Position);
            }
        }
        if (!Manager->IsTopPage("P_ContextMenu"))
            Manager->ShowPage(Page, true, false, 0);
    }
}
