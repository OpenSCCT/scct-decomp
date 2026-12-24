// render_state.cpp -- the state the pages of the Magma library draw with
#include "render_state.h"

namespace magma {

// RenderState::PopPosition
void RenderState::PopPosition()
{
    --positionCount;
}

// RenderState::Combine
void RenderState::Combine(Keyframe &result, const Keyframe &source)
{
    result.CopyFrom(source);
    if (const PositionKeyframe *position = GetPosition())
        result.Translate(*position);
}

// RenderState::PushDepth
void RenderState::PushDepth()
{
    depthStep *= 0.01f;
    switch (modes[level]) {
    case MASK_Use:
        levelDepths[level] = depth;
        depth = savedDepth;
        break;
    case MASK_None:
        levelDepths[level] = depth;
        break;
    }
    modes[level + 1] = modes[level];
    previousModes[level + 1] = previousModes[level];
    ++level;
    previousModes[level] = MASK_None;
    depthChanged = true;
}

// RenderState::PopDepth
void RenderState::PopDepth()
{
    --level;
    depthStep *= 100.0f;
    switch (modes[level]) {
    case MASK_Use:
        savedDepth = depth;
        depth = levelDepths[level];
        break;
    case MASK_None:
        savedDepth = depth;
        break;
    }
    depthChanged = true;
}

// RenderState::SetMode
void RenderState::SetMode(int mode)
{
    int previous = modes[level];
    if (mode != previous && (mode != MASK_Use || previous != MASK_None)) {
        previousModes[level] = previous;
        modes[level] = mode;
        if (mode == MASK_Set) {
            savedDepth = depth;
            depth -= depthStep;
        }
        depthChanged = true;
    }
}

// RenderState::RenderState
RenderState::RenderState()
    : positionCount(0), textOverride(0), materialOverride(0), canvasWidth(640), canvasHeight(480), colorCount(0),
      level(0)
{
    SetColor(LinearColor(1.0f, 1.0f, 1.0f, 1.0f));
    ResetDepth();
    ForgetBlending();
    ForgetAddressing();
}

// RenderState::~RenderState
RenderState::~RenderState()
{
}

// CreateRenderState
void CreateRenderState()
{
    renderState = new RenderState;
}

// DestroyRenderState
void DestroyRenderState()
{
    delete renderState;
    renderState = 0;
}

// RenderState::PushPosition
void RenderState::PushPosition(const PositionKeyframe &position)
{
    positions[positionCount] = position;
    ++positionCount;
}

} // namespace magma
