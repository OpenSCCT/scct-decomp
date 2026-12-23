// versus_mgm_draw_state.h -- the state the pages of the Magma library draw with
//
// Class and member names are invented.
#ifndef VERSUS_MGM_DRAW_STATE_H
#define VERSUS_MGM_DRAW_STATE_H

#include "versus_magma_color.h"
#include "versus_mgm_key_states.h"

// Stacks of positions, colors and depth values, and what a link draws in place of a child's own
// text and material. 0x1e4 bytes.
class MgmRenderState {
public:
    MgmRenderState();
    ~MgmRenderState();

    // Takes a keyframe and moves it by the current position.
    void Combine(MgmKeyframe &Result, const MgmKeyframe &Source);
    const MgmPositionKeyframe *GetPosition() const
    {
        return PositionCount ? &Positions[PositionCount - 1] : 0;
    }
    void PushPosition(const MgmPositionKeyframe &Position);
    void PopPosition();
    void PushDepth();
    void PopDepth();

    // Changes how the current level treats the depth values.
    void SetMode(INT Mode);
    void PushColor()
    {
        ++ColorCount;
        Colors[ColorCount] = Colors[ColorCount - 1];
    }
    void MultiplyColor(const FMagmaColor &Color) { Colors[ColorCount] *= Color; }
    void PopColor() { --ColorCount; }
    const FMagmaColor &GetColor() const { return Colors[ColorCount]; }
    INT GetMode() const { return Modes[Level]; }
    MgmMaterial *GetMaterial() const { return MaterialOverride; }
    short GetCanvasWidth() const { return CanvasWidth; }
    short GetCanvasHeight() const { return CanvasHeight; }
    void SetCanvasSize(short Width, short Height)
    {
        CanvasWidth = Width;
        CanvasHeight = Height;
    }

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
    const TCHAR *TextOverride;                  // 0xa4
    MgmMaterial *MaterialOverride;              // 0xa8
    short CanvasWidth;                          // 0xac
    short CanvasHeight;                         // 0xae
    BYTE ColorCount;                            // 0xb0
    FMagmaColor Colors[10];                     // 0xb4
    BYTE Level;                                 // 0x154
    INT Modes[10];                              // 0x158
    INT PreviousModes[10];                      // 0x180
    FLOAT Depth;                                // 0x1a8
    FLOAT SavedDepth;                           // 0x1ac
    FLOAT DepthStep;                            // 0x1b0
    FLOAT LevelDepths[10];                      // 0x1b4
    BYTE bDepthChanged;                         // 0x1dc
    INT unk_1e0;
};

extern MgmRenderState *GMgmRenderState;

// How much finer the depth steps get with each level: 0.01.
extern const FLOAT GMgmDepthScale;

#endif
