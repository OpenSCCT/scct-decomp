// render_state.h -- the state the pages of the Magma library draw with
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_RENDER_STATE_H
#define CAMPAIGN_MAGMA_RENDER_STATE_H

#include "keyframes.h"

namespace magma {

// A color of four floats, in the order of a packed color's bytes.
struct LinearColor {
    LinearColor() : blue(1.0f), green(1.0f), red(1.0f), alpha(1.0f) {}
    LinearColor(float inBlue, float inGreen, float inRed, float inAlpha)
        : blue(inBlue), green(inGreen), red(inRed), alpha(inAlpha) {}
    LinearColor(Color color)
    {
        const float scale = 1.0f / 255.0f;
        blue = color.blue * scale;
        green = color.green * scale;
        red = color.red * scale;
        alpha = color.alpha * scale;
    }

    LinearColor &operator*=(const LinearColor &other)
    {
        blue *= other.blue;
        green *= other.green;
        red *= other.red;
        alpha *= other.alpha;
        return *this;
    }

    // The nearest packed color.
    Color ToColor() const;

    float blue, green, red, alpha;
};

// The library's name table for how a child takes part in masking, in its order.
enum MaskMode {
    MASK_None,
    MASK_Set,
    MASK_Use
};

// Stacks of positions, colors and depth values, and what a link draws in place of a child's own
// text and material.
class RenderState {
public:
    enum { Depth = 10 };

    DECLARE_MAGMA_ALLOCATION

    RenderState();
    ~RenderState();

    const PositionKeyframe *GetPosition() const { return positionCount ? &positions[positionCount - 1] : 0; }
    void PushPosition(const PositionKeyframe &position);
    void PopPosition();

    // Takes a keyframe and moves it by the current position.
    void Combine(Keyframe &result, const Keyframe &source);
    void PushDepth();
    void PopDepth();

    // Changes how the current level treats the depth values.
    void SetMode(int mode);
    void PushColor()
    {
        ++colorCount;
        colors[colorCount] = colors[colorCount - 1];
    }
    void MultiplyColor(const LinearColor &color) { colors[colorCount] *= color; }
    void PopColor() { --colorCount; }
    const LinearColor &GetColor() const { return colors[colorCount]; }
    void SetColor(const LinearColor &color) { colors[colorCount] = color; }

    short GetCanvasHeight() const { return canvasHeight; }
    void SetCanvasSize(short width, short height)
    {
        canvasWidth = width;
        canvasHeight = height;
    }
    const wchar_t *GetTextOverride() const { return textOverride; }
    void SetTextOverride(const wchar_t *text) { textOverride = text; }
    void SetMaterialOverride(Material *material) { materialOverride = material; }

    // Puts the depth values back to where a frame starts.
    void ResetDepth()
    {
        depth = 1.0f;
        savedDepth = 1.0f;
        depthStep = 0.01f;
        modes[level] = 0;
        previousModes[level] = 0;
        depthChanged = true;
    }
    void ForgetBlending() { lastBlending = -1; }
    void ForgetAddressing()
    {
        lastAddressingU = -1;
        lastAddressingV = -1;
    }

    unsigned char positionCount;
    PositionKeyframe positions[Depth];
    const wchar_t *textOverride;
    Material *materialOverride;
    short canvasWidth;
    short canvasHeight;
    unsigned char colorCount;
    LinearColor colors[Depth];
    unsigned char level;
    int modes[Depth];
    int previousModes[Depth];
    float depth;
    float savedDepth;
    float depthStep;
    float levelDepths[Depth];
    bool depthChanged;
    int lastBlending;
    int lastAddressingU;
    int lastAddressingV;
};

extern RenderState *renderState;

void CreateRenderState();
void DestroyRenderState();

} // namespace magma

#endif // CAMPAIGN_MAGMA_RENDER_STATE_H
