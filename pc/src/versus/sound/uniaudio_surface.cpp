// uniaudio_surface.cpp -- the sound that fits the surface below an actor
#include "uniaudio_subsystem.h"
#include "../collision/level_trace_types.h"
#include "leaf_0746e0.h"

class ULevel {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

class USkeletalMesh {
public:
    static UClass PrivateStaticClass;
};

// A material, as the class test in d3d/leaf_0746e0.cpp sees it. One that passes the test
// changes another material, which has the surface type.
struct FSurfaceMaterial : public UnkType_746e0_Object {
    BYTE              unk_28[0x20];
    BYTE              SurfaceType;      // +0x48
    FSurfaceMaterial *Material;         // +0x4c
};

inline UBOOL IsModifier(FSurfaceMaterial *Object)
{
    for (UnkType_746e0_Class *Class = Object->unk_24; Class; Class = Class->unk_28) {
        if (Class == &Unk_10cc3638)
            return 1;
    }
    return 0;
}

// Returns the material if its class chain reaches Unk_10cc3638, else 0. The link kept the first
// call to it below, the function at RVA 0x746e0, and expanded the second.
inline FSurfaceMaterial *CastModifier(FSurfaceMaterial *Object)
{
    return Object && IsModifier(Object) ? Object : 0;
}

#define NO_SURFACE 255

// UUNIAudioSubsystem::ChooseBySurface
USound *UUNIAudioSubsystem::ChooseBySurface(USound *Sound, AActor *Actor, FVector Location)
{
    INT Surface = 0;
    if (Device.ForcedSurface == NO_SURFACE) {
        FCheckResult Hit(1.f);
        if (Actor) {
            FVector Down(0.f, 0.f, -1.5f);
            if (!Actor->Mesh || !Actor->Mesh->IsA(&USkeletalMesh::PrivateStaticClass)) {
                FCoords Coords = GMath.UnitCoords / Actor->Rotation;
                Down = -Coords.XAxis;
            }
            Actor->XLevel->SingleLineCheck(Hit, Actor, Location + Down * 100.f,
                                           Location - Down * 10.f, 0x1297, GMath_Zero);
            if (Hit.Material && Hit.Primitive) {
                FSurfaceMaterial *Material = (FSurfaceMaterial *)Hit.Material;
                FSurfaceMaterial *Modifier = CastModifier(Material);
                while (Modifier) {
                    Material = Modifier->Material;
                    Modifier = CastModifier(Material);
                }
                Surface = Material->SurfaceType;
            }
        }
    } else {
        Surface = Device.ForcedSurface;
        Device.ForcedSurface = NO_SURFACE;
    }
    INT i;
    for (i = 0; i < Sound->Sounds.Num(); i++) {
        if (Surface == Sound->Choices(i))
            return Sound->Sounds(i);
    }
    for (i = 0; i < Sound->Sounds.Num(); i++) {
        if (Sound->Choices(i) == 0)
            return Sound->Sounds(i);
    }
    return 0;
}

// Scaffolding for the link, not part of the unit. Retail has the accessor also from an object that
// is outside the link, so it keeps the ordinary calling convention. Its address has the same effect.
USound *&(TArray<USound *>::*GSoundAt)(INT) = &TArray<USound *>::operator();
void Driver_Surface(UUNIAudioSubsystem *Audio, USound *Sound, AActor *Actor)
{
    Sound = Audio->ChooseBySurface(Sound, Actor, Actor->Location);
    Actor->AmbientSound = Audio->ChooseBySurface(Sound, Actor, Actor->Location);
}
