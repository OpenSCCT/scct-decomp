// procedural_shaders.h -- the shaders that draw rain drops and the strokes of a mop into a texture
//
// The data members are those of the script classes, the names of the functions are invented.
#ifndef CAMPAIGN_MATERIALS_PROCEDURAL_SHADERS_H
#define CAMPAIGN_MATERIALS_PROCEDURAL_SHADERS_H

#include "procedural_texture_object.h"
#include "../engine/viewport.h"

// VIEW: part of UProceduralTexture, to be joined with procedural_texture_object.h
class CProceduralTarget : public UProceduralTexture {
public:
    virtual UBOOL MustClear();                                                      // 74

    void FinishDraw(FRenderInterface *RI);                                          // 0x748f0, EndDraw there
};

// Engine.RainDropShader.RainDrop: 0x14 bytes
struct FRainDrop {
    FLOAT PosX;                     // 0x0
    FLOAT PosY;                     // 0x4
    FLOAT Size;                     // 0x8
    FLOAT Age;                      // 0xc
    INT Type;                       // 0x10
};

// Engine.RainDropShader: 0x60 bytes. Vtable at VA 0x110d3758.
class URainDropShader : public UProceduralShader {
public:
    void SpawnRainDrop(INT Index);                                                  // 0x129b50
    virtual UBOOL Prepare(UViewport *Viewport, FLOAT Time);                         // 26: 0x129c30
    virtual UBOOL Draw(FRenderInterface *RI, UProceduralTexture *Texture);          // 27: 0x129dc0

    UTexture *BaseTexture;          // 0x28
    INT FramesU;                    // 0x2c
    INT FramesV;                    // 0x30
    FRange RainDropSize;            // 0x34
    FRange Lifetime;                // 0x3c
    INT MaxRainDropCount;           // 0x44
    INT TargetRainDropCount;        // 0x48
    FLOAT lastUpdateTime;           // 0x4c
    INT ActiveRainDropCount;        // 0x50
    TArrayNoInit<FRainDrop> RainDrops;  // 0x54
};

// Engine.CleanerShader.BrushParameters: 0x8 bytes
struct FBrushParameters {
    FLOAT SizeX;                    // 0x0
    FLOAT SizeY;                    // 0x4
};

// Engine.CleanerShader.BrushPos: 0x10 bytes
struct FBrushPos {
    INT BrushType;                  // 0x0
    FLOAT PosX;                     // 0x4
    FLOAT PosY;                     // 0x8
    FLOAT Orientation;              // 0xc
};

// Engine.CleanerShader: 0x54 bytes
class UCleanerShader : public UProceduralShader {
public:
    void AddBrush(INT Brush, FLOAT U, FLOAT V, FLOAT Orientation);                  // 0x129fb0
    virtual UBOOL Draw(FRenderInterface *RI, UProceduralTexture *Texture);          // 27: 0x12a060

    UTexture *BrushTexture;         // 0x28
    TArrayNoInit<FBrushParameters> BrushTypes;      // 0x2c
    TArrayNoInit<FBrushPos> BrushPositions;         // 0x38
    FLOAT PanU;                     // 0x44
    FLOAT PanV;                     // 0x48
    FLOAT ScalingU;                 // 0x4c
    FLOAT ScalingV;                 // 0x50
};

#endif // CAMPAIGN_MATERIALS_PROCEDURAL_SHADERS_H
