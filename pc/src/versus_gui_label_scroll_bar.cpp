// versus_gui_label_scroll_bar.cpp -- layout of the scroll bar beside a page of text
#include "versus_gui_script_layout.h"

// UGUIVertScrollBarLabel::PreDraw: the zone, the two buttons and the grip
void UGUIVertScrollBarLabel::PreDraw(UCanvas *Canvas)
{
    UGUIMultiComponent::PreDraw(Canvas);
    if (bVisible && MyLabel && MyLabel->ItemCount) {
        FLOAT Width = ActualWidth();
        FLOAT Height = ActualHeight();
        Controls(0)->SetPosition(Width, Height - Width * 2, ActualLeft(), ActualTop() + Width);
        Controls(1)->SetPosition(Width, Width, ActualLeft(), ActualTop());
        Controls(2)->SetPosition(Width, Width, ActualLeft(), ActualTop() + Height - Width);

        FLOAT ZoneHeight = Controls(0)->ActualHeight();   // NOTE: original never uses it
        GripHeight = 20.f;
        UGUIComponent *Zone = Controls(0);
        FLOAT Offset = (FLOAT)floor(((Zone->ActualHeight()) - GripHeight) * GripTop);
        FLOAT Y = Zone->ActualTop() + (INT)Offset;
        Controls(3)->SetPosition(Width - 2.f, GripHeight, ActualLeft() + 1.f, Y);
    }
}
