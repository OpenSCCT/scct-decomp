// uniaudio_sequence_play.cpp -- playing the sounds of a sound object one after the other
#include "uniaudio_start_types.h"
#include "../math/core_math_functions.h"
#include "sound_globals.h"

// Id: the low bits choose a slot, and 8 there marks an ambient sound.
#define SLOT_Mask 0xe
#define SLOT_Ambient 8

// UUNIAudioSubsystem::PlaySound, 0x203d00: here as the caller the link starts from.
UBOOL UUNIAudioSubsystem::PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                                    FLOAT Volume, FLOAT Radius, FLOAT Pitch, DWORD Flags,
                                    FLOAT FadeInTime, FLOAT Priority, INT Bone)
{
    return StartSound(Actor, Id, Sound, Location, Volume, Radius, Pitch, Flags, FadeInTime,
                      Priority, Bone, 0);
}

// FAKEMATCH: the original is UUNIAudioSubsystem::StartSound, 0x203d50. This body is a draft that
// does not match yet. The link needs it here, ahead of PlaySequence, to pass this on the stack and the
// address of Location in eax.
UBOOL UUNIAudioSubsystem::StartSound(AActor *Actor, INT Id, USound *Sound,
                                     const FVector &Location, FLOAT Volume, FLOAT Radius,
                                     FLOAT Pitch, DWORD Flags, FLOAT FadeInTime, FLOAT Priority,
                                     INT Bone, FSoundSequence *Sequence)
{
    if (!Viewport || !Sound)
        return 0;
    if (!Sound->Handle) {
        RegisterSound(Sound);
        if (!Sound->Handle)
            return 0;
    }
    if (!(Flags & SOURCE_Music))
        Volume *= Sound->Volume;

    if (Sound->Flags & SOUND_AtRandom) {
        USound *Choice = ChooseAtRandom(Sound);
        if (!Choice)
            return 1;
        return StartSound(Actor, Id, Choice, Location, Volume, Radius, Pitch, Flags, FadeInTime,
                          Priority, Bone, Sequence);
    }
    if (Sound->Flags & SOUND_BySurface) {
        USound *Choice = ChooseBySurface(Sound, Actor, Location);
        if (!Choice)
            return 1;
        return StartSound(Actor, Id, Choice, Location, Volume, Radius, Pitch, Flags, FadeInTime,
                          Priority, Bone, Sequence);
    }
    if (Sound->Flags & SOUND_Sequence) {
        if (Sequence)
            return 0;
        FSoundSequence *NewSequence = new FSoundSequence;
        NewSequence->Sound = Sound;
        NewSequence->Index = 0;
        NewSequence->Repeats = 0;
        NewSequence->Actor = Actor;
        NewSequence->Bone = Bone;
        NewSequence->Id = Id;
        NewSequence->Volume = Volume;
        NewSequence->Radius = Radius;
        NewSequence->Pitch = Pitch;
        NewSequence->Flags = Flags;
        NewSequence->Priority = Priority;
        return PlaySequence(NewSequence, Location);
    }

    if (Sound->Radius > 0.f)
        Radius = Sound->Radius;
    Flags |= Sound->Flags;
    Volume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
    if (!(Flags & SOURCE_Music))
        Volume *= SoundVolume;
    else
        Flags &= ~0x20;
    Pitch = Clamp(Pitch, 0.5f, 2.f);
    Volume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);

    FVector Origin;
    if (Bone > -1 && Actor && Actor->Mesh && Actor->Mesh->IsA(&USkeletalMesh::PrivateStaticClass)) {
        Origin = ((USkeletalMeshInstance *)Actor->MeshInstance)->GetBoneCoords(Bone, 0).Origin;
    } else {
        Origin = Location;
        Bone = -1;
    }
    if (Actor && Actor->IsA(&APawn::PrivateStaticClass) && CastPawn(Actor)->IsLocallyControlled()) {
        Actor = Viewport->Actor;
        Bone = -1;
        Origin = ListenerLocation;
    }

    BYTE Surface;
    FLOAT Importance;
    if (Priority != 0.f && (Id & SLOT_Mask) == SLOT_Ambient) {
        Importance = Priority;
    } else {
        FLOAT HeardRadius = Radius;
        if (!(Flags & SOURCE_Unpositioned)) {
            FLOAT Occlusion;
            if (GetOcclusion(Surface, Occlusion, Actor ? Actor : Viewport->Actor, Origin,
                             ListenerLocation))
                HeardRadius = Occlusion * Radius;
        }
        Importance = GetPriority(Viewport, Origin, Volume, HeardRadius, Flags);
    }

    FLOAT Lowest = Importance;
    if (!(Id & SLOT_Mask)) {
        GNextSoundId--;
        Id = GNextSoundId << 4;
    }

    INT Index = -1;
    INT i;
    for (i = 0; i < Device.Sources.Num(); i++) {
        if (!Device.Sources(i).SlotId) {
            Index = i;
            break;
        }
    }
    if (i == Device.Sources.Num()) {
        Index = -1;
        for (i = 0; i < Device.Sources.Num(); i++) {
            if ((Device.Sources(i).SlotId & ~1) == (Id & ~1)) {
                if (Id & 1)
                    return 0;
                Index = i;
                break;
            }
            if (Device.Sources(i).Priority < Lowest) {
                Lowest = Device.Sources(i).Priority;
                Index = i;
            }
        }
    }
    if (Index == -1)
        return 0;

    StopSource(Index);
    Device.Sources(Index).AudibleRadius = Radius;
    Device.Sources(Index).OldRadius = Max(Radius, 1.f);
    Device.Sources(Index).NewRadius = Radius;
    Device.Sources(Index).Sequence = Sequence;
    Surface = 0;
    if (!(Flags & SOURCE_Unpositioned)) {
        AActor *Target = Actor ? Actor : Viewport->Actor;
        FLOAT Occlusion;
        if (GetOcclusion(Surface, Occlusion, Target, Origin, ListenerLocation)) {
            FPointRegion Region = Target->XLevel->Model->PointRegion((AZoneInfo *)Target->Level,
                                                                     Origin);
            Device.Sources(Index).AudibleRadius = Target->XLevel->GetZoneAttenuation(
                Region.ZoneNumber, ListenerRegion.ZoneNumber, 0.8f) * Radius;
            FLOAT OccludedRadius = Occlusion * Radius;
            Device.Sources(Index).OldRadius = OccludedRadius;
            Device.Sources(Index).NewRadius = OccludedRadius;
        }
    }
    Device.Sources(Index).BaseRadius = Radius != 0.f ? Radius : 10.f;

    if (Zoom != 0.f) {
        AActor *ViewActor = Viewport->Actor;
        FVector ViewLocation = ViewActor->Location;
        FRotator ViewRotation = ViewActor->Rotation;
        Viewport->Actor->GetPlayerView(ViewActor, ViewLocation, ViewRotation, 1);
        FPlayerSceneNode SceneNode(Viewport, &Viewport->RenderTarget, ViewActor, ViewActor,
                                   Viewport->Actor->FovAngle);
        FLOAT Factor = GetZoomFactor(&SceneNode, Origin);
        Radius *= Factor;
        Device.Sources(Index).AudibleRadius *= Factor;
        Device.Sources(Index).OldRadius *= Factor;
        Device.Sources(Index).NewRadius *= Factor;
    }

    Device.Sources(Index).Sound = Sound;
    Device.Sources(Index).SlotId = Id;
    Device.Sources(Index).Actor = Actor;
    Device.Sources(Index).Bone = Bone;
    Device.Sources(Index).Priority = Importance;
    Device.Sources(Index).Location = (Flags & SOURCE_Unpositioned)
        ? (const FVector &)GMath_Zero : Origin;
    Device.Sources(Index).Radius = Radius != 0.f ? Radius : 10.f;
    Device.Sources(Index).RadiusTime = Viewport->CurrentTime;
    Device.Sources(Index).FadeTime = FadeInTime;
    Device.Sources(Index).FadeElapsed = 0.f;
    Device.Sources(Index).State = FadeInTime > 0.f ? SOURCEFADE_In : SOURCEFADE_None;
    Device.Sources(Index).Volume = Volume;
    Device.Sources(Index).unk_5c = 1;
    Device.Sources(Index).bPaused = 0;
    Device.Sources(Index).Flags = ((Flags & SOURCE_Stream)
        ? Device.Streams(Sound->Handle - 1).Flags : Device.Samples(Sound->Handle - 1).Flags)
        | Flags;

    if (!Device.CreateSource(&Device.Sources(Index))) {
        Device.Sources(Index).Sound = 0;
        Device.Sources(Index).Actor = 0;
        Device.Sources(Index).Flags = 0;
        Device.Sources(Index).Priority = 0.f;
        Device.Sources(Index).SlotId = 0;
        Device.Sources(Index).unk_5c = 0;
        Device.Sources(Index).bPaused = 0;
        return 0;
    }

    Device.SetVolume(&Device.Sources(Index), Device.Sources(Index).Volume);
    Device.SetPitch(&Device.Sources(Index),
                    (Flags & SOURCE_Music) ? Pitch : Pitch * WeirdSounds);
    if (!(Flags & SOURCE_Unpositioned)) {
        Device.SetPosition(&Device.Sources(Index), Device.Sources(Index).Location);
        FVector Velocity = Actor ? Actor->Velocity : (const FVector &)GMath_Zero;
        FVector Final = Velocity;
        if (Actor == Viewport->Actor || Velocity.Size() > 300.f)
            Final = GMath_Zero;
        if (Device.Sources(Index).Buffer3D)
            Device.Sources(Index).Buffer3D->SetVelocity(Final.X, Final.Y, Final.Z, DS3D_IMMEDIATE);
        Device.SetDistances(&Device.Sources(Index), Max(0.001f, Radius), MAX_DISTANCE,
                            DS3D_IMMEDIATE);
        Device.SetOcclusion(&Device.Sources(Index), (FSoundOcclusion *)&Surfaces[Surface],
                            Device.Sources(Index).OldRadius / Radius);
    }
    Device.PlaySource(&Device.Sources(Index));
    Device.CloseUnusedStreams();
    return 1;
}

DOUBLE appSeconds();

// In Choices: play the sound in a loop, for as long as this many repeats take.
#define REPEAT_Loop 0x2000

// UUNIAudioSubsystem::PlaySequence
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
