// versus_mgm_area_overrides.cpp -- ends the text and image a link shows for one element

#include "versus_mgm_heap.h"
#include "versus_mgm_draw_state.h"
#include "versus_mgm_contents.h"

// MgmAreaContent::ClearOverrides
void MgmAreaContent::ClearOverrides()
{
    GMgmRenderState->TextOverride = 0;
    GMgmRenderState->MaterialOverride = 0;
}

// MgmAreaContent::ClearDefaultText
void MgmAreaContent::ClearDefaultText()
{
    if (DefaultText && !bNamedText)
        DefaultText = 0;
}
