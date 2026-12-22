// versus_light_map_samples.h -- a light's bitmap and what turning it into samples uses
//
// Offsets come from the retail code at 0x11ede0-0x11f1c8. Names are invented.
#ifndef VERSUS_LIGHT_MAP_SAMPLES_H
#define VERSUS_LIGHT_MAP_SAMPLES_H

#include "versus_mem_stack.h"

class AActor;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

struct FColor {
    BYTE B, G, R, A;

    void operator+=(FColor C);              // 0x121880
};

struct FPlane {
    FLOAT X, Y, Z, W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
    FPlane operator*(FLOAT Scale) const
    {
        return FPlane(X * Scale, Y * Scale, Z * Scale, W * Scale);
    }
};

// The samples of a light map one light reaches: a bit for each.
struct FLightBitmap {
    AActor      *LightActor;
    TArray<BYTE> Bits;
    INT          unk_10;
    INT          NumRows;
    INT          MinX, MinY, MaxX, MaxY;
    INT          SizeX, SizeY;
    INT          Stride;                    // bytes in one row
};

// The light a light actor gives this frame.
class FDynamicLight {
public:
    AActor *Actor;
    INT     Revision;
    FPlane  Color;
};

BYTE CeilLog2(DWORD N);                                     // 0x12050
BYTE *NewZeroed(FMemStack &Mem, INT Count, INT Alignment);  // 0x1217d0
BYTE *NewOned(FMemStack &Mem, INT Count, INT Alignment);    // 0x121770

#endif
