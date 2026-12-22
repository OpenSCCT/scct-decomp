#ifndef VERSUS_MGM_RENDER_STATE_H
#define VERSUS_MGM_RENDER_STATE_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_mgm_keyframes.h"

// Four color components.
class FMagmaColor {
public:
    FLOAT B;
    FLOAT G;
    FLOAT R;
    FLOAT A;

    FMagmaColor();
    FMagmaColor(FLOAT InB, FLOAT InG, FLOAT InR, FLOAT InA) : B(InB), G(InG), R(InR), A(InA) {}
    ~FMagmaColor() {}
};

// The state pages draw with: stacks of positions, colors and depth values. Class and member names
// are invented.
class MgmRenderState {
public:
    MgmRenderState();
    ~MgmRenderState();

    // Puts the depth values back to where a frame starts.
    void ResetDepth()
    {
        Depth = 1.0f;
        SavedDepth = 1.0f;
        DepthStep = 0.01f;
        Modes[Level] = 0;
        PreviousModes[Level] = 0;
        bDepthChanged = 1;
    }

    BYTE PositionCount;
    MgmPositionKeyframe Positions[10];
    INT unk_a4;
    INT unk_a8;
    short CanvasWidth;
    short CanvasHeight;
    BYTE ColorCount;
    FMagmaColor Colors[10];
    BYTE Level;
    INT Modes[10];
    INT PreviousModes[10];
    FLOAT Depth;
    FLOAT SavedDepth;
    FLOAT DepthStep;
    FLOAT LevelDepths[10];
    BYTE bDepthChanged;
    INT unk_1e0;
};

extern MgmRenderState *GMgmRenderState;

#endif
