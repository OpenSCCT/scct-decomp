// tone_mapping_settings.cpp -- the settings of a level for the tone mapping and the place of a
// texture on a quad
#include "../math/crt_log.h"
#include "tone_mapping.h"

// The logarithm to the base 2. The name is invented.
static inline FLOAT Log2(FLOAT Value)
{
    return (FLOAT)log(Value) * (1.f / (FLOAT)log(2.0));
}

// GetToneMapping: brings the settings of a level into the form that the shaders want and writes
// them one after the other, in the order of FToneMapping. The name is invented.
void GetToneMapping(FLOAT *Values, ALevelInfo *Level, bool NightVision)
{
    FLOAT AdaptationTime = !NightVision ? Level->TM_0_AdaptationTime
        : Level->TM_NV_0_AdaptationTime;
    FLOAT GlowStrength = !NightVision ? Level->TM_1_GlowStrength : Level->TM_NV_1_GlowStrength;
    FLOAT GlowStart = !NightVision ? Level->TM_2_GlowStart : Level->TM_NV_2_GlowStart;
    FLOAT DarkScale = !NightVision ? Level->TM_3_DarkScale : Level->TM_NV_3_DarkScale;
    FLOAT NormalScale = !NightVision ? Level->TM_4_NormalScale : Level->TM_NV_4_NormalScale;
    FLOAT BrightScale = !NightVision ? Level->TM_5_BrightScale : Level->TM_NV_5_BrightScale;
    FLOAT DarkEnd = !NightVision ? Level->TM_6_DarkEnd : Level->TM_NV_6_DarkEnd;
    FLOAT NormalStart = !NightVision ? Level->TM_7_NormalStart : Level->TM_NV_7_NormalStart;
    FLOAT NormalEnd = !NightVision ? Level->TM_8_NormalEnd : Level->TM_NV_8_NormalEnd;
    FLOAT BrightStart = !NightVision ? Level->TM_9_BrightStart : Level->TM_NV_9_BrightStart;
    FLOAT BrightnessMax = !NightVision ? Level->TM_A_BrightnessMax : Level->TM_NV_A_BrightnessMax;
    FLOAT BrightnessMin = !NightVision ? Level->TM_B_BrightnessMin : Level->TM_NV_B_BrightnessMin;

    INT n = 0;
    Values[n++] = AdaptationTime;
    Values[n++] = GlowStrength;
    Values[n++] = GlowStrength * (GlowStart * (-1.f / 255.f));
    FLOAT DarkRate = 1.f / (NormalStart - DarkEnd);
    Values[n++] = DarkRate;
    Values[n++] = -(DarkRate * DarkEnd);
    Values[n++] = NormalScale - DarkScale;
    Values[n++] = DarkScale;
    FLOAT BrightRate = 1.f / (BrightStart - NormalEnd);
    Values[n++] = BrightRate;
    Values[n++] = -(BrightRate * NormalEnd);
    Values[n++] = BrightScale - NormalScale;
    Values[n++] = NormalScale;
    Values[n++] = NormalEnd;
    FLOAT LogMax = Log2(BrightnessMax);
    FLOAT LogMin = Log2(BrightnessMin);
    Values[n++] = BrightnessMax;
    Values[n++] = BrightnessMin;
    FLOAT LogScale = -1.f / (LogMax - LogMin);
    Values[n++] = LogScale;
    FLOAT LogOffset = 1.f / (LogMax - LogMin) * LogMin + 1.f;
    Values[n++] = LogOffset;
    FLOAT InverseLogScale = 1.f / LogScale;
    Values[n++] = InverseLogScale;
    Values[n++] = -(InverseLogScale * LogOffset);
}

// GetQuadTransform: the scale and the offset that bring the corners of a quad to the middles of
// the pixels of a texture. The start in Y has no effect. The name is invented.
D3DXVECTOR4 *GetQuadTransform(D3DXVECTOR4 *Out, UINT Width, UINT Height, UINT X, UINT Y)
{
    *Out = D3DXVECTOR4(1.f, -1.f, (X + 0.5f) / Width, 0.5f / Height + 1.f);
    return Out;
}
