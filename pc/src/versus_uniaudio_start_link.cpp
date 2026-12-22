// versus_uniaudio_start_link.cpp -- bodies UUNIAudioSubsystem::StartSound is linked with
//
// Never a unit of its own. The bodies tell the link which registers these functions take their
// arguments in.
#include "versus_uniaudio_start_types.h"
#include "versus_level_trace_types.h"
#include "versus_leaf_0746e0.h"

inline FVector operator-(const FVector &V) { return FVector(-V.X, -V.Y, -V.Z); }

DOUBLE appSeconds();
extern "C" double pow(double X, double Y);
extern "C" double sqrt(double X);
#pragma intrinsic(pow, sqrt)

// In Choices: play the sound in a loop, for as long as this many repeats take.
#define REPEAT_Loop 0x2000

// UUNIAudioSubsystem::PlaySequence, RVA 0x206f00
UBOOL UUNIAudioSubsystem::PlaySequence(FSoundSequence *Sequence, FVectorValue Location)
{
    if (Sequence->Index == Sequence->Sound->Sounds.Num()) {
        GMalloc->Free(Sequence);
        return 0;
    }
    Sequence->EndTime = 0.0;
    if (!Sequence->Repeats) {
        Sequence->Repeats = Sequence->Sound->Choices(Sequence->Index);
        if (Sequence->Repeats & REPEAT_Loop) {
            Sequence->Repeats &= ~REPEAT_Loop;
            DOUBLE Duration = Sequence->Sound->Sounds(Sequence->Index)->GetDuration()
                * Sequence->Repeats;
            Sequence->EndTime = appSeconds() + Duration;
            Sequence->Repeats = 1;
        }
    }
    DWORD LoopFlag = Sequence->EndTime > 0.0 ? SOURCE_Loop : 0;
    if (StartSound(Sequence->Actor, Sequence->Id, Sequence->Sound->Sounds(Sequence->Index),
                   Location, Sequence->Volume, Sequence->Radius, Sequence->Pitch,
                   Sequence->Flags | LoopFlag, 0.f, Sequence->Priority, Sequence->Bone,
                   Sequence)) {
        if (--Sequence->Repeats == 0)
            Sequence->Index++;
    } else {
        Sequence->Index++;
        PlaySequence(Sequence, Location);
    }
    return 1;
}

extern FLOAT GSoundRadiusScale;         // RVA 0x371afc, invented name

template<class T> inline T Square(const T A) { return A * A; }

// UUNIAudioSubsystem::GetPriority, RVA 0x206bc0
FLOAT UUNIAudioSubsystem::GetPriority(UViewport *Listener, FVectorValue Location,
                                      FLOAT Volume, FLOAT Radius, DWORD Flags)
{
    FLOAT Priority;
    if (Radius != 0.f) {
        AActor *Target = Listener->Actor->GetViewTarget();
        FVector Delta = Target->Location - Location;
        Priority = Clamp(1.f - (Delta | Delta) / Square(GSoundRadiusScale * Radius), 0.01f, 1.f);
    } else {
        Priority = 1.f;
    }
    FLOAT Bonus = (FLOAT)((Flags & 16) ? 1 : 0) + (FLOAT)((Flags & SOURCE_Music) ? 2 : 0)
        + (FLOAT)((Flags & SOURCE_Stream) ? 1 : 0);
    return Priority * Volume + Bonus;
}

// A material, as the class test in versus_leaf_0746e0.cpp sees it. One that passes the test
// changes another material, which has the surface type.
struct FSurfaceMaterial : public UnkType_746e0_Object {
    BYTE              unk_28[0x20];
    BYTE              SurfaceType;      // +0x48
    FSurfaceMaterial *Material;         // +0x4c
};

// Returns the material if its class chain reaches Unk_10cc3638, else 0. The original has one
// function for this, the recorded one at RVA 0x746e0. The link kept the first call to it below
// and inlined the second.
UnkType_746e0_Object *Unk_746e0(UnkType_746e0_Object *Object);
inline FSurfaceMaterial *CastModifier(FSurfaceMaterial *Object)
{
    if (!Object)
        return 0;
    for (UnkType_746e0_Class *Class = Object->unk_24; Class; Class = Class->unk_28) {
        if (Class == &Unk_10cc3638)
            return Object;
    }
    return 0;
}

#define NO_SURFACE 255

// UUNIAudioSubsystem::ChooseBySurface, RVA 0x206cf0
USound *UUNIAudioSubsystem::ChooseBySurface(USound *Sound, AActor *Actor, FVectorValue Location)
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
                FSurfaceMaterial *Modifier = (FSurfaceMaterial *)Unk_746e0(Material);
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

// FSceneNode::Project, RVA 0x112d60
FPlane FSceneNode::Project(const FVector &Point)
{
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.0f));
    FLOAT RHW = 1.0f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

// UUNIAudioSubsystem::GetZoomFactor, RVA 0x206280
FLOAT UUNIAudioSubsystem::GetZoomFactor(FSceneNode *SceneNode, const FVector &Location)
{
    FPlane Screen = SceneNode->Project(Location);
    FVectorValue View = SceneNode->ScreenToCamera.TransformFPlane(FPlane(Screen, 1.f));
    FLOAT Factor = Min<FLOAT>(Screen.W > 0.f
        ? sqrt(View.X * View.X + View.Y * View.Y) * (112.5 / Viewport->Actor->FovAngle) : 1.0, 1.f);
    return (3.f - Factor * 3.9f) * Zoom + 1.f;
}

// UClass, as far as Cast walks it: each class points to the one it extends.
struct FClassLink {
    BYTE        unk_0[0x28];
    FClassLink *SuperClass;
};

// Cast<APawn>, RVA 0xc20f0
__declspec(noinline) APawn *CastPawn(UObject *Object)
{
    if (Object) {
        for (FClassLink *Class = (FClassLink *)Object->GetClass(); Class;
             Class = Class->SuperClass) {
            if (Class == (FClassLink *)&APawn::PrivateStaticClass)
                return (APawn *)Object;
        }
    }
    return 0;
}

// APawn::IsLocallyControlled, RVA 0xafe10
UBOOL APawn::IsLocallyControlled()
{
    if (Controller && ((APlayerController *)Controller)->IsLocal())
        return 1;
    return 0;
}

// ULevel::GetZoneAttenuation, RVA 0xf82a0
FLOAT ULevel::GetZoneAttenuation(INT From, INT To, FLOAT Base)
{
    INT Distance = ZoneDistance[From][To];
    return pow(Base, Distance * Distance);
}

void Driver_StartLink(UUNIAudioSubsystem *Audio, FSoundSequence *Sequence, AActor *Actor,
                      ULevel *Level, INT From, INT To, FLOAT *Result, FSceneNode *SceneNode)
{
    Audio->PlaySequence(Sequence, Actor->Location);
    Audio->PlaySequence(Sequence, Actor->Velocity);
    Actor->AmbientSound = Audio->ChooseBySurface(Sequence->Sound, Actor, Actor->Location);
    Result[2] = Audio->GetPriority(Audio->Viewport, Actor->Location, Result[3], Result[4], From)
        + Audio->GetPriority(Audio->Viewport, Actor->Velocity, Result[4], Result[3], 0x32);
    Result[8] = Audio->GetZoomFactor(SceneNode, Actor->Velocity);
    Result[9] = Audio->GetZoomFactor(SceneNode, Actor->Location);
    *(FPlane *)&Result[4] = SceneNode->Project(Actor->Location);
    APawn *Pawn = CastPawn(Actor);
    if (Pawn && Pawn->IsLocallyControlled())
        *Result = Level->GetZoneAttenuation(From, To, 0.5f);
    Result[1] = Level->GetZoneAttenuation(To, From, 0.75f);
}
