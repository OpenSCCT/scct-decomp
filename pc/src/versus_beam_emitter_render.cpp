// versus_beam_emitter_render.cpp -- drawing the live beams of a beam emitter
#include "versus_beam_emitter_render_types.h"

#include <math.h>

#define SMALL_NUMBER (1.e-8f)

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern const FLOAT InvRandMax;    // 1 / 32768, kept in a variable; name invented
inline FLOAT appFrand() { return rand() * InvRandMax; }
inline FLOAT appFmod(FLOAT A, FLOAT B) { return (FLOAT)fmod(A, B); }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

inline FLOAT FRange::GetRand() const { return Min + (Max - Min) * appFrand(); }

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
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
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
                if (NoiseUpdates && j > DynamicHFNoisePointsRange.Max
                    && j < DynamicHFNoisePointsRange.Min)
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

        RI->EnableLighting(0, 1, 0, 0, FSphere(*GMath_Zero, 0));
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_RenderParticles(const FVector *V, const FRotator *R)
{
    Escape(&GMath);
    Escape(&GMath_Zero);
    Escape(&GIdentityMatrix);
    FMatrix Result = FTranslationMatrix(V[0]) * FRotationMatrix(R[0]) * FTranslationMatrix(V[1]);
    Escape(&Result);
    FVector Rotated = V[2].RotateAngleAxis(R->Pitch, V[3]);
    Escape(&Rotated);
}
INT (UBeamEmitter::*GDriverRender)(FDynamicActor *, FLevelSceneNode *, void *,
                                   FRenderInterface *) = &UBeamEmitter::RenderParticles;
