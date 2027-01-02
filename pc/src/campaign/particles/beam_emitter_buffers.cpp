// beam_emitter_buffers.cpp -- the vertices and triangles that show the beams of an emitter
#include "particle_buffers.h"
#include "particle_emitter.h"

// FBeamIndexBuffer::GetSize
INT FBeamIndexBuffer::GetSize()
{
    return Emitter->IndicesPerParticle * NumParticles * sizeof(_WORD);
}

// FBeamIndexBuffer::GetContents: two triangles between each two neighbouring points of each sheet of each visible beam.
void FBeamIndexBuffer::GetContents(void *Dest)
{
    _WORD *&Index = (_WORD *&)Dest;
    INT NumVisible = 0;
    INT NumPoints = Emitter->HighFrequencyPoints;
    INT VerticesPerParticle = Emitter->VerticesPerParticle;
    for (INT i = 0; i < Emitter->ActiveParticles; i++) {
        if (Emitter->Particles(i).Flags & PARTICLE_Active) {
            for (INT Sheet = 0; Sheet < Emitter->SheetsUsed; Sheet++) {
                for (INT Segment = 0; Segment < NumPoints - 1; Segment++) {
                    *Index++ = NumVisible * VerticesPerParticle + (Sheet * NumPoints + Segment) * 2;
                    *Index++ = NumVisible * VerticesPerParticle + (Sheet * NumPoints + Segment) * 2 + 1;
                    *Index++ = NumVisible * VerticesPerParticle + (Sheet * NumPoints + Segment) * 2 + 2;
                    *Index++ = NumVisible * VerticesPerParticle + (Sheet * NumPoints + Segment) * 2 + 1;
                    *Index++ = NumVisible * VerticesPerParticle + (Sheet * NumPoints + Segment) * 2 + 3;
                    *Index++ = NumVisible * VerticesPerParticle + (Sheet * NumPoints + Segment) * 2 + 2;
                }
            }
            NumVisible++;
        }
    }
}

// FVector::RotateAngleAxis: turns the vector around Axis, which must be one unit long.
FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
{
    FLOAT S = GMath.SinTab(Angle);
    FLOAT C = GMath.CosTab(Angle);

    FLOAT XX = Axis.X * Axis.X;
    FLOAT YY = Axis.Y * Axis.Y;
    FLOAT ZZ = Axis.Z * Axis.Z;

    FLOAT XY = Axis.X * Axis.Y;
    FLOAT YZ = Axis.Y * Axis.Z;
    FLOAT ZX = Axis.Z * Axis.X;

    FLOAT XS = Axis.X * S;
    FLOAT YS = Axis.Y * S;
    FLOAT ZS = Axis.Z * S;

    FLOAT OMC = 1.f - C;

    return FVector((OMC * XX + C) * X + (OMC * XY - ZS) * Y + (OMC * ZX + YS) * Z,
                   (OMC * XY + ZS) * X + (OMC * YY + C) * Y + (OMC * YZ - XS) * Z,
                   (OMC * ZX - YS) * X + (OMC * YZ + XS) * Y + (OMC * ZZ + C) * Z);
}

// FBeamVertexStream::GetSize
INT FBeamVertexStream::GetSize()
{
    return Emitter->VerticesPerParticle * NumParticles * sizeof(FParticleVertex);
}
