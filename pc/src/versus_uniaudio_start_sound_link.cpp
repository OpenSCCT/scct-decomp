// versus_uniaudio_start_sound_link.cpp -- bodies UUNIAudioSubsystem::StartSound is linked with
//
// Never a unit of its own. The bodies tell the link which registers these functions take their
// arguments in.
#include "versus_uniaudio_start_scene.h"
#include "versus_level_trace_types.h"
#include "versus_leaf_0746e0.h"

DOUBLE appSeconds();
extern "C" double pow(double X, double Y);
extern "C" double sqrt(double X);
extern "C" double log(double Value);
#pragma intrinsic(pow, sqrt)

// In Choices: play the sound in a loop, for as long as this many repeats take.
#define REPEAT_Loop 0x2000

// UUNIAudioSubsystem::PlaySequence, RVA 0x206f00
UBOOL UUNIAudioSubsystem::PlaySequence(FSoundSequence *Sequence, FVector Location)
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
    FVector View = SceneNode->ScreenToCamera.TransformFPlane(FPlane(Screen, 1.f));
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

// UUNIAudioSubsystem::GetOcclusion
UBOOL UUNIAudioSubsystem::GetOcclusion(FLOAT &Volume, BYTE &Surface,
                                       FVector Location, FVector Listener, AActor *Actor)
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

// The interface and property sets, named after what they are; the values are the published ones.
extern const GUID IID_IKsPropertySet;                   // RVA 0x2dfa10
extern const GUID DSPROPSETID_EAX30_ListenerProperties; // RVA 0x2f0bc0
extern const GUID DSPROPSETID_EAX30_BufferProperties;   // RVA 0x2f0bd0

enum { DSPROPERTY_EAXBUFFER_OCCLUSIONPARAMETERS = 3 };

struct EAXOCCLUSIONPROPERTIES {
    LONG  lOcclusion;
    FLOAT flOcclusionLFRatio;
    FLOAT flOcclusionRoomRatio;
    FLOAT flOcclusionDirectRatio;
};

// FSoundDevice::SetOcclusion
void FSoundDevice::SetOcclusion(FSoundSource *Source, FLOAT Volume,
                                const FSoundOcclusion *Occlusion)
{
    if (EAX) {
        EAXOCCLUSIONPROPERTIES Properties;
        Properties.lOcclusion = (LONG)(868.589f * log(Max(Volume, MIN_VOLUME)));
        Properties.flOcclusionLFRatio = Occlusion->LFRatio;
        Properties.flOcclusionRoomRatio = Occlusion->RoomRatio;
        Properties.flOcclusionDirectRatio = 1.f;
        Source->EAX->Set(DSPROPSETID_EAX30_BufferProperties,
                         DSPROPERTY_EAXBUFFER_OCCLUSIONPARAMETERS, 0, 0, &Properties, 4);
    } else {
        FLOAT Distance = Max(Volume * Source->Radius, 0.1f);
        IDirectSound3DBuffer *Buffer = Source->Buffer3D;
        if (Buffer) {
            Buffer->SetMinDistance(Distance, DS3D_DEFERRED);
            Buffer->SetMaxDistance(1000000000.f, DS3D_DEFERRED);
        }
    }
}

// UUNIAudioSubsystem::PlaySound, RVA 0x203d00: the caller the link starts from
UBOOL UUNIAudioSubsystem::PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                                    FLOAT Volume, FLOAT Radius, FLOAT Pitch, DWORD Flags,
                                    FLOAT FadeInTime, FLOAT Priority, INT Bone)
{
    return StartSound(Actor, Id, Sound, Location, Volume, Radius, Pitch, Flags, FadeInTime,
                      Priority, Bone, 0);
}

// Scaffolding for the link, not part of any unit.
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

INT Driver_Occlusion2(UUNIAudioSubsystem *Audio, AActor *Actor, BYTE &Surface, FLOAT &Volume)
{
    return Audio->GetOcclusion(Volume, Surface, Actor->Location, Audio->ListenerLocation, Actor)
        + Audio->GetOcclusion(Volume, Surface, Audio->ListenerLocation, Actor->Location, Actor);
}

INT Driver_Setup2(FSoundDevice *Device, FSoundSource *Source, FSoundOcclusion *Occlusion,
                 FLOAT Volume)
{
    Device->SetOcclusion(Source, Volume, Occlusion);
    return 0;
}
