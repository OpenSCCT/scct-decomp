// versus_d3d_device_gamma.cpp -- the gamma ramp of the full-screen display
#include "versus_d3d_device_detail.h"

extern "C" double __cdecl pow(double, double);
#pragma intrinsic(pow)
extern "C" __declspec(dllimport) double __cdecl floor(double);

inline FLOAT appPow(FLOAT A, FLOAT B)
{
    return (FLOAT)pow(A, B);
}

inline INT appRound(FLOAT F)
{
    return (INT)floor(F + 0.5f);
}

template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// UD3DRenderDevice::UpdateGamma: turns the client's gamma, brightness and contrast into a ramp.
void UD3DRenderDevice::UpdateGamma(UViewport *Viewport)
{
    FLOAT Gamma = Clamp(Viewport->GetOuterUClient()->Gamma, 0.f, 1.5f);
    FLOAT Brightness = Clamp(Viewport->GetOuterUClient()->Brightness, 0.f, 0.8f);
    FLOAT Contrast = Clamp(Viewport->GetOuterUClient()->Contrast, 0.f, 0.8f);
    if (Direct3DDevice8 && (Caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA)) {
        D3DGAMMARAMP Ramp;
        for (INT i = 0; i < 256; i++) {
            INT Value = Clamp(appRound(appPow(i / 255.f, 1.f / Gamma) * (Contrast + 0.5f) * 65535.f
                                       + (Brightness - 0.5f) * 32768.f - Contrast * 32768.f
                                       + 16384.f), 0, 65535);
            Ramp.red[i] = Ramp.green[i] = Ramp.blue[i] = Value;
        }
        Direct3DDevice8->SetGammaRamp(D3DSGR_CALIBRATE, &Ramp);
    }
}
