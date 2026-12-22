// versus_d3d_set_light.h -- the lights that a material setup hands to the Direct3D device
//
// Member names of AActor are the script class's. The names of the setup classes and of the render
// interface's members are invented. Offsets come from the binary.

#ifndef VERSUS_D3D_SET_LIGHT_H
#define VERSUS_D3D_SET_LIGHT_H

typedef int INT;
typedef unsigned long DWORD;
typedef int UBOOL;
typedef float FLOAT;
typedef unsigned char BYTE;

#include "versus_app_memzero.h"

#define SMALL_NUMBER (1.e-8f)

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl acos(double);
#pragma intrinsic(sqrt, acos)

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FLOAT Size() const;
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane operator-(const FPlane &V) const
    {
        return FPlane(X - V.X, Y - V.Y, Z - V.Z, W - V.W);
    }
};

// The radius is W.
struct FSphere : public FPlane {
    FSphere() {}
};

inline FLOAT appAcos(FLOAT Value) { return (FLOAT)acos(Value); }

template<class T> inline T Max(const T A, const T B)
{
    return A >= B ? A : B;
}

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// FAKEMATCH: the original has one inline Max (0xc860), one inline Clamp (0x4f040) and one inline
// Abs (0x4f020). The retail link expands them where SetLight uses them itself and calls them where
// the code comes from FitAttenuation. These three copies stand for the calls.
template<class T> __declspec(noinline) T MaxCalled(const T A, const T B)
{
    return A >= B ? A : B;
}

template<class T> __declspec(noinline) T ClampCalled(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

template<class T> __declspec(noinline) T AbsCalled(const T A)
{
    return A >= (T)0 ? A : -A;
}

template<class T> inline T Square(const T A) { return A * A; }

void appMemcpy(void *Dest, const void *Src, INT Count);

// Engine.Actor.ELightEffect
enum ELightEffect {
    LE_StaticSpot = 8,
    LE_Spotlight = 12,
    LE_Sunlight = 19,
    LE_QuadraticNonIncidence = 20,
    LE_PointAmbient = 21
};

class AActor {
public:
    BYTE unk_0[0x2d2];
    BYTE LightEffect;                   // 0x2d2
    BYTE unk_2d3[0x2d7 - 0x2d3];
    BYTE LightCone;                     // 0x2d7
};

class FDynamicLight {
public:
    AActor *Actor;                      // 0x00
    INT Revision;                       // 0x04
    FPlane Color;                       // 0x08
    FVector Position;                   // 0x18
    FVector Direction;                  // 0x24
    FLOAT Radius;                       // 0x30
    DWORD unk_34;                       // 0x34
    INT unk_38;                         // 0x38
    FLOAT Alpha;                        // 0x3c
};

// The type and the member names of Direct3D 8's public light structure.
enum D3DLIGHTTYPE {
    D3DLIGHT_POINT = 1,
    D3DLIGHT_SPOT = 2,
    D3DLIGHT_DIRECTIONAL = 3
};

// The longest range that Direct3D 8 takes: the square root of the largest FLOAT.
#define D3DLIGHT_RANGE_MAX ((FLOAT)sqrt(3.402823466e+38F))

struct D3DCOLORVALUE {
    FLOAT r, g, b, a;
};

// One light, laid out as Direct3D 8 takes it. 0x68 bytes.
struct D3DLIGHT8 {
    D3DLIGHTTYPE Type;                  // 0x00
    D3DCOLORVALUE Diffuse;              // 0x04
    D3DCOLORVALUE Specular;             // 0x14
    D3DCOLORVALUE Ambient;              // 0x24
    FVector Position;                   // 0x34
    FVector Direction;                  // 0x40
    FLOAT Range;                        // 0x4c
    FLOAT Falloff;                      // 0x50
    FLOAT Attenuation0;                 // 0x54
    FLOAT Attenuation1;                 // 0x58
    FLOAT Attenuation2;                 // 0x5c
    FLOAT Theta;                        // 0x60
    FLOAT Phi;                          // 0x64

    D3DLIGHT8() {}
};

struct FD3DDeferredState {
    BYTE unk_0[0x57c];
    D3DLIGHT8 Lights[8];                // 0x57c
    UBOOL LightEnabled[8];              // 0x8bc
};

class UD3DRenderDevice {
public:
    BYTE unk_0[0x2fb58];
    FD3DDeferredState DeferredState;    // 0x2fb58
};

struct FRenderState {
    BYTE unk_0[0x1a4];
    FSphere LitSphere;                  // 0x1a4
    DWORD AmbientColor;                 // 0x1b4
    D3DLIGHT8 Lights[8];                // 0x1b8
    UBOOL LightEnabled[8];              // 0x4f8
};

class FD3DRenderInterface {
public:
    BYTE unk_0[0x108];
    UD3DRenderDevice *RenDev;           // 0x108
    BYTE unk_10c[0x2af10 - 0x10c];
    FRenderState *CurrentState;         // 0x2af10
};

inline void *operator new(unsigned int Size, void *Memory) { return Memory; }

class FD3DLitSetup {
public:
    virtual void SetLight(FD3DRenderInterface *RI, INT Index, FDynamicLight *Light);
};

#endif
