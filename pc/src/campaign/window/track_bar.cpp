// track_bar.cpp -- what the program sends to track, progress and scroll bars and what the first answers
//
// The messages identify the functions. Their names are invented.
#include "window.h"

#define WM_HSCROLL 0x0114
#define WM_VSCROLL 0x0115
#define TB_THUMBTRACK 5
#define TBS_AUTOTICKS 1
#define SBS_VERT 1
#define PBM_SETRANGE 0x0401
#define PBM_SETPOS 0x0402

// WTrackBar::InterceptControlCommand: calls the delegate for a moving or a released thumb.
UBOOL WTrackBar::InterceptControlCommand(UINT Message, UINT wParam, LONG lParam)
{
    if ((Message == WM_HSCROLL || Message == WM_VSCROLL) && LOWORD(wParam) == TB_THUMBTRACK) {
        ThumbTrackDelegate();
        return 1;
    } else if (Message == WM_HSCROLL || Message == WM_VSCROLL) {
        ThumbPositionDelegate();
        return 1;
    }
    return 0;
}

// WTrackBar::SetTicFreq
void WTrackBar::SetTicFreq(INT Frequency)
{
    SendMessageX(*this, TBM_SETTICFREQ, Frequency, 0);
}

// WTrackBar::SetPos
void WTrackBar::SetPos(INT Pos)
{
    SendMessageX(*this, TBM_SETPOS, 1, Pos);
}

// WTrackBar::GetPos
INT WTrackBar::GetPos()
{
    return SendMessageX(*this, TBM_GETPOS, 0, 0);
}

// WProgressBar::SetProgress: shows how much of the total is done.
void WProgressBar::SetProgress(__int64 Current, __int64 Total)
{
    INT NewPercent = (INT)(Current * 100 / Max<__int64>(Total, 1));
    if (NewPercent != Percent)
        SendMessageX(*this, PBM_SETPOS, NewPercent, 0);
    Percent = NewPercent;
}

// WTrackBar::OpenWindow
void WTrackBar::OpenWindow(UBOOL bVisible, UBOOL bEdge)
{
    PerformCreateWindowEx(bEdge ? WS_EX_CLIENTEDGE : 0, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0)
        | (ManualTicks ? 0 : TBS_AUTOTICKS), 0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
}

// WProgressBar::OpenWindow
void WProgressBar::OpenWindow(UBOOL bVisible)
{
    PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0),
        0, 0, 0, 0, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, PBM_SETRANGE, 0, 100);
}

// WScrollBar::OpenWindow
void WScrollBar::OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, UBOOL bVertical)
{
    PerformCreateWindowEx(0, 0, WS_CHILD | (bVertical ? SBS_VERT : 0),
        X, Y, Width, Height, *OwnerWindow, (HMENU)ControlId, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    if (bVisible)
        ShowWindow(*this, SW_SHOWNOACTIVATE);
}
