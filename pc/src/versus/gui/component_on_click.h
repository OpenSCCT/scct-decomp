// component_on_click.h -- UGUIComponent::delegateOnClick for the sources that call it
#ifndef VERSUS_GUI_COMPONENT_ON_CLICK_H
#define VERSUS_GUI_COMPONENT_ON_CLICK_H

#include "gui_core.h"

// UGUIComponent::delegateOnClick
inline BITFIELD UGUIComponent::delegateOnClick(UGUIComponent *Sender)
{
    FGUIComponent_OnClick_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.Sender = Sender;
    ProcessDelegate(NAME_OnClick, &__OnClick__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

#endif
