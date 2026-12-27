// beam_emitter.cpp -- preparing and scaling an emitter of beams
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "beam_emitter_types.h"
#include "emitter.h"
#include "../math/core_math.h"
#include "beam_emitter_render_types.h"
#include <math.h>
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<class AActor *> Actors;
};

// UBeamEmitter::Initialize
void UBeamEmitter::Initialize(INT InMaxParticles)
{
    UParticleEmitter::Initialize(InMaxParticles);
    if (RotatingSheets)
        SheetsUsed = RotatingSheets;
    else
        SheetsUsed = 1;
    VerticesPerParticle = HighFrequencyPoints * SheetsUsed * 2;
    IndicesPerParticle = (HighFrequencyPoints - 1) * SheetsUsed * 6;
    PrimitivesPerParticle = (HighFrequencyPoints - 1) * SheetsUsed * 2;
    HFPoints.Add(HighFrequencyPoints * InMaxParticles);
    LFPoints.Add(LowFrequencyPoints * InMaxParticles);
    UpdateActorHitList();
}

// UBeamEmitter::UpdateActorHitList
void UBeamEmitter::UpdateActorHitList()
{
    if (!Owner)
        return;
    HitActors.Empty();
    HitActors.Add(BeamEndPoints.Num());
    ULevel *Level = Owner->XLevel;
    for (INT i = 0; i < BeamEndPoints.Num(); i++) {
        HitActors(i) = 0;
        for (INT j = 0; j < Level->Actors.Num(); j++) {
            if (Level->Actors(j) && Level->Actors(j)->Tag == BeamEndPoints(i).ActorTag) {
                HitActors(i) = Level->Actors(j);
                break;
            }
        }
    }
}

// UBeamEmitter::VirtualSlot25
// Scales every length of the emitter.
void UBeamEmitter::VirtualSlot25(FLOAT Scale)
{
    UParticleEmitter::VirtualSlot25(Scale);
    for (INT i = 0; i < BeamEndPoints.Num(); i++)
        BeamEndPoints(i).Offset *= Scale;
    BeamDistanceRange *= Scale;
    LowFrequencyNoiseRange *= Scale;
    HighFrequencyNoiseRange *= Scale;
}

// The slot of the parent's CleanUp.
class UMeshEmitter
{
public:
    virtual void VSlot0();
    void Slot23_9f9030();
    char unk_4[0x4c8];
};

// guess: UBeamEmitter.
class UnnamedEmitter_b0900 : public UMeshEmitter
{
public:
    TArray<INT> ArrayA; // 0x4cc
    TArray<INT> ArrayB; // 0x4d8
    void Slot23_b0900();
};

void UnnamedEmitter_b0900::Slot23_b0900()
{
    ArrayA.Empty();
    ArrayB.Empty();
    UMeshEmitter::Slot23_9f9030();
}

enum EParticleCoordinateSystem {
    PTCS_Independent,
    PTCS_Relative
};

// Integers take the second value when both are equal; the template takes the first.
inline INT Min(INT A, INT B) { return A < B ? A : B; }

// UBeamEmitter::UpdateParticles
INT UBeamEmitter::UpdateParticles(FLOAT DeltaTime)
{
    BeamValueSum = 0.0f;
    for (INT i = 0; i < BeamEndPoints.Num(); i++)
        BeamValueSum += BeamEndPoints(i).Weight;

    if (HitActors.Num() != BeamEndPoints.Num())
        UpdateActorHitList();
    if (Owner) {
        if (BranchEmitter >= 0)
            BranchEmitter = Min(BranchEmitter, Owner->Emitters.Num() - 1);

        INT Count = UParticleEmitter::UpdateParticles(DeltaTime);
        TimeSinceLastDynamicNoise += DeltaTime;

        BoundingBox.Init();
        for (INT i = 0; i < ActiveParticles; i++) {
            if (Particles(i).Flags & 1) {
                if (CoordinateSystem == PTCS_Relative) {
                    FVector Point = HFPoints(i * HighFrequencyPoints).Location + Owner->Location;
                    BoundingBox += Point;
                    Point = HFPoints((i + 1) * HighFrequencyPoints - 1).Location + Owner->Location;
                    BoundingBox += Point;
                } else {
                    BoundingBox += HFPoints(i * HighFrequencyPoints).Location;
                    BoundingBox += HFPoints((i + 1) * HighFrequencyPoints - 1).Location;
                }
            }
        }

        if (!BoundingBox.IsValid())
            return Count;

        FLOAT Size = HighFrequencyNoiseRange.GetMaxSize();
        Size += LowFrequencyNoiseRange.GetMaxSize();
        Size *= StartSizeRange.X.GetMax() * MaxSizeScale;
        BoundingBox = BoundingBox.ExpandBy(Size);
        if (CoordinateSystem == PTCS_Relative)
            BoundingBox = BoundingBox.TransformBy(FTranslationMatrix(-Owner->Location) *
                                                  FRotationMatrix(Owner->Rotation) *
                                                  FTranslationMatrix(Owner->Location));
        return Count;
    }
    return 0;
}

#define SMALL_NUMBER (1.e-8f)

extern "C" __declspec(dllimport) int __cdecl rand(void);
inline FLOAT appFrand() { return rand() / 32768.0f; }
inline FLOAT appFmod(FLOAT A, FLOAT B) { return (FLOAT)fmod(A, B); }

inline FLOAT FRange::GetRand() const { return Max + (Min - Max) * appFrand(); }

inline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= SMALL_NUMBER) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// UBeamEmitter::RenderParticles
INT UBeamEmitter::RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                  void *Lights, FRenderInterface *RI)
{
    Inactive = 0;
    if (!Texture)
        return 0;

    FVector CameraPosition = SceneNode->ViewOrigin;
    if (CoordinateSystem == 1) {
        FCoords Coords = GMath.UnitCoords / Owner->Rotation + Owner->Location;
        CameraPosition = CameraPosition.TransformPointBy(Coords);
    }

    UnnamedClass_b29a0 VertexStream;
    FRawIndexBuffer IndexBuffer;
    VertexStream.Vertices.Add(VerticesPerParticle * MaxParticles);
    IndexBuffer.Indices.Add(IndicesPerParticle * MaxParticles);
    FBeamVertex *Vertex = &VertexStream.Vertices(0);
    _WORD *Index = &IndexBuffer.Indices(0);

    INT RenderedParticles = 0;
    for (INT i = 0; i < ActiveParticles; i++) {
        FParticle &Particle = Particles(i);
        if (!(Particle.Flags & 1))
            continue;

        FColor Color = Particle.Color;
        INT NoiseUpdates = 1;
        FLOAT TimeBetweenNoise = DynamicTimeBetweenNoiseRange.GetRand();
        if (TimeBetweenNoise != 0.0f) {
            NoiseUpdates = (INT)(TimeSinceLastDynamicNoise / TimeBetweenNoise);
            TimeSinceLastDynamicNoise = appFmod(TimeSinceLastDynamicNoise, TimeBetweenNoise);
        }

        for (INT Sheet = 0; Sheet < SheetsUsed; Sheet++) {
            FParticleBeamData *Point = &HFPoints(i * HighFrequencyPoints);
            FVector PreviousLocation = Point[0].Location * 2.0f - Point[1].Location;
            for (INT j = 0; j < HighFrequencyPoints; j++) {
                // The range holds its upper bound first (FRange), so a point is moved only when
                // the script gives the bounds the other way round.
                if (NoiseUpdates && j > DynamicHFNoisePointsRange.Min
                    && j < DynamicHFNoisePointsRange.Max)
                    Point->Location += NoiseUpdates * DynamicHFNoiseRange.GetRand();

                FVector Direction;
                FVector Right;
                Direction = Point->Location - PreviousLocation;
                Right = Direction ^ (PreviousLocation - CameraPosition);
                Right.Normalize();
                if (Sheet) {
                    Direction.Normalize();
                    Right = Right.RotateAngleAxis(0x8000 / SheetsUsed * Sheet, Direction);
                }
                Right *= Particle.Size.X;

                Vertex->Position = Point->Location + Right;
                Vertex->Diffuse = Color;
                Vertex->U = Point->T * BeamTextureUScale;
                Vertex->V = 0.0f;
                Vertex++;

                Vertex->Position = Point->Location - Right;
                Vertex->Diffuse = Color;
                Vertex->U = Point->T * BeamTextureUScale;
                Vertex->V = BeamTextureVScale;
                Vertex++;

                PreviousLocation = Point->Location;
                Point++;
            }

            for (INT Segment = 0; Segment < HighFrequencyPoints - 1; Segment++) {
                *Index++ = RenderedParticles * VerticesPerParticle
                           + (Sheet * HighFrequencyPoints + Segment) * 2;
                *Index++ = RenderedParticles * VerticesPerParticle
                           + (Sheet * HighFrequencyPoints + Segment) * 2 + 1;
                *Index++ = RenderedParticles * VerticesPerParticle
                           + (Sheet * HighFrequencyPoints + Segment) * 2 + 2;
                *Index++ = RenderedParticles * VerticesPerParticle
                           + (Sheet * HighFrequencyPoints + Segment) * 2 + 1;
                *Index++ = RenderedParticles * VerticesPerParticle
                           + (Sheet * HighFrequencyPoints + Segment) * 2 + 3;
                *Index++ = RenderedParticles * VerticesPerParticle
                           + (Sheet * HighFrequencyPoints + Segment) * 2 + 2;
            }
        }
        RenderedParticles++;
    }

    if (CoordinateSystem == 1)
        RI->SetTransform(0, Owner->ParticleToWorld());
    else
        RI->SetTransform(0, GIdentityMatrix);

    if (RenderedParticles > 0) {
        Owner->ParticleMaterial->ParticleBlending = DrawStyle;
        Owner->ParticleMaterial->BitmapMaterial = Texture;
        Owner->ParticleMaterial->BlendBetweenSubdivisions =
            BlendBetweenSubdivisions && !UseRandomSubdivision;
        Owner->ParticleMaterial->RenderTwoSided = 1;
        Owner->ParticleMaterial->UseTFactor = 0;
        Owner->ParticleMaterial->AlphaTest = AlphaTest;
        Owner->ParticleMaterial->AlphaRef = AlphaRef;
        Owner->ParticleMaterial->AcceptsProjectors = AcceptsProjectors;
        Owner->ParticleMaterial->ZTest = ZTest;
        Owner->ParticleMaterial->ZWrite = ZWrite;
        Owner->ParticleMaterial->Wireframe = 0;

        RI->EnableLighting(0, 1, 0, 0, FSphere(GMath_Zero, 0));
        RI->SetMaterial(Owner->ParticleMaterial, 0);
        INT BaseVertexIndex = RI->SetDynamicStream(0, &VertexStream);
        INT FirstIndex = RI->SetDynamicIndexBuffer(&IndexBuffer, BaseVertexIndex);
        for (INT Sheet = 0; Sheet < SheetsUsed; Sheet++)
            RI->DrawPrimitive(0,
                              FirstIndex
                                  + IndicesPerParticle * RenderedParticles / SheetsUsed * Sheet,
                              PrimitivesPerParticle * RenderedParticles / SheetsUsed, 0,
                              VerticesPerParticle * RenderedParticles - 1);
    }
    return RenderedParticles;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

INT Driver_UpdateParticles(UBeamEmitter *Emitter, FLOAT DeltaTime)
{
    Escape((void *)&GMath_UnitX);
    Escape((void *)&GMath_Zero);
    return Emitter->UBeamEmitter::UpdateParticles(DeltaTime);
}

void Driver_RenderParticles(const FVector *V, const FRotator *R)
{
    Escape(&GMath);
    Escape((void *)&GMath_Zero);
    Escape(&GIdentityMatrix);
    FMatrix Result = FTranslationMatrix(V[0]) * FRotationMatrix(R[0]) * FTranslationMatrix(V[1]);
    Escape(&Result);
    FVector Rotated = V[2].RotateAngleAxis(R->Pitch, V[3]);
    Escape(&Rotated);
}
INT (UBeamEmitter::*GDriverRender)(FDynamicActor *, FLevelSceneNode *, void *,
                                   FRenderInterface *) = &UBeamEmitter::RenderParticles;
