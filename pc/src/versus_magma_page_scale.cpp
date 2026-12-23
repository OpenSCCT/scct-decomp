// versus_magma_page_scale.cpp -- how the engine's menu system fits a page into the canvas
#include "versus_mgm_menu_system.h"

// FMagmaManager::ComputeAspectScale
FLOAT FMagmaManager::ComputeAspectScale(INT Width, INT Height)
{
    if ((FLOAT)CanvasWidth > (FLOAT)CanvasHeight * (4.0f / 3.0f))
        return (1.0f / (FLOAT)Width) * (FLOAT)CanvasHeight * (4.0f / 3.0f);
    return (1.0f / (FLOAT)Height) * (FLOAT)CanvasWidth * (3.0f / 4.0f);
}

// Scaffolding for the link, not part of the unit.
#pragma inline_depth(0)
FLOAT Driver_152560(INT Width, INT Height)
{
    return GMgmMenuSystem->ComputeAspectScale(Width, Height);
}
#pragma inline_depth()
