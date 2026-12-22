// versus_light_map_shape.h -- what the shaping of one light's samples on a light map uses
//
// Offsets come from the retail code at 0x11e460-0x121631; the actor members and the light effects
// carry the names the retail script packages record. Names of the light map's members are invented.
#ifndef VERSUS_LIGHT_MAP_SHAPE_H
#define VERSUS_LIGHT_MAP_SHAPE_H

#include "versus_mem_stack.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl atan2(double, double);
extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fmod(double, double);
#pragma intrinsic(sin, cos, atan2, sqrt, fmod)

#define PI (3.1415926535897932f)

void appMemcpy(void *Dest, const void *Src, INT Count);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *operator new[](unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete[](void *Ptr) { GMalloc->Free(Ptr); }
inline void *operator new[](unsigned int Size, FMemStack &Mem) { return Mem.PushBytes(Size, 8); }

template <class T> T Max(const T A, const T B) { return A >= B ? A : B; }
template <class T> T Abs(const T A) { return A >= (T)0 ? A : -A; }
template <class T> inline T Square(const T A) { return A * A; }

inline INT appTrunc(double F) { return (INT)F; }
INT appFloor(FLOAT F);
INT appRound(FLOAT F);
inline FLOAT appSin(FLOAT F) { return (FLOAT)sin(F); }
inline FLOAT appCos(FLOAT F) { return (FLOAT)cos(F); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }
inline FLOAT appFmod(FLOAT Y, FLOAT X) { return (FLOAT)fmod(Y, X); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const;
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator*(FLOAT Scale) const;
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FLOAT SizeSquared() const { return Square(X) + Square(Y) + Square(Z); }
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FVector Vector();
};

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

class ALevelInfo;

class AActor {
public:
    FRotator GetViewRotation();

    BYTE        unk_0[0x1a0];
    ALevelInfo *Level;
    BYTE        unk_1a4[0x2d2 - 0x1a4];
    BYTE        LightEffect;
    BYTE        unk_2d3[0x2d5 - 0x2d3];
    BYTE        LightPeriod;
    BYTE        LightPhase;
    BYTE        LightCone;
};

class ALevelInfo : public AActor {
public:
    BYTE  unk_2d8[0x3b0 - 0x2d8];
    FLOAT TimeSeconds;
};

class FDynamicLight {
public:
    AActor *Actor;
    BYTE    unk_4[0x18 - 0x4];
    FVector Position;
    FVector Direction;
    FLOAT   Radius;
};

enum { PF_TwoSided = 0x100 };

// A surface of the level: its plane first.
struct FBspSurf {
    FPlane Plane;
    INT    unk_10;
    DWORD  PolyFlags;
};

// The samples of a light map one light reaches: a bit for each.
struct FLightBitmap {
    AActor *LightActor;
    BYTE    unk_4[0x18 - 0x4];
    INT     MinX, MinY, MaxX, MaxY;
    INT     SizeX, SizeY;
    INT     Stride;                 // bytes in one row
};

// The light falling on one surface. Its samples lie on a plane through Base.
class FLightMap {
public:
    BYTE    unk_0[0x1c];
    INT     SizeX, SizeY;
    BYTE    unk_24[0x68 - 0x24];
    FVector Base;
    FVector StepX, StepY;
};

extern DWORD GFastSqrtTable[2048];              // 0x10c89be0
extern FLOAT GFastInvSqrtMantTable[1024];       // 0x10c88be0
extern FLOAT GFastInvSqrtExpTable[512];         // 0x10c873e0

// The square root of Value from a table. The original is this assembly; it is recorded from
// versus_vd6_item_0392.cpp at 0x11e890, where the compiler kept a copy out of line.
inline FLOAT appFastSqrt(FLOAT Value)
{
    __asm {
        mov eax, Value
        shr eax, 0xb
        mov ebx, Value
        and eax, 0x1ffc
        and ebx, 0x7f000000
        shr ebx, 1
        mov eax, GFastSqrtTable[eax]
        add eax, ebx
        mov Value, eax
    }
    return Value;
}
// One over the square root of Value from two tables, 0x11e860. The original is this assembly.
inline FLOAT appFastInvSqrt(FLOAT Value)
{
    __asm {
        mov eax, Value
        shr eax, 0xd
        mov ebx, Value
        shr ebx, 0x17
        and eax, 0x3ff
        fld GFastInvSqrtMantTable[eax * 4]
        fmul GFastInvSqrtExpTable[ebx * 4]
        fstp Value
    }
    return Value;
}

#endif
