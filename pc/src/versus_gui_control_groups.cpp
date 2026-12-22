// versus_gui_control_groups.cpp -- controls that hold other controls
#include "versus_gui_script_layout.h"

// UGUIMultiComponent::PerformInBounds
UBOOL UGUIMultiComponent::PerformInBounds(INT MouseX, INT MouseY)
{
    if (!bVisible)
        return 0;
    for (INT i = 0; i < Controls.Num(); i++)
        if (Controls(i)->PerformInBounds(MouseX, MouseY))
            return 1;
    return UGUIComponent::PerformInBounds(MouseX, MouseY);
}

// UGUIMultiComponent::PreDraw
void UGUIMultiComponent::PreDraw(UCanvas *Canvas)
{
    UGUIComponent::PreDraw(Canvas);
    for (INT i = 0; i < Controls.Num(); i++)
        if (Controls(i))
            Controls(i)->PreDraw(Canvas);
}

// UGUIMultiComponent::Draw
void UGUIMultiComponent::Draw(UCanvas *Canvas)
{
    if (bVisible) {
        UGUIComponent::Draw(Canvas);
        for (INT i = 0; i < Controls.Num(); i++)
            if (Controls(i)) {
                Controls(i)->SaveCanvasState(Canvas);
                Controls(i)->Draw(Canvas);
                Controls(i)->delegateOnDraw(Canvas);
                Controls(i)->RestoreCanvasState(Canvas);
            }
    }
}

// UGUITabButton::MouseReleased -- a tab clicks without the sound of a button
UBOOL UGUITabButton::MouseReleased()
{
    BYTE Sound = OnClickSound;
    OnClickSound = 0;
    UGUIComponent::MouseReleased();
    OnClickSound = Sound;
    return 1;
}

// UGUITabPanel::PreDraw
void UGUITabPanel::PreDraw(UCanvas *Canvas)
{
    if (bFillHeight)
        WinHeight = Canvas->ClipY - ActualTop();
    UGUIMultiComponent::PreDraw(Canvas);
}
