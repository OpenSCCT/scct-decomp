// versus_corona_fade.h -- the types the corona fade code uses (Versus)
//
// Names follow versus_corona_render.h, which describes the same classes for the code that draws.
// Members this code does not touch are named by offset.
#ifndef VERSUS_CORONA_FADE_H
#define VERSUS_CORONA_FADE_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef double DOUBLE;

#include "versus_app_memzero.h"

extern "C" double __cdecl sqrt(double);
extern "C" __declspec(dllimport) int __cdecl rand(void);
#pragma intrinsic(sqrt)

#define SMALL_NUMBER 1.e-8f

extern FLOAT InvRandMax_41260;

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appFrand() { return rand() * InvRandMax_41260; }

template <class T> T Min(const T A, const T B) { return (A <= B) ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    UBOOL Normalize()
    {
        FLOAT SquareSum = X * X + Y * Y + Z * Z;
        if (SquareSum >= SMALL_NUMBER) {
            FLOAT Scale = 1.f / appSqrt(SquareSum);
            X *= Scale;
            Y *= Scale;
            Z *= Scale;
            return 1;
        }
        return 0;
    }
};

extern const FVector &GMath_Zero;

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords() {}
    FCoords operator/(const FRotator &Rot) const; // 0x411a0
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

class UClass;

class UObject {
public:
    BYTE unk_00[0x24];
    UClass *Class;
};

class UClass : public UObject {
public:
    UClass *SuperField;
};

class UTexture : public UObject {
public:
    static UClass PrivateStaticClass;
};

// 0x74810
__declspec(noinline) UTexture *CastTexture(UObject *Object);

class AActor;

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UObject *Primitive;
    FLOAT Time;
    INT Item;
    UObject *Material;
    INT unk_30;
    UBOOL bNonBlocking;

    FCheckResult() {}
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;    // 0x2c

    __declspec(noinline) INT GetActorIndex(AActor *Actor); // 0x118000
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

struct FActorRenderData {
    BYTE unk_00[0x44];
    FVector Location;           // 0x44, where the actor's light is drawn
};

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;           // 0x80
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;          // 0xe0
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;             // 0x1a4
    BYTE unk_1a8[0x240 - 0x1a8];
    TArray<UObject *> Skins;    // 0x240
    BYTE unk_24c[0x258 - 0x24c];
    FLOAT unk_258;              // how fast the corona fades in and out
    BYTE unk_25c[0x2d2 - 0x25c];
    BYTE LightEffect;           // 0x2d2
    BYTE unk_2d3[0x2d7 - 0x2d3];
    BYTE LightCone;             // 0x2d7
    BYTE unk_2d8[0x2e8 - 0x2d8];
    BITFIELD unk_2e8_b0 : 4;    // 0x2e8
    BITFIELD bCorona : 1;
    BITFIELD unk_2e8_b5 : 10;
    BITFIELD bDeleteMe : 1;
    BITFIELD unk_2e8_b16 : 16;
    BYTE unk_2ec[0x2f4 - 0x2ec];
    BITFIELD unk_2f4_b0 : 21;   // 0x2f4
    BITFIELD bDirectional : 1;
    BITFIELD unk_2f4_b22 : 10;

    FActorRenderData *GetRender(); // 0x90cf0
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x5f0 - 0x2f8];
    BITFIELD bBehindView : 1;   // 0x5f0
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;   // 0x30
};

class FSceneNode {
public:
    virtual void VirtualSlot0();

    UViewport *Viewport;
    BYTE unk_08[0x194 - 0x08];
    FVector ViewOrigin;         // 0x194
};

class FPlayerSceneNode : public FSceneNode {
public:
    BYTE unk_1a0[0x1c4 - 0x1a0];
    AActor *ViewActor;          // 0x1c4
};

#pragma pack(push, 4)

struct FCoronaEntry {
    AActor *Actor;
    INT ActorIndex;
    FLOAT Brightness;
    DOUBLE LastTraceTime;
    UBOOL bVisible;

    FCoronaEntry()
        : Actor(0), ActorIndex(0), Brightness(0.f), LastTraceTime(0.), bVisible(0) {}
};

enum { MAX_CORONAS = 64 };

// The coronas on screen and how bright each one is. Vtable 0x10c03724.
class FCoronaRenderer {
public:
    FCoronaEntry Entries[MAX_CORONAS];
    AActor *Lights[MAX_CORONAS]; // 0x604
    DOUBLE LastRenderTime;      // 0x704
    FLOAT FadeRate;             // 0x70c
    INT FirstFreeEntry;         // 0x710
    INT NumLights;              // 0x714

    FCoronaRenderer();
    void Reset();

    virtual UBOOL IsHidden(FPlayerSceneNode *SceneNode, AActor *Actor);
    virtual void AddLight(AActor *Actor);
    virtual void UpdateLight(FPlayerSceneNode *SceneNode, AActor *Actor, FLOAT Rate);
    virtual void Render(FSceneNode *SceneNode, class FRenderInterface *RI);
};

#pragma pack(pop)

#endif
