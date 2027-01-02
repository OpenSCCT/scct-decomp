// esb_strip_door.cpp -- UESBStripDoor, a door of strips that hang side by side
#include "../game/objects/sb_patch_actor.h"
#include "esb_bodies.h"

// UESBStripDoor::LineCheck: each strip is one ring of particles, down its left side and back up its right side. Every
// quad between the two sides is tested as two triangles.
UBOOL UESBStripDoor::LineCheck(FCheckResult &Result, AActor *, FVector End, FVector Start, FVector, DWORD)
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
        INT RingSize = nbV * 2 + 2;
        for (INT i = 0; i < nbU; i++) {
            INT First = i * RingSize;
            for (INT j = 0; j < nbV; j++) {
                INT Left = First + j;
                INT Across = nbV * 2 + 1 - j * 2;
                const FVector &A = Particles(Left).Location;
                const FVector &B = Particles(Left + 1).Location;
                const FVector &D = Particles(Left + Across - 1).Location;
                const FVector &C = Particles(Left + Across).Location;
                FVector Normal0 = ((D - A) ^ (B - A)).SafeNormal();
                FVector Normal1 = ((B - D) ^ (D - C)).SafeNormal();
                if (RayTriangleIntersect(LocalStart, LineNormal, A, B, C, Normal0, Time, U, V)
                    || RayTriangleIntersect(LocalStart, LineNormal, D, C, B, Normal1, Time, U, V)) {
                    if (Time < Length) {
                        Result.Actor = Owner;
                        Result.Location = LocalToWorld.TransformFVector(LocalStart + LineNormal * Time);
                        Result.Normal = LocalToWorld.TransformNormal(-LineNormal);
                        Result.Primitive = this;
                        Result.Time = Clamp(Time / Length, 0.f, 1.f);
                        Result.Material = Owner->Texture;
                        HitParticles[0] = Left;
                        HitParticles[1] = Left + 1;
                        HitParticles[2] = Left + Across - 1;
                        HitParticles[3] = Left + Across;
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

// UESBStripDoor::UESBStripDoor
UESBStripDoor::UESBStripDoor(AActor *InOwner) : UESBPatch(InOwner)
{
}
