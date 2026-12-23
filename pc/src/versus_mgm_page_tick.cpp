// versus_mgm_page_tick.cpp -- advances a Magma page

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "unreal_types.h"



// MgmPage::Tick
void MgmPage::Tick(FLOAT DeltaSeconds)
{
    if (DeltaSeconds > 0.1f)
        DeltaSeconds = 0.1f;
    MgmArea::Tick(DeltaSeconds);
    if (!Cursors.empty())
        Cursors.back()->Tick(DeltaSeconds);
    for (MgmPageHandlerVector::reverse_iterator It = Handlers.rbegin(); It != Handlers.rend(); ++It)
        if ((*It)->bActive && (*It)->OnTick(this, DeltaSeconds))
            break;
}
