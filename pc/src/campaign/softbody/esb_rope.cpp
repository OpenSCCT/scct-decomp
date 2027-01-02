// esb_rope.cpp -- UESBRope, a rope made of particles
#include "esb_bodies.h"

// UESBRope::Render: the base first, then the vertices of the body itself.
void UESBRope::Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode, void *unk1, FDynamicLightLink *Lights,
                      void *unk2, FRenderInterface *RI, INT Option)
{
    RI->SetTransform(0, LocalToWorld, 1.f, 1.f);
    UESoftBody::Render(Actor, SceneNode, unk1, Lights, unk2, RI, Option);
    RenderStreams(VertexStream, IndexBuffer, Actor, LocalToWorld, SceneNode, unk1, Lights, unk2, RI, Owner->Texture,
                  Option);
}

// UESBRope::Update
void UESBRope::Update()
{
    UESoftBody::Update();
    BuildRenderData();
}

// UESBRope::BulletHit: both ends of the link that was hit take the blow.
void UESBRope::BulletHit(const FVector &Momentum)
{
    if (HitParticles[0] != INDEX_NONE && HitParticles[1] != INDEX_NONE) {
        FVector Impulse = WorldToLocal.TransformNormal(Momentum * HitDamping);
        Impulse.SetSize(500.f);
        AddImpulse(HitParticles[0], Impulse);
        AddImpulse(HitParticles[1], Impulse);
        HitParticles[0] = INDEX_NONE;
        HitParticles[1] = INDEX_NONE;
    }
}

// UESBRope::LineCheck: the line hits a link that it passes closer than the radius of the actor.
UBOOL UESBRope::LineCheck(FCheckResult &Result, AActor *, FVector End, FVector Start, FVector Extent, DWORD)
{
    FVector LocalStart = WorldToLocal.TransformFVector(Start);
    FVector LocalEnd = WorldToLocal.TransformFVector(End);
    FVector Direction = LocalEnd - LocalStart;
    FVector OneOverDirection(1.f / Direction.X, 1.f / Direction.Y, 1.f / Direction.Z);
    FLOAT Radius = Owner->CollisionRadius + Extent.X;
    if (FLineBoxIntersection(BoundingBox, LocalStart, LocalEnd, Direction, OneOverDirection)) {
        for (INT i = 0; i < Links.Num(); i++) {
            const FESBLink &Link = Links(i);
            if (SegmentSegmentDist(LocalStart, LocalEnd, Particles(Link.A).Location, Particles(Link.B).Location)
                < Radius) {
                Result.Actor = Owner;
                FVector Middle = (Particles(Link.A).Location + Particles(Link.B).Location) * 0.5f;
                Result.Location = LocalToWorld.TransformFVector(Middle);
                Result.Normal = LocalToWorld.TransformNormal(-Direction.SafeNormal());
                Result.Primitive = this;
                Result.Time = Clamp((Middle - LocalStart).Size() / Direction.Size(), 0.f, 1.f);
                Result.Material = Owner->Texture;
                HitParticles[0] = Link.A;
                HitParticles[1] = Link.B;
                return 0;
            }
        }
    }
    return 1;
}

// UESBRope::SerializeStreams
void UESBRope::SerializeStreams(FArchive &Ar)
{
    UESoftBody::SerializeStreams(Ar);
    if (!Ar.IsSaving() && !Ar.IsLoading())
        Ar << VertexStream << IndexBuffer;
    if (Version > 14) {
        Ar << NumSides;
        Ar << RingSize;
        Ar << StepU;
        Ar << StepAngle;
    }
}

// UESBRope::UESBRope
UESBRope::UESBRope(AActor *InOwner, INT InNumSides) : UESoftBody(InOwner)
{
    NumIterations = 1;
    NumNormalizeIterations = 8;
    HitParticles[0] = INDEX_NONE;
    HitParticles[1] = INDEX_NONE;
    NumSides = InNumSides;
    RingSize = InNumSides + 1;
    StepU = 1.f / InNumSides;
    StepAngle = 6.28318530717958647692 / InNumSides;
}
