// versus_gui_small_controls.cpp -- overrides of the splitter, tab button, title bar and spin edit
//
// Member names and offsets are those the script packages record for the GUI package.
#include "versus_gui_control_layout.h"

enum { SPLIT_Vertical, SPLIT_Horizontal };
enum { TXTA_Left, TXTA_Center, TXTA_Right };

// UGUINumericEdit::Draw: places the edit box and the two spin buttons, then draws them
void UGUINumericEdit::Draw(UCanvas *Canvas)
{
    if (!bVisible)
        return;

    FLOAT Half = ActualHeight() * 0.5f;
    Controls(1)->WinWidth = Half + 1.f;
    Controls(2)->WinWidth = Half + 1.f;
    Controls(1)->WinHeight = Half;
    Controls(2)->WinHeight = Half;
    if (Justified == TXTA_Center) {
        Controls(0)->WinWidth = ActualWidth();
        Controls(0)->WinHeight = ActualHeight();
        Controls(0)->WinLeft = ActualLeft();
        Controls(0)->WinTop = ActualTop();
        Controls(1)->WinLeft = ActualLeft() + ActualWidth();
        Controls(1)->WinTop = ActualTop() + Half * 0.5f;
        Controls(2)->WinLeft = ActualLeft() - Half + 1.f;
        Controls(2)->WinTop = ActualTop() + Half * 0.5f;
    } else if (Justified == TXTA_Left) {
        Controls(0)->WinWidth = ActualWidth() - Half;
        Controls(0)->WinHeight = ActualHeight();
        Controls(0)->WinLeft = ActualLeft();
        Controls(0)->WinTop = ActualTop();
        Controls(1)->WinLeft = ActualLeft() + Controls(0)->WinWidth;
        Controls(2)->WinLeft = ActualLeft() + Controls(0)->WinWidth + 1.f;
        Controls(1)->WinTop = ActualTop();
        Controls(2)->WinTop = ActualTop() + Half;
    } else {
        Controls(1)->WinLeft = ActualLeft();
        Controls(2)->WinLeft = ActualLeft() + 1.f;
        Controls(1)->WinTop = ActualTop();
        Controls(2)->WinTop = ActualTop() + Half;
        Controls(0)->WinWidth = ActualWidth() - Half;
        Controls(0)->WinHeight = ActualHeight();
        Controls(0)->WinLeft = ActualLeft() + Half;
        Controls(0)->WinTop = ActualTop();
    }
    UGUIMultiComponent::Draw(Canvas);
}

// UGUITabControl, slot 41: asks the panel of the active tab when the control itself declines
UBOOL UGUITabControl::VirtualSlot41()
{
    if (UGUIComponent::VirtualSlot41())
        return 1;
    if (ActiveTab && ActiveTab->MyPanel)
        return ActiveTab->MyPanel->VirtualSlot41();
    return 0;
}

// UmoImageListMap::PreDraw: spreads the controls over the option's box
void UmoImageListMap::PreDraw(UCanvas *Canvas)
{
    UGUIMenuOption::PreDraw(Canvas);
    if (!MyComponent)
        return;

    Controls(2)->WinLeft = WinLeft;
    Controls(2)->WinTop = WinTop;
    Controls(2)->WinWidth = WinWidth * CaptionWidth;
    Controls(2)->WinHeight = 0.05f;
    Controls(3)->WinLeft = WinLeft + WinWidth;
    Controls(3)->WinTop = WinTop + WinHeight * 0.5f - 0.015f;
    Controls(3)->WinHeight = 0.024f;
    Controls(3)->WinWidth = 0.024f;
    Controls(4)->WinLeft = WinLeft + WinWidth * CaptionWidth + 0.015;
    Controls(4)->WinTop = WinTop + WinHeight * 0.5f - 0.015f;
    Controls(4)->WinHeight = 0.025f;
    Controls(4)->WinWidth = 0.025f;
    Controls(6)->WinTop = WinTop + Controls(2)->WinHeight;
    Controls(6)->WinLeft = WinLeft;
    Controls(6)->WinHeight = WinHeight - Controls(2)->WinHeight;
    Controls(6)->WinWidth = WinWidth * CaptionWidth;
    MyComponent->WinWidth = WinWidth - WinWidth * CaptionWidth - 0.048f;
    MyComponent->WinHeight = WinHeight;
    MyComponent->WinTop = WinTop;
    MyComponent->WinLeft = WinLeft + WinWidth * CaptionWidth + 0.048f;
}

// UGUITitleBar::PreDraw: takes the height from the text when asked to
void UGUITitleBar::PreDraw(UCanvas *Canvas)
{
    if (!Style)
        return;

    if (bUseTextHeight) {
        INT XL, YL;
        Style->TextSize(Canvas, 0, L"QWz,1", XL, YL);
        WinHeight = (FLOAT)(YL + Style->BorderOffsets[1] + Style->BorderOffsets[3]);
    }
    UGUIComponent::PreDraw(Canvas);
}

// UGUISplitter::PreDraw
void UGUISplitter::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);
    SplitterUpdatePositions();
}

// UGUISplitter::MouseHover: shows the resize cursor over the bar
UBOOL UGUISplitter::MouseHover()
{
    if (!bFixedSplitter) {
        FLOAT X1, Y1, X2, Y2;
        INT Cursor;
        if (SplitOrientation == SPLIT_Vertical) {
            X1 = ActualLeft();
            X2 = X1 + ActualWidth();
            Y1 = ActualTop() + (ActualHeight() - SplitAreaSize) * SplitPosition;
            Y2 = Y1 + SplitAreaSize;
            Cursor = 3;      // the vertical resize cursor
        } else {
            X1 = ActualLeft() + (ActualWidth() - SplitAreaSize) * SplitPosition;
            X2 = X1 + SplitAreaSize;
            Y1 = ActualTop();
            Y2 = Y1 + ActualHeight();
            Cursor = 5;      // the horizontal resize cursor
        }
        if (Controller->MouseX >= X1 && Controller->MouseX <= X2 && Controller->MouseY >= Y1
            && Controller->MouseY <= Y2) {
            MouseCursorIndex = Cursor;
            return 0;
        }
    }
    MouseCursorIndex = 0;
    return 0;
}

// UGUISplitter::MousePressed: captures the mouse when the bar is hit
UBOOL UGUISplitter::MousePressed(UBOOL IsRepeat)
{
    if (!Controller)
        return 1;

    UGUIComponent::MousePressed(IsRepeat);
    if (IsRepeat)
        return 1;

    FLOAT X1, Y1, X2, Y2;
    switch (SplitOrientation) {
    case SPLIT_Vertical:
        X1 = ActualLeft();
        X2 = X1 + ActualWidth();
        Y1 = ActualTop() + (ActualHeight() - SplitAreaSize) * SplitPosition;
        Y2 = Y1 + SplitAreaSize;
        break;

    case SPLIT_Horizontal:
        X1 = ActualLeft() + (ActualWidth() - SplitAreaSize) * SplitPosition;
        X2 = X1 + SplitAreaSize;
        Y1 = ActualTop();
        Y2 = Y1 + ActualHeight();
        break;

    default:
        return 1;
    }
    if (!bFixedSplitter && Controller->MouseX >= X1 && Controller->MouseX <= X2
        && Controller->MouseY >= Y1 && Controller->MouseY <= Y2) {
        bCaptureMouse = 1;
        return 1;
    }
    bCaptureMouse = 0;
    return 1;
}

// UGUITabButton::MousePressed: takes the focus and clicks at once
UBOOL UGUITabButton::MousePressed(UBOOL IsRepeat)
{
    if (!IsRepeat) {
        Controller->PlayInterfaceSound(OnClickSound);
        eventSetFocus(0);
        eventMenuStateChange(3);
        delegateOnClick(this);
    }
    return 1;
}

// UGUITabButton::Draw
void UGUITabButton::Draw(UCanvas *Canvas)
{
    if (!bForceFlash)
        UGUIButton::Draw(Canvas);
}
