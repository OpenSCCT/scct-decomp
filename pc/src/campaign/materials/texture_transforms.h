// texture_transforms.h -- the two kinds of movement a texture can have on a shader material
#ifndef CAMPAIGN_MATERIALS_TEXTURE_TRANSFORMS_H
#define CAMPAIGN_MATERIALS_TEXTURE_TRANSFORMS_H

#include "shader_materials.h"

// Engine.TexTransformBasic: 0x74 bytes
class UTexTransformBasic : public UTexTransform {
public:
    void Update(DOUBLE Time);
    void GetFlipParams(FTexFlipParams &Params);

    FLOAT ScalingU;  // 0x4c
    FLOAT ScalingV;  // 0x50
    FLOAT PanU;  // 0x54
    FLOAT PanV;  // 0x58
    FLOAT Roll;  // 0x5c
    FLOAT PanSpeedU;  // 0x60
    FLOAT PanSpeedV;  // 0x64
    FLOAT RollSpeed;  // 0x68
    FLOAT FramesU;  // 0x6c
    FLOAT FramesV;  // 0x70

    DECLARE_LAZY_CLASS(UTexTransformBasic)
};

// Engine.TexTransformOscillator: 0x80 bytes
class UTexTransformOscillator : public UTexTransform {
public:
    void Update(DOUBLE Time);
    void GetFlipParams(FTexFlipParams &Params);

    FLOAT ScalingU;  // 0x4c
    FLOAT ScalingV;  // 0x50
    FLOAT PanU;  // 0x54
    FLOAT PanV;  // 0x58
    FLOAT ScalingAmplU;  // 0x5c
    FLOAT ScalingAmplV;  // 0x60
    FLOAT ScalingFreqU;  // 0x64
    FLOAT ScalingFreqV;  // 0x68
    FLOAT PanAmplU;  // 0x6c
    FLOAT PanAmplV;  // 0x70
    FLOAT PanFreqU;  // 0x74
    FLOAT PanFreqV;  // 0x78
    FLOAT PanPhaseShift;  // 0x7c

    DECLARE_LAZY_CLASS(UTexTransformOscillator)
};

#endif // CAMPAIGN_MATERIALS_TEXTURE_TRANSFORMS_H
