// versus_mgm_render_state.cpp -- creates and destroys the drawing state of the MGM library

#include "versus_magma_library.h"
#include "versus_mgm_draw_state.h"
#include "versus_mgm_globals.h"

// MgmRenderState::MgmRenderState
MgmRenderState::MgmRenderState()
    : PositionCount(0), TextOverride(0), MaterialOverride(0), CanvasWidth(640), CanvasHeight(480), ColorCount(0),
      Level(0)
{
    Colors[ColorCount] = FMagmaColor(1.0f, 1.0f, 1.0f, 1.0f);
    ResetDepth();
    unk_1e0 = -1;
}

// MgmRenderState::~MgmRenderState
MgmRenderState::~MgmRenderState()
{
}

// CreateMgmRenderState
void CreateMgmRenderState()
{
    GMgmRenderState = new MgmRenderState;
}
