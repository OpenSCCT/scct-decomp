// render_state.cpp -- creates and destroys the drawing state of the MGM library

#include "interface/library.h"
#include "draw_state.h"
#include "magma_globals.h"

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
