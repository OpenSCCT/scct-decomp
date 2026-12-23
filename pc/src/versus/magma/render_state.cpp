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

// MgmRenderState::PopPosition
void MgmRenderState::PopPosition()
{
    --PositionCount;
}

// MgmRenderState::Combine
void MgmRenderState::Combine(MgmKeyframe &Result, const MgmKeyframe &Source)
{
    Result.CopyFrom(Source);
    if (const MgmPositionKeyframe *Position = GetPosition())
        Result.Translate(*Position);
}

// MgmRenderState::PushDepth
void MgmRenderState::PushDepth()
{
    DepthStep = GMgmDepthScale * DepthStep;
    switch (Modes[Level]) {
    case 2:
        LevelDepths[Level] = Depth;
        Depth = SavedDepth;
        break;
    case 0:
        LevelDepths[Level] = Depth;
        break;
    }
    Modes[Level + 1] = Modes[Level];
    PreviousModes[Level + 1] = PreviousModes[Level];
    ++Level;
    PreviousModes[Level] = 0;
    bDepthChanged = 1;
}

// MgmRenderState::PopDepth
void MgmRenderState::PopDepth()
{
    --Level;
    DepthStep /= GMgmDepthScale;
    switch (Modes[Level]) {
    case 2:
        SavedDepth = Depth;
        Depth = LevelDepths[Level];
        break;
    case 0:
        SavedDepth = Depth;
        break;
    }
    bDepthChanged = 1;
}

// MgmRenderState::SetMode
void MgmRenderState::SetMode(INT Mode)
{
    INT Previous = Modes[Level];
    if (Mode != Previous && (Mode != 2 || Previous != 0)) {
        PreviousModes[Level] = Previous;
        Modes[Level] = Mode;
        if (Mode == 1) {
            SavedDepth = Depth;
            Depth -= DepthStep;
        }
        bDepthChanged = 1;
    }
}

// CreateMgmRenderState
void CreateMgmRenderState()
{
    GMgmRenderState = new MgmRenderState;
}

// DestroyMgmRenderState
void DestroyMgmRenderState()
{
    delete GMgmRenderState;
    GMgmRenderState = 0;
}

// MgmRenderState::PushPosition
void MgmRenderState::PushPosition(const MgmPositionKeyframe &Position)
{
    Positions[PositionCount] = Position;
    ++PositionCount;
}
