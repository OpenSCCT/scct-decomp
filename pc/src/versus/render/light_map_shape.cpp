// light_map_shape.cpp -- shapes the samples of one light on a light map by its effect

#include "light_map_shape.h"
#include "render_globals.h"
#include "../math/core_math.h"

enum { NUM_FALLOFF = 4096 };                    // entries of the falloff table

// The default effect follows the squared distance along a row by its differences.
DWORD RowDistance, RowDistanceStep, RowDistanceStep2;
DWORD RowStep, RowStepStep, StepStep;
DWORD Distance, DistanceStep;
FLOAT RoundedSample;

// The sine and the cosine of an angle of 65536 to a turn.
inline FLOAT SinTab(INT Angle) { return appSin(Angle * (PI / 32768.f)); }
inline FLOAT CosTab(INT Angle) { return appCos(Angle * (PI / 32768.f)); }

// Runs what stands between the two for each sample, with its place relative to the light in Vertex.
#define FOR_EACH_SAMPLE                                  \
    for (INT Y = MinY; Y <= MaxY; Y++) {                 \
        for (INT X = MinX; X <= MaxX; X++, Src++, Dest++) {
#define NEXT_SAMPLE                                      \
            Vertex += LightMap->StepX;                   \
        }                                                \
        Vertex = Vertex - LightMap->StepX * SizeX + LightMap->StepY; \
        Src += Stride - SizeX;                           \
    }

// The next sample of the default effect.
#define FALLOFF_SAMPLE                                                                   \
    if (*Src && Distance < (NUM_FALLOFF << 12)) {                                        \
        RoundedSample = *Src * GLightFalloff[Distance >> 12] * Diffuse + 8388608.f;      \
        *Dest = *(BYTE *)&RoundedSample;                                                 \
    } else {                                                                             \
        *Dest = 0;                                                                       \
    }                                                                                    \
    Src++;                                                                               \
    Dest++;                                                                              \
    Distance += DistanceStep;                                                            \
    DistanceStep += StepStep;

// ShapeLightSamples (name invented): copies the samples MinX..MaxX, MinY..MaxY of a light to the
// scene's memory, scaled by the light's falloff, by the angle it strikes the surface at and by its
// effect.
BYTE *ShapeLightSamples(BYTE *Samples, FBspSurf *Surf, FLightMap *LightMap, FLightBitmap *Bitmap,
                        INT MinX, INT MinY, INT MaxX, INT MaxY, FDynamicLight *Light)
{
    INT SizeX = MaxX - MinX + 1;
    INT SizeY = MaxY - MinY + 1;
    BYTE *Result = new(GSceneMem) BYTE[SizeX * SizeY];
    BYTE *Src = Samples;
    INT Stride = Bitmap ? Bitmap->Stride * 8 : SizeX;
    BYTE *Dest = Result;

    BYTE *Temp = new BYTE[Max(Stride, SizeX) * SizeY];
    appMemcpy(Temp, Samples, Stride * SizeY);
    appMemcpy(Temp, Result, SizeX * SizeY);
    delete[] Temp;

    if (Light->Actor->LightEffect == LE_Sunlight) {
        FLOAT Dot = -Light->Direction | Surf->Plane;
        FLOAT Intensity = (Surf->PolyFlags & PF_TwoSided) ? Abs(Dot) : Max(0.f, Dot);
        for (INT Y = 0; Y < LightMap->SizeY; Y++) {
            for (INT X = 0; X < LightMap->SizeX; X++)
                *Dest++ = appFloor(*Src++ * Intensity);
            INT Skip = -LightMap->SizeX;
            Dest += SizeX + Skip;
            Src += Stride + Skip;
        }
        return Result;
    }

    FLOAT InvRadius = 1.f / Max(1.f, Light->Radius);
    FLOAT Scale = InvRadius * InvRadius * 4093.f;
    FLOAT Diffuse = Abs(((Light->Position - LightMap->Base) | Surf->Plane) * (1.f / Light->Radius));
    FVector Vertex = LightMap->Base - Light->Position + LightMap->StepX * (MinX + 0.5f)
                     + LightMap->StepY * (MinY + 0.5f);

    if (Light->Actor->LightEffect == LE_Searchlight) {
        FLOAT Phase = (Light->Actor->LightPeriod
                           ? 35.f * Light->Actor->Level->TimeSeconds / Light->Actor->LightPeriod
                           : 0.f)
                      + Light->Actor->LightPhase * (PI / 32.f) + 2.f * PI;
        FOR_EACH_SAMPLE
            DWORD Dist = appRound((Vertex | Vertex) * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Angle = appFmod(4.f * appAtan2(Vertex.X, Vertex.Y) + Phase, 8.f * PI);
                if (Angle < PI || Angle > 3.f * PI) {
                    *Dest = 0;
                } else {
                    FLOAT Shape = 0.5f + 0.5f * appCos(Angle);
                    FLOAT Near = 0.00006f * (Square(Vertex.X) + Square(Vertex.Y));
                    if (Near < 1.f)
                        Shape *= Near;
                    *Dest = appFloor(*Src * GLightFalloff[Dist] * Shape * Diffuse);
                }
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
        return Result;
    }

    if (Light->Actor->LightEffect == LE_Rotor) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound((Vertex | Vertex) * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Angle = 6.f * appAtan2(Vertex.X, Vertex.Y);
                FLOAT Shape = 0.5f
                              + 0.5f * appCos(Angle + 3.5f * Light->Actor->Level->TimeSeconds);
                FLOAT Near = 0.0001f * (Square(Vertex.X) + Square(Vertex.Y));
                if (Near < 1.f)
                    Shape = 1.f - Near + Near * Shape;
                *Dest = appFloor(*Src * GLightFalloff[Dist] * Shape * Diffuse);
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
        return Result;
    }

    if (Light->Actor->LightEffect == LE_SlowWave) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound((Vertex | Vertex) * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Shape = 0.7f
                              + 0.3f * SinTab(((INT)appFastSqrt(Vertex | Vertex)
                                               - 35.f * Light->Actor->Level->TimeSeconds)
                                              * 1024.f);
                *Dest = appFloor(Shape * GLightFalloff[Dist] * *Src * Diffuse);
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
        return Result;
    }

    if (Light->Actor->LightEffect == LE_FastWave) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound((Vertex | Vertex) * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Shape = 0.7f
                              + 0.3f * SinTab((((INT)appFastSqrt(Vertex | Vertex) >> 2)
                                               - 35.f * Light->Actor->Level->TimeSeconds)
                                              * 2048.f);
                *Dest = appFloor(Shape * GLightFalloff[Dist] * *Src * Diffuse);
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
        return Result;
    }

    if (Light->Actor->LightEffect == LE_Shock) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound((Vertex | Vertex) * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                INT Wave = 8.f * appFastSqrt(Vertex | Vertex);
                FLOAT Time = 4000.f * Light->Actor->Level->TimeSeconds;
                FLOAT Shape = 0.9f + 0.1f * SinTab((2 * Wave - Time) * 16.f);
                Shape *= 0.9f + 0.1f * CosTab((Wave + Time) * 16.f);
                Shape *= 0.9f + 0.1f * SinTab(((Wave >> 1) - Time) * 16.f);
                *Dest = appFloor(Shape * GLightFalloff[Dist] * *Src * Diffuse);
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
    } else if (Light->Actor->LightEffect == LE_Disco) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound((Vertex | Vertex) * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Time = 5.f * Light->Actor->Level->TimeSeconds;
                FLOAT First = 0.5f + 0.5f * appCos(11.f * appAtan2(Vertex.X, Vertex.Y) + Time);
                FLOAT Flat = Square(Vertex.X) + Square(Vertex.Y);
                FLOAT Second = 0.5f
                               + 0.5f * appCos(11.f * appAtan2(appSqrt(Flat), Vertex.Z) + Time);
                FLOAT Shape = First + Second - First * Second;
                FLOAT Near = 0.00005f * Flat;
                if (Near < 1.f)
                    Shape *= Near;
                *Dest = appFloor((1.f - Shape) * GLightFalloff[Dist] * *Src * Diffuse);
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
    } else if (Light->Actor->LightEffect == LE_Cylinder) {
        FOR_EACH_SAMPLE
            *Dest = Max(0, appFloor(*Src * (1.f - (Square(Vertex.X) + Square(Vertex.Y))
                                                      * InvRadius * InvRadius)));
        NEXT_SAMPLE
    } else if (Light->Actor->LightEffect == LE_Interference) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound((Vertex | Vertex) * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Angle = 11.f * appAtan2(appFastSqrt(Square(Vertex.X) + Square(Vertex.Y)),
                                              Vertex.Z);
                FLOAT Shape = 0.5f + 0.5f * appCos(Angle + 5.f * Light->Actor->Level->TimeSeconds);
                *Dest = appFloor(Shape * GLightFalloff[Dist] * *Src * Diffuse);
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
    } else if (Light->Actor->LightEffect == LE_Spotlight
               || Light->Actor->LightEffect == LE_StaticSpot) {
        // FAKEMATCH: the original has one more level of nesting here. The link expands calls by
        // their level, and retail calls here what it expands in the branches above.
        if (1) {
            FVector View = Light->Actor->GetViewRotation().Vector();
            FLOAT Edge = 1.f - Light->Actor->LightCone * (1.f / 256.f);
            FLOAT InvRange = 1.f / (1.f - Edge);
            FLOAT Offset = InvRange * Edge;
            FLOAT EdgeSquared = Edge * Edge;
            FOR_EACH_SAMPLE
                DWORD Dist = appRound(Vertex.SizeSquared() * Scale);
                if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                    FLOAT DistSquared = Vertex | Vertex;
                    FLOAT Along = Vertex | View;
                    if (Along > 0.f && Along * Along > DistSquared * EdgeSquared) {
                        FLOAT Shape = Square(Along * appFastInvSqrt(DistSquared) * InvRange
                                             - Offset);
                        *Dest = appFloor(Shape * GLightFalloff[Dist] * *Src * Diffuse);
                    } else {
                        *Dest = 0;
                    }
                } else {
                    *Dest = 0;
                }
            NEXT_SAMPLE
        }
    } else if (Light->Actor->LightEffect == LE_NonIncidence) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound(Vertex.SizeSquared() * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF)
                *Dest = appFloor(
                    *Src * Max(1.f - appFastSqrt(Vertex.SizeSquared()) * InvRadius, 0.f));
            else
                *Dest = 0;
        NEXT_SAMPLE
    } else if (Light->Actor->LightEffect == LE_QuadraticNonIncidence) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound(Vertex.SizeSquared() * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Radius = Max(Light->Radius, 1.f);
                *Dest = appFloor(
                    *Src * Max(1.f - Vertex.SizeSquared() * (1.f / (Radius * Radius)), 0.f));
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
    } else if (Light->Actor->LightEffect == LE_Shell) {
        FOR_EACH_SAMPLE
            DWORD Dist = appRound(Vertex.SizeSquared() * Scale);
            if (*Src && Dist >= 0 && Dist < NUM_FALLOFF) {
                FLOAT Depth = appFastSqrt(Vertex.SizeSquared()) * InvRadius;
                if (Depth >= 1.f || Depth <= 0.8f)
                    *Dest = 0;
                else
                    *Dest = appFloor(*Src * (1.f - 10.f * Abs(Depth - 0.9f)));
            } else {
                *Dest = 0;
            }
        NEXT_SAMPLE
    } else {
        FLOAT Diffuse = Abs(((Light->Position - LightMap->Base) | Surf->Plane)
                            * (1.f / Light->Radius));
        FLOAT FineScale = Scale * 4096.f;
        FLOAT Start = appRound((Vertex | Vertex) * FineScale);
        FLOAT StartX = appRound((Vertex | LightMap->StepX) * FineScale);
        FLOAT StartY = appRound((Vertex | LightMap->StepY) * FineScale);
        FLOAT StepXX = appRound((LightMap->StepX | LightMap->StepX) * FineScale);
        FLOAT StepYY = appRound((LightMap->StepY | LightMap->StepY) * FineScale);
        FLOAT StepXY = appRound((LightMap->StepX | LightMap->StepY) * FineScale);
        RowDistance = (INT)Start;
        RowDistanceStep = (INT)(2.f * StartY + StepYY);
        RowDistanceStep2 = (INT)(2.f * StepYY);
        RowStep = (INT)(2.f * StartX + StepXX);
        RowStepStep = (INT)(2.f * StepXY);
        StepStep = (INT)(2.f * StepXX);
        for (INT Y = MinY; Y <= MaxY; Y++) {
            Distance = RowDistance;
            DistanceStep = RowStep;
            INT X = MinX;
            if (MaxX - MinX + 1 >= 4) {
                do {
                    FALLOFF_SAMPLE
                    FALLOFF_SAMPLE
                    FALLOFF_SAMPLE
                    FALLOFF_SAMPLE
                    X += 4;
                } while (X + 3 < MaxX);
            }
            for (; X <= MaxX; X++) {
                FALLOFF_SAMPLE
            }
            RowDistance += RowDistanceStep;
            RowDistanceStep += RowDistanceStep2;
            RowStep += RowStepStep;
            Src += Stride - SizeX;
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_11f1d0(BYTE *Samples, FBspSurf *Surf, FLightMap *LightMap, FLightBitmap *Bitmap,
                   FDynamicLight *Light)
{
    Escape(ShapeLightSamples(Samples, Surf, LightMap, Bitmap, Bitmap->MinX, Bitmap->MinY,
                             Bitmap->MaxX, Bitmap->MaxY, Light));
}

// The link reads the functions below as context. Other sources record them.

// 0x4440 and its rounding form (core/platform_windows_s_rand.cpp)
INT appFloor(FLOAT F) { return appTrunc(floor(F)); }
INT appRound(FLOAT F) { return appFloor(F + 0.5f); }

template FLOAT Max(const FLOAT, const FLOAT);
template FLOAT Abs(const FLOAT);
