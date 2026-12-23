// widget_state.cpp -- the state a Magma widget shows

#include "heap.h"
#include "contents.h"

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
