// level_info_construction.cpp -- ALevelInfo: its constructor, its destructor and the lists of records in it.

#include "../actor/level_infos.h"

// Sets the parts of a colour one by one. The name is invented.
static inline void SetColor(FColor &Color, BYTE R, BYTE G, BYTE B, BYTE A)
{
    Color.B = B;
    Color.G = G;
    Color.R = R;
    Color.A = A;
}

// ALevelInfo::ALevelInfo: the numbers that a level has when its map says nothing else.
ALevelInfo::ALevelInfo()
{
    SetColor(NV_ColorTint, 80, 255, 130, 255);
    NV_AutoGlowStart = 5;
    SetColor(NV_AutoGlowColor, 90, 60, 70, 255);
    SetColor(NV_AmbientBoost, 8, 8, 8, 255);
    NV_GlowBoost = 64.0f;
    SetColor(NV_ColorBrightness, 150, 130, 100, 255);
    NV_NoiseStrength = 0.05f;
    NV_FogBrightnessFactor = 0.75f;
    SM3S_DepthRadius = 0.02f;
    SM3S_DiskRadius = 3.2f;
    SM3S_DiskDepthScale = 0.6f;
    SM3S_DiskDepthBias = -0.4f;
    SM3S_BlendDepthScale = 1.2f;
    SM3S_BlendDepthBias = -0.3f;
    SM3S_NoiseStrength = 1.0f;
    HDR_GlowStart = 1.1f;
    TM_0_AdaptationTime = 0.75f;
    TM_1_GlowStrength = 256.0f;
    TM_2_GlowStart = 16;
    TM_3_DarkScale = 1.5f;
    TM_4_NormalScale = 1.0f;
    TM_5_BrightScale = 0.5f;
    TM_6_DarkEnd = 0.05f;
    TM_7_NormalStart = 0.2f;
    TM_8_NormalEnd = 0.6f;
    TM_9_BrightStart = 1.2f;
    TM_A_BrightnessMax = 16.0f;
    TM_B_BrightnessMin = 0.01f;
    TM_C_InitialScale = 1.5f;
    TM_NV_0_AdaptationTime = 0.8f;
    TM_NV_1_GlowStrength = 256.0f;
    TM_NV_2_GlowStart = 16;
    TM_NV_3_DarkScale = 1.0f;
    TM_NV_4_NormalScale = 0.6f;
    TM_NV_5_BrightScale = 0.4f;
    TM_NV_6_DarkEnd = 0.0f;
    TM_NV_7_NormalStart = 0.05f;
    TM_NV_8_NormalEnd = 0.2f;
    TM_NV_9_BrightStart = 0.35f;
    TM_NV_A_BrightnessMax = 16.0f;
    TM_NV_B_BrightnessMin = 0.01f;
    TM_NV_C_InitialScale = 2.4f;
}

// Ends a level info in place; the destructor itself is the one of the class. The name is invented.
void DestroyLevelInfo(ALevelInfo *Info) { Info->ALevelInfo::~ALevelInfo(); }

// TArray<FsCinematic>::Remove
template void TArray<FsCinematic>::Remove(INT Index, INT Count);

// TArray<FsPatrol>::Remove
template void TArray<FsPatrol>::Remove(INT Index, INT Count);
