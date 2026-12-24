// splitter.cpp -- WSplitterPane and WSplitter: two panes of a window and the bar between them.
// The names of both classes are the texts of their window classes.
#include "window_resources.h"

#define SPLITTER_WIDTH 6            // in pixels
#define IDC_SPLIT_NORTH_SOUTH 1102  // cursors of the module's resources, names invented
#define IDC_SPLIT_WEST_EAST 1103
#define WM_COMMAND 0x0111
#define ID_SPLITTER_MOVED 0x8038    // name invented

// WSplitterPane::OnPaint: fills the pane with the colour of buttons
void WSplitterPane::OnPaint()
{
    PAINTSTRUCT PS;
    HDC DC = BeginPaint(*this, &PS);
    FRect Rect = GetClientRect();
    FillRect(DC, Rect, GetSysColorBrush(COLOR_BTNFACE));
    EndPaint(*this, &PS);
}

// WSplitter::OnPaint: draws the bar, sunken while it is dragged
void WSplitter::OnPaint()
{
    PAINTSTRUCT PS;
    HDC DC = BeginPaint(*this, &PS);
    FRect Rect = GetClientRect();
    FillRect(DC, Rect, BrushButtonFace);
    DrawEdge(DC, Rect, GetCapture() == hWnd ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT);
    EndPaint(*this, &PS);
}

// WSplitter::OnSetCursor: shows the arrows of the direction in which the bar moves
UBOOL WSplitter::OnSetCursor()
{
    SetCursor(LoadCursorX(hInstanceWindow, MAKEINTRESOURCE(Vertical ? IDC_SPLIT_WEST_EAST : IDC_SPLIT_NORTH_SOUTH)));
    return 1;
}

// WSplitter::OnLeftButtonDown: begins to drag the bar
void WSplitter::OnLeftButtonDown()
{
    FPoint Point = GetCursorPos();
    SetCapture(*this);
    InvalidateRect(*this, 0, 1);
}

// WSplitter::UpdatePanes: moves the bar to its place and tells the owner and the owner's owner
void WSplitter::UpdatePanes()
{
    RECT Rect;
    ::GetClientRect(*OwnerWindow, &Rect);
    if (Vertical)
        ::MoveWindow(*this, (INT)((Rect.right - SPLITTER_WIDTH) * (Percent * 0.01f)), 0, SPLITTER_WIDTH, Rect.bottom, 1);
    else
        ::MoveWindow(*this, 0, (INT)((Rect.bottom - SPLITTER_WIDTH) * (Percent * 0.01f)), Rect.right, SPLITTER_WIDTH, 1);
    ((WSplitterContainer *)OwnerWindow)->ResizePanes();
    SendMessageX(*OwnerWindow->OwnerWindow, WM_COMMAND, ID_SPLITTER_MOVED, 0);
}

// WSplitterContainer::ResizePanes: gives each pane its side of the splitter and moves what is anchored
void WSplitterContainer::ResizePanes()
{
    if (!FirstPane)
        return;
    FRect Rect = GetClientRect();
    if (Splitter->Vertical) {
        FLOAT Pos = (Rect.Max.X - SPLITTER_WIDTH) * (Splitter->Percent * 0.01f);
        ::MoveWindow(*FirstPane, 0, 0, (INT)Pos, Rect.Max.Y, 1);
        FRect First = FirstPane->GetClientRect();
        ::MoveWindow(*SecondPane, (INT)(Pos + 6.f), 0, (INT)(Rect.Max.X - Pos - 6.f), Rect.Max.Y, 1);
    } else {
        FLOAT Pos = (Rect.Max.Y - SPLITTER_WIDTH) * (Splitter->Percent * 0.01f);
        ::MoveWindow(*FirstPane, 0, 0, Rect.Max.X, (INT)Pos, 1);
        FRect First = FirstPane->GetClientRect();
        ::MoveWindow(*SecondPane, 0, (INT)(Pos + 6.f), Rect.Max.X, (INT)(Rect.Max.Y - Pos - 6.f), 1);
    }
    if (Anchors)
        Anchors->Apply();
}

// WSplitterContainer::SetSplitterPercent: puts the bar at a part of the window
void WSplitterContainer::SetSplitterPercent(FLOAT Percent)
{
    Splitter->Percent = Percent;
    Splitter->UpdatePanes();
}

// WSplitterPane::WSplitterPane
WSplitterPane::WSplitterPane(WWindow *InOwner) : WWindow(L"WSplitterPane", InOwner)
{
}

WINDOW_FUNCTIONS(WSplitterPane)

// WSplitterPane::OpenWindow: creates the pane
void WSplitterPane::OpenWindow()
{
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, *OwnerWindow, 0, hInstance);
    SendMessageX(hWnd, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// WSplitter::WSplitter
WSplitter::WSplitter(WWindow *InOwner) : WWindow(L"WSplitter", InOwner)
{
}

WINDOW_FUNCTIONS(WSplitter)

// WSplitter::OpenWindow: creates the bar
void WSplitter::OpenWindow(UBOOL bVertical)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, *OwnerWindow, 0, hInstance);
    SendMessageX(hWnd, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    Vertical = bVertical;
}

// WSplitter::OnMouseMove: moves the bar with the mouse while it is dragged
void WSplitter::OnMouseMove(DWORD Flags, FPoint Location)
{
    if (GetCapture() == hWnd) {
        FRect Rect = OwnerWindow->GetClientRect();
        FPoint Cursor;
        ::GetCursorPos(Cursor);
        Cursor = OwnerWindow->ScreenToClient(Cursor);
        if (Vertical)
            Percent = (FLOAT)Cursor.X / (Rect.Max.X - SPLITTER_WIDTH) * 100.f;
        else
            Percent = (FLOAT)Cursor.Y / (Rect.Max.Y - SPLITTER_WIDTH) * 100.f;
        Percent = Max(Percent, 0.f);
        Percent = Min(Percent, 100.f);
        UpdatePanes();
    }
}

// WSplitterContainer::OpenWindow: creates the window, its bar at 15 percent of the width and both panes
void WSplitterContainer::OpenWindow(UBOOL bVertical)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, 0, 0, 0, 0,
        OwnerWindow ? OwnerWindow->hWnd : 0, 0, hInstance);
    SendMessageX(hWnd, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);

    Splitter = new(L"new") WSplitter(this);
    Splitter->OpenWindow(bVertical);
    Splitter->Percent = 15.f;
    Splitter->UpdatePanes();
    FirstPane = new(L"new") WSplitterPane(this);
    FirstPane->OpenWindow();
    SecondPane = new(L"new") WSplitterPane(this);
    SecondPane->OpenWindow();
}

// WSplitterContainer::OnDestroy: deletes the parts with the window
void WSplitterContainer::OnDestroy()
{
    WWindow::OnDestroy();
    delete Splitter;
    delete FirstPane;
    delete SecondPane;
}
