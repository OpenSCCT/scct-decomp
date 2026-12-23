// versus_mgm_area_draw.cpp -- draws the children of a Magma area

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_draw_state.h"

// MgmArea::Render
void MgmArea::Render()
{
    if (Visible) {
        for (MgmChildVector::iterator It = Children.begin(); It != Children.end(); ++It)
            (*It)->Draw();
    }
}

// MgmChild::Draw
void MgmChild::Draw()
{
    if (Suspended || !Visible || CurrentKey == -1)
        return;
    GMgmRenderState->SetMode(MaskMode);
    MgmDrawHandlerVector::reverse_iterator It;
    for (It = DrawHandlers.rbegin(); It != DrawHandlers.rend(); ++It)
        if ((*It)->bActive && (*It)->BeginDraw(this))
            break;
    Content->Draw();
    for (It = DrawHandlers.rbegin(); It != DrawHandlers.rend(); ++It)
        if ((*It)->bActive && (*It)->EndDraw(this))
            break;
}
