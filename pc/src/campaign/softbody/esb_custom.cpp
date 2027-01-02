// esb_custom.cpp -- UESBCustom, a soft body with the shape of a brush
#include "esb_bodies.h"

// UESBCustom::Render: the base first, then the vertices of the body itself.
void UESBCustom::Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode, void *unk1, FDynamicLightLink *Lights,
                      void *unk2, FRenderInterface *RI, INT Option)
{
    RI->SetTransform(0, LocalToWorld, 1.f, 1.f);
    UESoftBody::Render(Actor, SceneNode, unk1, Lights, unk2, RI, Option);
    RenderStreams(VertexStream, IndexBuffer, Actor, LocalToWorld, SceneNode, unk1, Lights, unk2, RI, Owner->Texture,
                  Option);
}

// UESBCustom::Update
void UESBCustom::Update()
{
    UESoftBody::Update();
    BuildRenderData();
}

// 0x371210
FArchive &operator<<(FArchive &Ar, FESBTriangle &T)
{
    Ar << T.Corners[0] << T.Corners[1] << T.Corners[2];
    if (Ar.GetPackageVer() > 0x1c)
        Ar << T.Normal;
    if (Ar.GetPackageVer() > 0x1d)
        Ar << T.Edges[0] << T.Edges[1] << T.Edges[2];
    return Ar;
}

// 0x3712b0
FArchive &operator<<(FArchive &Ar, FESBEdge &E)
{
    Ar << E.A << E.B;
    if (Ar.GetPackageVer() > 0x1d)
        Ar << E.unk_8 << E.unk_14 << E.unk_38 << E.unk_3c;
    return Ar;
}

// 0x371360
FArchive &operator<<(FArchive &Ar, FESBCorner &C)
{
    Ar << C.Particle;
    if (Ar.GetPackageVer() > 0x1d)
        Ar << C.Normal;
    return Ar;
}

// UESBCustom::BulletHit: the three corners of the triangle that was hit take the blow.
void UESBCustom::BulletHit(const FVector &Momentum)
{
    if (HitTriangle > INDEX_NONE && HitTriangle < Triangles.Num()) {
        FVector Impulse = WorldToLocal.TransformNormal(Momentum * HitDamping);
        Impulse.SetSize(500.f);
        AddImpulse(Corners(Triangles(HitTriangle).Corners[0]).Particle, Impulse);
        AddImpulse(Corners(Triangles(HitTriangle).Corners[1]).Particle, Impulse);
        AddImpulse(Corners(Triangles(HitTriangle).Corners[2]).Particle, Impulse);
    }
}

// UESBCustom::LineCheck
UBOOL UESBCustom::LineCheck(FCheckResult &Result, AActor *, FVector End, FVector Start, FVector, DWORD)
{
    FVector LocalStart = WorldToLocal.TransformFVector(Start);
    FVector LocalEnd = WorldToLocal.TransformFVector(End);
    FVector Direction = LocalEnd - LocalStart;
    FLOAT Length = Direction.Size();
    FVector LineNormal = Direction.SafeNormal();
    FVector OneOverDirection(1.f / Direction.X, 1.f / Direction.Y, 1.f / Direction.Z);
    if (FLineBoxIntersection(BoundingBox, LocalStart, LocalEnd, Direction, OneOverDirection)) {
        FLOAT Time = 0.f;
        FLOAT U = 0.f;
        FLOAT V = 0.f;
        UpdateNormals();
        for (INT i = 0; i < Triangles.Num(); i++) {
            const FESBTriangle &Triangle = Triangles(i);
            const FVector &A = Particles(Corners(Triangle.Corners[0]).Particle).Location;
            const FVector &B = Particles(Corners(Triangle.Corners[1]).Particle).Location;
            const FVector &C = Particles(Corners(Triangle.Corners[2]).Particle).Location;
            FVector Normal = Triangle.Normal.SafeNormal();
            if (RayTriangleIntersect(LocalStart, LineNormal, A, C, B, Normal, Time, U, V)
                && Time < Length) {
                Result.Actor = Owner;
                Result.Location = LocalToWorld.TransformFVector(LocalStart + LineNormal * Time);
                Result.Normal = LocalToWorld.TransformNormal(-LineNormal);
                Result.Primitive = this;
                Result.Time = Clamp(Time / Length, 0.f, 1.f);
                Result.Material = Owner->Texture;
                HitTriangle = i;
                return 0;
            }
        }
    }
    return 1;
}

// UESBCustom::SetSubDivision: the body forgets its vertices, which are then made anew.
void UESBCustom::SetSubDivision(INT NewSubDivision)
{
    SubDivision = NewSubDivision;
    IndexBuffer.Indices.Empty();
    VertexStream.Vertices.Empty();
}

// UESBCustom::SerializeStreams
void UESBCustom::SerializeStreams(FArchive &Ar)
{
    UESoftBody::SerializeStreams(Ar);
    if (!Ar.IsSaving() && !Ar.IsLoading())
        Ar << VertexStream << IndexBuffer;
    Ar << Triangles << Corners;
    if (Ar.GetPackageVer() > 0x1b)
        Ar << unk_264;
    if (Ar.GetPackageVer() > 0x1c)
        Ar.Serialize(&LastNormalsTime, sizeof(LastNormalsTime));
    if (Ar.GetPackageVer() > 0x1d)
        Ar << Edges << unk_27c << SubDivision;
}

// UESBCustom::UESBCustom
UESBCustom::UESBCustom(AActor *InOwner) : UESoftBody(InOwner)
{
    NumIterations = 3;
    NumNormalizeIterations = 2;
    HitTriangle = INDEX_NONE;
}
