// component_on_captured_mouse_move.h -- UGUIComponent::delegateOnCapturedMouseMove for the sources that call it
#ifndef VERSUS_GUI_COMPONENT_ON_CAPTURED_MOUSE_MOVE_H
#define VERSUS_GUI_COMPONENT_ON_CAPTURED_MOUSE_MOVE_H

#include "gui_core.h"

// UGUIComponent::delegateOnCapturedMouseMove
inline BITFIELD UGUIComponent::delegateOnCapturedMouseMove(FLOAT DeltaX, FLOAT DeltaY)
{
    FGUIComponent_OnCapturedMouseMove_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.DeltaX = DeltaX;
    Parms.DeltaY = DeltaY;
    ProcessDelegate(NAME_OnCapturedMouseMove, &__OnCapturedMouseMove__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

#endif
