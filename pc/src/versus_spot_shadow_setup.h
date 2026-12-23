// versus_spot_shadow_setup.h -- types for the shadow-casting spot light's matrices (Versus)
//
// Members the two units here do not touch are named by offset.
#ifndef VERSUS_SPOT_SHADOW_SETUP_H
#define VERSUS_SPOT_SHADOW_SETUP_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_d3d_shadow_globals.h"
#include "versus_core_math.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
#pragma intrinsic(sqrt)

inline FLOAT Square(FLOAT X) { return X * X; }

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

extern const FCoords GMath_UnitCoords;                  // 0x10ccac44

__declspec(dllimport) extern const FMatrix GMath_Identity; // through the pointer at 0x10ca7060

inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }

// The same structure as in versus_view_frustum.h, without its math types.
struct FViewFrustum {
    FVector Vertices[8]; // 0x00
    FPlane Planes[6];    // 0x60
    FPlane Bounds;       // 0xc0

    void Set(const FMatrix &Matrix);
};

class FSceneNode;

class AActor {
public:
    BYTE unk_00[0x80];
    FVector Location;       // 0x80
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;      // 0xe0
    BYTE unk_ec[0x148 - 0xec];
    FLOAT NearPlaneRatio;   // 0x148
    FLOAT EchelonRange;     // 0x14c
    FLOAT SpotHeight;       // 0x150
    FLOAT SpotWidth;        // 0x154
    FLOAT EchelonBias;      // 0x158
    FLOAT EchelonNormalInfluence; // 0x15c
    INT perspectiveViewSlideBack; // 0x160
    BYTE unk_164[0x16c - 0x164];
    FViewFrustum *FrustumPointer; // 0x16c
    BYTE unk_170[0x2d2 - 0x170];
    BYTE LightEffect;       // 0x2d2
    BYTE unk_2d3[0x2e8 - 0x2d3];
    BITFIELD unk_2e8_b0 : 6; // 0x2e8
    BITFIELD bTorchLightHack : 1;
    BITFIELD unk_2e8_b7 : 25;
    BITFIELD unk_2ec_b0 : 14; // 0x2ec
    BITFIELD bIsPerspective : 1;
    BITFIELD bInversZTest : 1;
    BITFIELD bEMFIsOn : 1;
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 14;
};

// The first members are FDynamicLight's (versus_dynamic_light.h).
class FSpotShadowLight {
public:
    AActor *Actor;
    INT Revision;
    FPlane Color;
    FVector Position, Direction;
    FLOAT Radius;           // 0x30
    BITFIELD Dynamic : 1;   // 0x34
    BITFIELD Changed : 1;
    BITFIELD unk_34_b2 : 1;
    BITFIELD unk_34_b3 : 1;
    BITFIELD InLightList : 1;
    BITFIELD unk_34_b5 : 1;
    BITFIELD unk_34_b6 : 1;
    BITFIELD unk_34_b7 : 1;
    BITFIELD Visible : 1;
    BITFIELD unk_34_b9 : 23;
    INT unk_38;
    FLOAT Alpha;
    INT ShadowSlot;         // 0x40
    FVector ShadowOrigin;   // 0x44
    FViewFrustum Frustum;   // 0x50
    FMatrix WorldToLight;   // 0x120
    FMatrix LightToScreen;  // 0x160
    FMatrix WorldToScreen;  // 0x1a0
    FMatrix WorldToTexture; // 0x1e0
    FMatrix WorldToBeamTexture; // 0x220
    FLOAT unk_260;
    FLOAT unk_264;
    FLOAT unk_268;
    FLOAT unk_26c;
    FLOAT unk_270;
    FLOAT unk_274;
    FLOAT unk_278;
    FLOAT unk_27c;

    void SetupMatrices(FSceneNode *SceneNode);
};

FLOAT BuildPerspectiveShadow(FMatrix &LightToScreen, FMatrix &WorldToLight, AActor *Actor,
                             FVector Origin, FSceneNode *SceneNode);

extern DWORD unk_10c78b68; // shadow buffer width, 1024
extern DWORD unk_10c78b8c; // shadow buffer height, 512
extern FLOAT unk_10c78b90; // deepest depth buffer value, 65535

// 1, at 0x10c109fc, where the linker also put the literal 1.f (identical COMDAT folding). That
// SetupMatrices reads a constant with a name is inferred from its code; the name is invented, in
// versus_vd5_item_0360.cpp, which reads the same address.
extern const FLOAT GUnnamedOne_114b90;

#endif
