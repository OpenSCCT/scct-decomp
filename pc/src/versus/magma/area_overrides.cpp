// area_overrides.cpp -- ends the text and image a link shows for one element

#include "heap.h"
#include "draw_state.h"
#include "contents.h"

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
