// light_map_tables.cpp -- the tables the shaping of light maps reads, filled once at start
//
// The users read the same tables under the names used here, which are all invented.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/fast_math_tables.h"

extern "C" double __cdecl pow(double, double);
extern "C" double __cdecl sqrt(double);
extern "C" __declspec(dllimport) int __cdecl _isnan(double);
#pragma intrinsic(pow, sqrt)

inline FLOAT appPow(FLOAT A, FLOAT B) { return (FLOAT)pow(A, B); }
inline INT appIsNan(double Value) { return _isnan(Value); }
template <class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

enum {
    NUM_FALLOFF = 4096,
    NUM_EXPONENTS = 512,
    NUM_MANTISSAS = 1024
};

struct FLightTables {
    FLightTables();
    void FillPowerTables(FLOAT *ExpTable, FLOAT *MantTable, FLOAT Power);

    FLOAT Falloff[NUM_FALLOFF];     // by the squared distance; GLightFalloff to its users
    INT   Spread[128][4];           // what seven bits add to three rows; GLightSpread to its users
};

// FLightTables::FillPowerTables: a power of every number in two factors, one for its exponent and
// one for the upper bits of its mantissa
void FLightTables::FillPowerTables(FLOAT *ExpTable, FLOAT *MantTable, FLOAT Power)
{
    FLOAT Value = 1.f;
    DWORD i;
    for (i = 0; i < NUM_EXPONENTS; i++) {
        *(DWORD *)&Value = (*(DWORD *)&Value & 0x007fffff) + (i << 23);
        ExpTable[i] = appPow(Abs(Value), Power);
        if (appIsNan(ExpTable[i]) == 1)
            ExpTable[i] = 0.f;
    }
    Value = 1.f;
    for (i = 0; i < NUM_MANTISSAS; i++) {
        *(DWORD *)&Value = (*(DWORD *)&Value & 0xff800000) + (i << 13);
        MantTable[i] = appPow(Abs(Value), Power);
        if (appIsNan(MantTable[i]) == 1)
            MantTable[i] = 0.f;
    }
}

// FLightTables::FLightTables
FLightTables::FLightTables()
{
    DWORD i;
    for (i = 0; i < NUM_FALLOFF; i++) {
        FLOAT Distance = sqrt((INT)(i + 1) / 4096.0);
        Falloff[i] = (2.f * Distance * Distance * Distance - 3.f * Distance * Distance + 1.f)
                     / Distance;
    }

    for (i = 0; i < NUM_MANTISSAS; i++) {
        FLOAT Value = 1.f;
        *(DWORD *)&Value = (*(DWORD *)&Value & 0xff800000) + (i << 13);
        Value = sqrt(Value);
        *(DWORD *)&Value -= 0x20000000;
        ((FLOAT *)GFastSqrtTable)[i] = Value * sqrt(2.0);
        ((FLOAT *)GFastSqrtTable)[i + NUM_MANTISSAS] = Value * 2.f;
    }
    FillPowerTables(GFastInvSqrtExpTable, GFastInvSqrtMantTable, -0.5f);
    FillPowerTables(GFastInvExpTable, GFastInvMantTable, -1.f);

    INT Weights[8][8] = {
        { 0, 24, 40, 24, 0, 0, 0, 0 },
        { 0, 40, 64, 40, 0, 0, 0, 0 },
        { 0, 24, 40, 24, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
    };
    INT Sum = 0;
    INT X, Y;
    for (Y = 0; Y < 8; Y++)
        for (X = 0; X < 8; X++)
            Sum += Weights[Y][X];

    for (INT Bits = 0; Bits < 128; Bits++) {
        for (Y = 0; Y < 4; Y++) {
            Spread[Bits][Y] = 0;
            for (INT Sample = 0; Sample < 4; Sample++) {
                INT Weight = 0;
                for (X = 0; X < 8; X++)
                    if (Bits & (1 << (X + Sample)))
                        Weight += Weights[Y][X];
                Spread[Bits][Y] += (Weight * 255 / Sum) << (Sample * 8);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
FLightTables GLightTables;
void Escape(void *);
void Driver_11e9f0()
{
    static FLightTables Other;
    Escape(&Other);
    Escape(&GLightTables);
}

// The initializers make the link place them in this order.

// The link reads the functions below as context. Other sources record them.

FLOAT GFastInvExpTable[512] = { 0 };
FLOAT GFastInvSqrtExpTable[512] = { 0 };
FLOAT GFastInvMantTable[1024] = { 0 };
FLOAT GFastInvSqrtMantTable[1024] = { 0 };
DWORD GFastSqrtTable[2048] = { 0 };
