// esb_patch.cpp -- UESBPatch, cloth made of a grid of particles
#include "../game/objects/sb_patch_actor.h"
#include "esb_bodies.h"

// UESBPatch::Render: the base first, then the vertices of the body itself.
void UESBPatch::Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode, void *unk1, FDynamicLightLink *Lights,
                      void *unk2, FRenderInterface *RI, INT Option)
{
    RI->SetTransform(0, LocalToWorld, 1.f, 1.f);
    UESoftBody::Render(Actor, SceneNode, unk1, Lights, unk2, RI, Option);
    RenderStreams(VertexStream, IndexBuffer, Actor, LocalToWorld, SceneNode, unk1, Lights, unk2, RI, Owner->Texture,
                  Option);
}

// UESBPatch::Update
void UESBPatch::Update()
{
    UESoftBody::Update();
    BuildRenderData();
}

// UESBPatch::BulletHit: the corners of the quad that was hit take the blow.
void UESBPatch::BulletHit(const FVector &Momentum)
{
    FVector Impulse = WorldToLocal.TransformNormal(Momentum * HitDamping);
    Impulse.SetSize(500.f);
    for (INT i = 0; i < 4; i++) {
        if (HitParticles[i] != INDEX_NONE) {
            AddImpulse(HitParticles[i], Impulse);
            HitParticles[i] = INDEX_NONE;
        }
    }
}

// UESBPatch::LineCheck: the patch is a grid of nbU by nbV quads. Each quad is tested as two triangles.
UBOOL UESBPatch::LineCheck(FCheckResult &Result, AActor *, FVector End, FVector Start, FVector, DWORD)
{
    AESBPatchActor *Actor = (AESBPatchActor *)Owner;
    FVector LocalStart = WorldToLocal.TransformFVector(Start);
    FVector LocalEnd = WorldToLocal.TransformFVector(End);
    FVector Direction = LocalEnd - LocalStart;
    FLOAT Length = Direction.Size();
    FVector LineNormal = Direction.SafeNormal();
    FVector OneOverDirection(1.f / Direction.X, 1.f / Direction.Y, 1.f / Direction.Z);
    if (FLineBoxIntersection(BoundingBox, LocalStart, LocalEnd, Direction, OneOverDirection)) {
        INT nbU = Actor->nbU;
        INT nbV = Actor->nbV;
        FLOAT Time = 0.f;
        FLOAT U = 0.f;
        FLOAT V = 0.f;
        for (INT x = 0; x < nbU; x++) {
            for (INT y = 0; y < nbV; y++) {
                INT Index = y * (nbU + 1) + x;
                const FVector &A = Particles(Index).Location;
                const FVector &B = Particles(Index + 1).Location;
                const FVector &C = Particles(Index + (nbU + 1)).Location;
                const FVector &D = Particles(Index + (nbU + 1) + 1).Location;
                FVector Normal0 = ((B - A) ^ (C - A)).SafeNormal();
                FVector Normal1 = ((C - D) ^ (B - D)).SafeNormal();
                if (RayTriangleIntersect(LocalStart, LineNormal, A, C, B, Normal0, Time, U, V)
                    || RayTriangleIntersect(LocalStart, LineNormal, D, B, C, Normal1, Time, U, V)) {
                    if (Time < Length) {
                        Result.Actor = Owner;
                        Result.Location = LocalToWorld.TransformFVector(LocalStart + LineNormal * Time);
                        Result.Normal = LocalToWorld.TransformNormal(-LineNormal);
                        Result.Primitive = this;
                        Result.Time = Clamp(Time / Length, 0.f, 1.f);
                        Result.Material = Owner->Texture;
                        HitParticles[0] = Index;
                        HitParticles[1] = Index + 1;
                        HitParticles[2] = Index + (nbU + 1);
                        HitParticles[3] = Index + (nbU + 1) + 1;
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

// UESBPatch::UESBPatch
UESBPatch::UESBPatch(AActor *InOwner) : UESoftBody(InOwner)
{
    NumIterations = 3;
    NumNormalizeIterations = 2;
    for (INT i = 0; i < 4; i++)
        HitParticles[i] = INDEX_NONE;
}
