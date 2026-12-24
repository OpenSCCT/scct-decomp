// labels.cpp -- labels and frames
//
// The names of the functions are invented. Those of the classes are the names of their window classes.
#include "window.h"
#include "window_resources.h"

#define DT_VCENTER 0x0004
#define DT_SINGLELINE 0x0020

// WCustomLabel::OnPaint: draws the text in the middle of the height.
void WCustomLabel::OnPaint()
{
    PAINTSTRUCT PS;
    HDC DC = BeginPaint(*this, &PS);
    FRect Rect = GetClientRect();
    FillRect(DC, Rect, BrushGray80);
    HGDIOBJ Previous = SelectObject(DC, GetStockObject(DEFAULT_GUI_FONT));
    FString Text = GetText();
    SetBkMode(DC, TRANSPARENT);
    WINDOW_CALL(DrawTextW(DC, *Text, Text.Len(), Rect, DT_VCENTER | DT_SINGLELINE),
        DrawTextA(DC, TCHAR_TO_ANSI(*Text), Text.Len(), Rect, DT_VCENTER | DT_SINGLELINE));
    SelectObject(DC, Previous);
    EndPaint(*this, &PS);
}

// WGroupBox::OpenWindow
void WGroupBox::OpenWindow(UBOOL bVisible, DWORD Style)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | BS_GROUPBOX | (bVisible ? WS_VISIBLE : 0) | Style,
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}
