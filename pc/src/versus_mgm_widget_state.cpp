// versus_mgm_widget_state.cpp -- the state a Magma widget shows

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmWidget::GetState
INT MgmWidget::GetState() const
{
    if (!bEnabled)
        return 2;
    if (bPressed)
        return 1;
    if (bHovered)
        return 4;
    return bFocused ? 3 : 0;
}
