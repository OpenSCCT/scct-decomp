// versus_gui_scroll_layout.cpp -- layout of scroll bars and of the boxes that hold a list
#include "versus_gui_script_layout.h"

// UGUIHorzScrollBar::PreDraw -- the zone, the two buttons, then the grip
// BUG: the second button is sized Width by Width and the third is placed one Width too far
// left: the two sizes are swapped.
void UGUIHorzScrollBar::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);
    if (bVisible && MyList && MyList->ItemCount) {
        FLOAT Width = ActualWidth();
        FLOAT Height = ActualHeight();
        Controls(0)->SetPosition(Width - Height * 2, Height, ActualLeft() + Height, ActualTop());
        Controls(1)->SetPosition(Width, Width, ActualLeft(), ActualTop());
        Controls(2)->SetPosition(Height, Height, ActualLeft() + Height - Width, ActualTop());

        FLOAT ZoneWidth = Controls(0)->ActualWidth();
        GripWidth = (FLOAT)MyList->ItemsPerPage / MyList->ItemCount * ZoneWidth;
        if (GripWidth < 12.f)
            GripWidth = 12.f;
        UGUIComponent *Zone = Controls(0);
        FLOAT Offset = (FLOAT)floor((ZoneWidth - GripWidth) * GripLeft);
        FLOAT X = Zone->ActualLeft() + (INT)Offset;
        Controls(3)->SetPosition(GripWidth, Height, X, ActualTop());
    }
}

// UGUIMultiColumnListBox::PreDraw -- the header above the list, the scroll bar beside it
void UGUIMultiColumnListBox::PreDraw(UCanvas *Canvas)
{
    UGUIListBoxBase::PreDraw(Canvas);
    if (bVisible) {
        FLOAT BarHeight = Controls(2)->ActualHeight();
        Controls(1)->WinWidth = BarHeight;
        Controls(0)->SetPosition(ActualWidth(), ActualHeight() - BarHeight, ActualLeft(),
            ActualTop() + BarHeight);
        Controls(0)->bVisible = Controls(0)->WinHeight > 0.f;
        Controls(1)->SetPosition(BarHeight, ActualHeight() - BarHeight,
            ActualLeft() + 3.f + Controls(0)->ActualWidth(), ActualTop() + BarHeight + 1.f);
        Controls(2)->bVisible = ActualHeight() > BarHeight;
        Controls(2)->SetPosition(ActualWidth(), BarHeight, ActualLeft(), ActualTop());
    }
}

// UGUIMultiColumnListHeader::MouseMove -- drags the edge of a column
UBOOL UGUIMultiColumnListHeader::MouseMove(INT XDelta, INT YDelta)
{
    if (MenuState == 3) {
        if (bCaptureMouse)
            delegateOnCapturedMouseMove((FLOAT)XDelta, (FLOAT)YDelta);
        if (MenuState == 3 && SizingCol >= 0 && SizingCol < MyList->ColumnWidths.Num()) {
            FLOAT X = ActualLeft();
            for (INT i = 0; i < SizingCol; i++)
                X += MyList->ColumnWidths(i);
            MyList->ColumnWidths(SizingCol) =
                Clamp(Controller->MouseX - X, 0.f, ActualLeft() + ActualWidth() - X);
            MyList->eventOnColumnSized(SizingCol);
            return 0;
        }
    }
    bCaptureMouse = 0;
    SizingCol = -1;
    return 0;
}

// UGUIMultiPageLabelBox::PreDraw -- the bar shows only when the text does not fit
void UGUIMultiPageLabelBox::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);
    if (bVisible) {
        UGUIMultiPageLabel *Label = (UGUIMultiPageLabel *)Controls(0);
        if (Label->MaxLines > 0 && Label->ItemCount > Label->MaxLines)
            Controls(1)->bVisible = 1;
        else
            Controls(1)->bVisible = 0;
        FLOAT BarWidth;
        if (Controls(1)->bVisible)
            BarWidth = Controls(1)->ActualWidth();
        else
            BarWidth = 0.f;
        Controls(0)->SetPosition(ActualWidth() - BarWidth, ActualHeight(), ActualLeft(),
            ActualTop());
        Controls(1)->SetPosition(Controls(1)->ActualWidth(), ActualHeight(),
            Controls(0)->ActualLeft() + Controls(0)->ActualWidth(), ActualTop());
    }
}
