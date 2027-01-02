// soft_body_simulation.cpp -- one step of a soft body: wind, forces, movement and links
#include "../actor/level_infos.h"
#include "../core/mem_stack.h"
#include "../engine/editor_globals.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include "../math/particle_motion.h"
#include "../object/class.h"
#include "soft_body.h"
#include "wind_maker.h"

// UESoftBody::GetRenderBoundingBox: the box that UPrimitive keeps.
FBox UESoftBody::GetRenderBoundingBox(const AActor *Actor)
{
    return BoundingBox;
}

// UESoftBody::UpdateIfRendered: a step for a body that was drawn a short time ago. The name is invented.
void UESoftBody::UpdateIfRendered()
{
    if (Owner && LastRenderTime + GSoftBodyRenderTimeout > Owner->Level->TimeSeconds)
        Update();
}

// UESoftBody::SatisfyConstraints: brings twins together and keeps the particles out of the collision
// primitives, as often as the body asks for. The name is invented.
void UESoftBody::SatisfyConstraints()
{
    for (INT i = 0; i < NumIterations; i++) {
        VirtualSlot46();
        NormalizeLinks();
    }
}

// UESoftBody::SerializeStreams: a plain body has no render streams to save. The name is invented.
void UESoftBody::SerializeStreams(FArchive &Ar)
{
}

// UESoftBody::InitFromOwner: a plain body takes nothing over from its actor. The name is invented.
void UESoftBody::InitFromOwner()
{
}

// UESoftBody::SelectCollision: remembers which collision primitive the editor works on. The name is invented.
void UESoftBody::SelectCollision(INT Index, INT Kind)
{
    SelectedIndex = Index;
    SelectedKind = Kind;
}

// UESoftBody::ClearSelection: the editor works on no collision primitive. The name is invented.
void UESoftBody::ClearSelection()
{
    SelectedIndex = -1;
    SelectedKind = COLLISION_None;
}

// UESoftBody::AccumulateForces: the acceleration of every free particle from gravity, wind and what has hit it
// since the last step. The name is invented.
void UESoftBody::AccumulateForces()
{
    FVector LocalGravity;
    if (bGravityInWorld)
        LocalGravity = Owner->ToLocalDir(Gravity);
    else
        LocalGravity = Gravity;
    for (INT i = 0; i < Particles.Num(); i++) {
        if (!Particles(i).IsFixed()) {
            Particles(i).Acceleration = LocalGravity + Particles(i).WindForce + Particles(i).Force;
            Particles(i).Force = FVector(0, 0, 0);
        }
    }
}

// UESoftBody::MoveParticles: one step in time for every free particle. The name is invented.
void UESoftBody::MoveParticles()
{
    FLOAT SquaredTime = DeltaTime * DeltaTime;
    for (INT i = 0; i < Particles.Num(); i++) {
        FESBParticle &Particle = Particles(i);
        if (!Particle.IsFixed())
            MoveVerlet(Particle.Location, Particle.OldLocation, Particle.Acceleration, SquaredTime);
    }
}

// UESoftBody::MergeTwin: two particles that move as one meet in the middle, or where the fixed one is. The name
// is invented.
void UESoftBody::MergeTwin(FESBParticle &A, FESBParticle &B)
{
    if (!A.IsFixed() && !B.IsFixed()) {
        const FVector &Location = B.Location;
        A.Location += Location;
        A.Location *= 0.5f;
        B.Location = A.Location;
        const FVector &OldLocation = B.OldLocation;
        A.OldLocation += OldLocation;
        A.OldLocation *= 0.5f;
        B.OldLocation = A.OldLocation;
    } else if (!A.IsFixed()) {
        A.Location = B.Location;
        A.OldLocation = B.OldLocation;
    } else if (!B.IsFixed()) {
        B.Location = A.Location;
        B.OldLocation = A.OldLocation;
    }
}

// UESoftBody::MergeTwins: brings all pairs together. The name is invented.
void UESoftBody::MergeTwins()
{
    INT i;
    for (i = 0; i < ExtraTwins.Num(); i++)
        MergeTwin(Particles(ExtraTwins(i).v1), Particles(ExtraTwins(i).v2));
    for (i = 0; i < Twins.Num(); i++)
        MergeTwin(Particles(Twins(i).v1), Particles(Twins(i).v2));
}

// UESoftBody::NormalizeLinks: brings every link back to its length. Two free particles share the error, a fixed
// one leaves all of it to the other. The name is invented.
void UESoftBody::NormalizeLinks()
{
    for (INT Iteration = 0; Iteration < NumNormalizeIterations; Iteration++) {
        for (INT i = 0; i < Links.Num(); i++) {
            FESBLink &Link = Links(i);
            FESBParticle &A = Particles(Link.A);
            FESBParticle &B = Particles(Link.B);
            FVector Delta = B.Location - A.Location;
            FLOAT Distance = Delta.Size();
            if (Distance > 0.f) {
                if (!A.IsFixed() && !B.IsFixed()) {
                    FLOAT Error = (Distance - Link.Length) * 0.5f;
                    Delta *= Error / Distance;
                    A.Location += Delta;
                    B.Location -= Delta;
                } else {
                    Delta *= (Distance - Link.Length) / Distance;
                    if (!A.IsFixed())
                        A.Location += Delta;
                    else
                        B.Location -= Delta;
                }
            } else if (!(A.Flags & FESBParticle::TWIN) || !(B.Flags & FESBParticle::TWIN)) {
                if (!A.IsFixed())
                    A.Location.X += 0.1f;
                else
                    B.Location.X += 0.1f;
            }
        }
        MergeTwins();
    }
}

// UESoftBody::AddImpulse: a push that the next step turns into movement. The name is invented.
void UESoftBody::AddImpulse(INT Index, const FVector &Impulse)
{
    Particles(Index).Force += Impulse / OldDeltaTime;
}

// UESoftBody::HitAttachedActor: passes a hit on an actor that hangs on the body to the particle that holds it.
// The name is invented.
void UESoftBody::HitAttachedActor(AActor *Actor, const FVector &Momentum)
{
    FVector Push = Momentum;
    FLOAT Size = Push.Size();
    if (Size > 5000.f)
        Push *= 5000.f / Size;
    for (INT i = 0; i < Attachments.Num(); i++) {
        if (Actor && Attachments(i).AttachedActor == Actor) {
            AddImpulse(Attachments(i).Hook, WorldToLocal.TransformNormal(Push * HitDamping));
            return;
        }
    }
}

// UESoftBody::ExplosionHit: pushes every particle away from a place in the world. The name follows
// execSBExplosionHit, which calls it.
void UESoftBody::ExplosionHit(const FVector &Location, INT Option)
{
    FVector Center = WorldToLocal.TransformFVector(Location);
    FVector Push;
    for (INT i = 0; i < Particles.Num(); i++) {
        Push = Particles(i).Location - Center;
        Push.Normalize((appFrand() + 1.f) * 500.f);
        AddImpulse(i, Push);
    }
}

// UESoftBody::GetCollisionBoundingBox: the box around the particles in the world. A body that has not moved yet
// takes its place from the actor first.
FBox UESoftBody::GetCollisionBoundingBox(const AActor *Actor)
{
    if (LastRenderTime == -10.f) {
        LocalToWorld = Owner->LocalToWorld();
        WorldToLocal = LocalToWorld.Inverse();
    }
    return Bounds.TransformBy(LocalToWorld);
}

// UESoftBody::Update: one step of the body. The name is invented.
void UESoftBody::Update()
{
    LocalToWorld = Owner->LocalToWorld();
    WorldToLocal = LocalToWorld.Inverse();
    DeltaTime = (1.f - GSoftBodyTimeWeight) * OldDeltaTime
                + Clamp(Owner->Level->m_dT, 0.015f, 0.05f) * GSoftBodyTimeWeight;
    OldDeltaTime = DeltaTime;
    GatherColliders();
    UpdateWind();
    AccumulateForces();
    MoveParticles();
    SatisfyConstraints();
    CollideWithPrimitives();
    UpdateAttachments();
    TArray<FESBCollider> &List = Colliders;     // its storage stays for the next step
    List.ArrayNum = 0;
    OldOwnerRotation = Owner->Rotation;
    OldOwnerLocation = Owner->Location;
}

// UESoftBody::RemoveAttach: takes an actor off the body. The name follows execRemoveAttach, which calls it.
void UESoftBody::RemoveAttach(AActor *Actor)
{
    for (INT i = 0; i < Attachments.Num(); i++) {
        if (Attachments(i).AttachedActor == Actor) {
            Attachments.Remove(i);
            return;
        }
    }
}

// UESoftBody::RemoveSelectedCollision: deletes the collision primitive that the editor has picked, from the actor
// and from the body. The name is invented.
void UESoftBody::RemoveSelectedCollision()
{
    switch (SelectedKind) {
    case COLLISION_Sphere:
        if (SelectedIndex >= 0 && SelectedIndex < Owner->collSpheres.Num()) {
            Owner->collSpheres.Remove(SelectedIndex);
            CollisionSpheres.Remove(SelectedIndex);
        }
        break;
    case COLLISION_Box:
        if (SelectedIndex >= 0 && SelectedIndex < Owner->collBoxes.Num()) {
            Owner->collBoxes.Remove(SelectedIndex);
            CollisionBoxes.Remove(SelectedIndex);
        }
        break;
    case COLLISION_Plane:
        if (SelectedIndex >= 0 && SelectedIndex < Owner->collPlanes.Num()) {
            Owner->collPlanes.Remove(SelectedIndex);
            CollisionPlanes.Remove(SelectedIndex);
        }
        break;
    }
    SelectedIndex = -1;
    SelectedKind = COLLISION_None;
}

// UESoftBody::Slash: cuts the twins near a place in the world apart, or all of them for the place (0, 0, 0). The
// name follows execSBSlash, which calls it.
void UESoftBody::Slash(const FVector &Location)
{
    INT i;
    if (Location.SizeSquared() > 0.f) {
        FVector Center = Owner->ToLocal(Location);
        for (i = 0; i < ExtraTwins.Num(); i++) {
            if ((Particles(ExtraTwins(i).v1).Location - Center).Size() < Owner->fragileRadius) {
                Particles(ExtraTwins(i).v1).Flags &= ~FESBParticle::TWIN;
                Particles(ExtraTwins(i).v2).Flags &= ~FESBParticle::TWIN;
                ExtraTwins.Remove(i--);
            }
        }
        for (i = 0; i < Twins.Num(); i++) {
            if ((Particles(Twins(i).v1).Location - Center).Size() < Owner->fragileRadius) {
                Particles(Twins(i).v1).Flags &= ~FESBParticle::TWIN;
                Particles(Twins(i).v2).Flags &= ~FESBParticle::TWIN;
                Twins.Remove(i--);
            }
        }
    } else {
        ExtraTwins.Empty();
        Twins.Empty();
        for (i = 0; i < Particles.Num(); i++)
            Particles(i).Flags &= ~FESBParticle::TWIN;
    }
}

// UESoftBody::UESoftBody: a body that Serialize fills.
UESoftBody::UESoftBody()
{
    WindPhaseU = appFrand() * 256.f;
    WindPhaseV = appFrand() * 256.f;
    DeltaTime = 0.03333f;
    OldDeltaTime = 0.03333f;
    LastRenderTime = -10.f;
    HitDamping = 1.f;
}

// UESoftBody::BuildRenderData: a plain body has nothing to draw. The name is invented.
void UESoftBody::BuildRenderData()
{
}

// UESoftBody::BulletHit: empty here.
void UESoftBody::BulletHit(const FVector &)
{
}

// UESoftBody::VirtualSlot61: empty here.
void UESoftBody::VirtualSlot61(INT, INT, INT, INT)
{
}

// UESoftBody::UESoftBody: a new body for an actor.
UESoftBody::UESoftBody(AActor *InOwner)
{
    Version = GSoftBodyVersion;
    NumIterations = 1;
    NumNormalizeIterations = 1;
    WindPhaseU = appFrand() * 256.f;
    WindPhaseV = appFrand() * 256.f;
    DeltaTime = 0.03333f;
    OldDeltaTime = 0.03333f;
    Owner = (AESoftBodyActor *)InOwner;
    LastRenderTime = -10.f;
    OldOwnerRotation = InOwner->Rotation;
    OldOwnerLocation = InOwner->Location;
    HitDamping = 1.f;
    SelectedIndex = -1;
    SelectedKind = COLLISION_None;
}

// UESoftBody::AddParticle: a particle that starts at rest. The name is that of the Versus sources and invented.
void UESoftBody::AddParticle(DWORD Flags, const FVector &Location, FLOAT U, FLOAT V, UBOOL bAllowDuplicate)
{
    if (bAllowDuplicate)
        Particles.AddItem(FESBParticle(Flags, Location, U, V));
    else
        Particles.AddUniqueItem(FESBParticle(Flags, Location, U, V));
}

// UESoftBody::AddLink: joins two particles unless both are fixed. The name is that of the Versus sources and
// invented.
void UESoftBody::AddLink(INT A, INT B, FLOAT Length)
{
    if (A >= 0 && A < Particles.Num() && B >= 0 && B < Particles.Num()
        && (!Particles(A).IsFixed() || !Particles(B).IsFixed()))
        Links.AddUniqueItem(FESBLink(A, B, Length));
}

// UESoftBody::Serialize: the settings and the particles, and what older versions of the format left out.
void UESoftBody::Serialize(FArchive &Ar)
{
    INT i;
    if (GIsEditor && Ar.IsSaving()) {
        InitFromOwner();
        for (i = Attachments.Num() - 1; i >= 0; i--)
            if (!Attachments(i).AttachedActor)
                Attachments.Remove(i);
    }
    UPrimitive::Serialize(Ar);
    Ar << NumIterations;
    Ar << NumNormalizeIterations;
    Ar << *(UObject **)&Owner << Version << Particles << Links << CollisionPlanes << Attachments;
    Ar << Gravity;
    Ar << WindMin;
    Ar << WindMax;
    Ar << WindUScale;
    Ar << WindVScale;
    Ar << WindUPan;
    Ar << WindVPan;
    Ar << bCollideActors;
    Ar << bPillsTest;
    Ar << WindPhaseU;
    Ar << WindPhaseV;
    Ar << Friction;
    Ar << CollisionBoxes << CollisionSpheres << Bounds << bAttachPreferX << bAttachFlipZ;
    Ar << CollRepulse;
    Ar << CollSubDiv;
    Ar << OldOwnerRotation;
    Ar << OldOwnerLocation;
    Ar << DragForce;
    Ar << HitDamping;
    if (Version > 11)
        Ar << bGravityInWorld;
    if (Version > 12)
        Ar << ExtraTwins;
    if (Version > 13)
        Ar << Twins;
    SerializeStreams(Ar);
    if (Ar.IsLoading()) {
        Version = GSoftBodyVersion;
        NumIterations = Min(NumIterations, 3);
        NumNormalizeIterations = Min(NumNormalizeIterations, 6);
        for (i = 0; i < Particles.Num(); i++)
            Particles(i).Flags &= ~FESBParticle::TWIN;
        for (i = 0; i < Twins.Num(); i++) {
            Particles(Twins(i).v1).Flags |= FESBParticle::TWIN;
            Particles(Twins(i).v2).Flags |= FESBParticle::TWIN;
        }
        for (i = 0; i < ExtraTwins.Num(); i++) {
            Particles(ExtraTwins(i).v1).Flags |= FESBParticle::TWIN;
            Particles(ExtraTwins(i).v2).Flags |= FESBParticle::TWIN;
        }
    }
}
