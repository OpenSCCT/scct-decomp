// versus_uniaudio_occlusion.cpp -- how much of a sound reaches the listener through the level
#include "versus_uniaudio_subsystem.h"
#include "versus_level_trace_types.h"

extern "C" double pow(double X, double Y);
extern "C" double sqrt(double X);
extern const FVector &GMath_Zero;           // the zero vector

class AZoneInfo;

struct FPointRegion {
    AZoneInfo *Zone;
    INT        iLeaf;
    BYTE       ZoneNumber;                  // +0x8
};

class UModel {
public:
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const;   // RVA 0x143370
};

class ULevel {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);

    BYTE    unk_0[0x13c];
    UModel *Model;                          // +0x13c
    BYTE    unk_140[0x3928];
    BYTE    ZoneDistance[64][64];           // +0x3a68, guess: the zones between two zones
};

class UMaterial {
public:
    BYTE unk_0[0x49];
    BYTE SurfaceType;                       // +0x49
};

// A trace result whose last members start at zero, as the original's default constructor has it.
struct FSoundTrace : public FCheckResult {
    FSoundTrace()
    {
        Material = 0;
        Field30 = 0;
        bNonBlocking = 0;
    }
};

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

// UUNIAudioSubsystem::GetOcclusion
UBOOL UUNIAudioSubsystem::GetOcclusion(BYTE &Surface, FLOAT &Volume, AActor *Actor,
                                       FVectorValue Location, FVectorValue Listener)
{
    FSoundTrace Near, Far;
    if (Actor->unk_2e5 == 1) {
        Volume = 1.f;
        Surface = 1;
        return 0;
    }
    ULevel *XLevel = Actor->XLevel;
    if (!XLevel->SingleLineCheck(Near, Actor, Location, Listener, 0x1286, GMath_Zero)) {
        Actor->XLevel->SingleLineCheck(Far, Actor, Listener, Location, 0x1286, GMath_Zero);
        FVector Delta = Far.Location - Near.Location;
        FLOAT Thickness;
        Volume = Thickness = sqrt(Delta.X * Delta.X + Delta.Y * Delta.Y + Delta.Z * Delta.Z)
            * (1.0 / 700.0);
        Volume = 2.f - Thickness;
        if (Near.Material)
            Surface = Near.Material->SurfaceType;
        else
            Surface = 0;
        BYTE FarSurface = Far.Material ? Far.Material->SurfaceType : 0;
        if (Surfaces[FarSurface].Volume < Surfaces[Surface].Volume)
            Surface = FarSurface;
        Volume *= Surfaces[Surface].Volume;
        FPointRegion NearRegion = Actor->XLevel->Model->PointRegion(
            (AZoneInfo *)Viewport->Actor->Level, Near.Location);
        FPointRegion FarRegion = Actor->XLevel->Model->PointRegion(
            (AZoneInfo *)Viewport->Actor->Level, Far.Location);
        if (FarRegion.ZoneNumber) {
            INT Distance = Actor->XLevel->ZoneDistance[NearRegion.ZoneNumber][FarRegion.ZoneNumber];
            Volume = Min(1.f, (FLOAT)pow(0.95f, Distance * Distance) * Volume * 1.5f);
            if (NearRegion.ZoneNumber == FarRegion.ZoneNumber)
                Volume += (1.f - Volume) * 0.5f;
            return 1;
        }
    }
    Volume = 1.f;
    Surface = 1;
    return 0;
}

// Scaffolding for the link, not part of the unit.
INT Driver_Occlusion(UUNIAudioSubsystem *Audio, AActor *Actor, BYTE &Surface, FLOAT &Volume)
{
    return Audio->GetOcclusion(Surface, Volume, Actor, Actor->Location, Audio->ListenerLocation)
        + Audio->GetOcclusion(Surface, Volume, Actor, Audio->ListenerLocation, Actor->Location);
}
