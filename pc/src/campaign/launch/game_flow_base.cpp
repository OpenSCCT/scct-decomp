// game_flow_base.cpp -- the making and the end of the base of the game's flow
//
// The names are those of engine/game_flow_screens.h.
#include "game_flow_views.h"

// FGameFlowBase::FGameFlowBase: nothing kept yet, and everything reset.
FGameFlowBase::FGameFlowBase() : unk_8(0), unk_c(0), FramesLeft(0), unk_ec(0)
{
    Reset(1);
}

// FGameFlowBase::~FGameFlowBase: nothing of its own.
FGameFlowBase::~FGameFlowBase()
{
}

// FGameFlowBase::GetViewport: the first window of the program, or the one that the flow keeps itself.
UViewport *FGameFlowBase::GetViewport()
{
    if (Engine && Engine->Client && Engine->Client->ViewportCount)
        return Engine->Client->Viewports[0];
    return Viewport;
}
