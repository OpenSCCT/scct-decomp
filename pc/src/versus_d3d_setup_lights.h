#ifndef VERSUS_D3D_SETUP_LIGHTS_H
#define VERSUS_D3D_SETUP_LIGHTS_H

// versus_d3d_setup_lights.h -- the lights that the material setups hand to the device. The members
// of AActor and the light effects have the script's names, FDynamicLight's names are invented.

#include "versus_d3d_setup_classes.h"

inline FPlane operator*(const FPlane &P, FLOAT Scale)
{
    return FPlane(P.X * Scale, P.Y * Scale, P.Z * Scale, P.W * Scale);
}

inline FVector operator-(const FVector &A, const FVector &B)
{
    return FVector(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
}

enum ELightEffect {
    LE_None,
    LE_TorchWaver,
    LE_FireWaver,
    LE_WateryShimmer,
    LE_Searchlight,
    LE_SlowWave,
    LE_FastWave,
    LE_CloudCast,
    LE_StaticSpot,
    LE_Shock,
    LE_Disco,
    LE_Warp,
    LE_Spotlight,
    LE_NonIncidence,
    LE_Shell,
    LE_OmniBumpMap,
    LE_Interference,
    LE_Cylinder,
    LE_Rotor,
    LE_Sunlight,
    LE_QuadraticNonIncidence,
    LE_PointAmbient,
    LE_ESpotShadow
};

class ALightActor {
public:
    BYTE unk_0[0x80];
    FVector Location;                   // 0x80
    BYTE unk_8c[0x15c - 0x8c];
    FLOAT EchelonNormalInfluence;       // 0x15c
    BYTE unk_160[0x174 - 0x160];
    FLOAT HeatRadius;                   // 0x174
    FLOAT HeatIntensity;                // 0x178
    BYTE unk_17c[0x1a0 - 0x17c];
    ALevelInfo *Level;                  // 0x1a0
    BYTE unk_1a4[0x2d2 - 0x1a4];
    BYTE LightEffect;                   // 0x2d2
    BYTE unk_2d3[4];
    BYTE LightCone;                     // 0x2d7
};

class FDynamicLight {
public:
    ALightActor *Actor;                 // 0x00
    INT Revision;                       // 0x04
    FPlane Color;                       // 0x08
    FVector Position;                   // 0x18
    FVector Direction;                  // 0x24
    FLOAT Radius;                       // 0x30
    DWORD unk_34;                       // 0x34
    INT unk_38;                         // 0x38
    FLOAT Alpha;                        // 0x3c
};

struct FDynamicLightList {
    FDynamicLight *Light;
    FDynamicLightList *Next;
};

enum D3DLIGHTTYPE {
    D3DLIGHT_POINT = 1,
    D3DLIGHT_SPOT = 2,
    D3DLIGHT_DIRECTIONAL = 3
};

#endif
