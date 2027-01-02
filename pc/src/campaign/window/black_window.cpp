// black_window.cpp -- a window that is all black. Nothing in the executable refers to it. The class is invented.
#include "window_resources.h"

// VIEW: a class of its own that no shared header has
class WBlackWindow : public WWindow {
public:
    virtual void OnPaint();
};

// WBlackWindow::OnPaint: fills the window
void WBlackWindow::OnPaint()
{
    PAINTSTRUCT PS;
    HDC DC = BeginPaint(*this, &PS);
    FRect Rect = GetClientRect();
    FillRect(DC, Rect, BrushBlack);
    EndPaint(*this, &PS);
}
