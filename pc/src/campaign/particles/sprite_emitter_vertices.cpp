// sprite_emitter_vertices.cpp -- the four corners of each particle of a sprite emitter
//
// The names come from the Versus sources and from the exported names of both programs, unless a
// comment says otherwise.
#include <math.h>
#include "../math/app_math.h"
#include "../math/app_round.h"
#include "../materials/shader_materials.h"
#include "../render/scene_node.h"
#include "particle_emitter.h"

// PackNormal: retail expands it at every use, so it is forced into its callers. The body is in
// particle_buffers.h.
__forceinline DWORD PackNormal(const FVector &Normal);
#include "particle_buffers.h"

#define FRAME_SCALE 2048.f              // the texture coordinates of the corners are whole numbers

// FVector::Normalize: makes the vector one unit long. It returns 0 and changes nothing when the
// vector is too short. Inline: the lit FillVertexBuffer is compiled with the body at hand. Retail
// keeps the copy at 0x2d230.
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1e-8) {
        FLOAT Scale = 1.0 / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// FVector::RotateAngleAxis: turns the vector around Axis, which must be one unit long.
// Inline here for the same reason. Retail keeps the copy at 0x1225f0.
inline FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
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

// VIEW: part of FVector, to be joined with math/core_math.h, whose OrthogonalAxis returns a
// reference
struct FAxisVector : public FVector {
    // FVector::OrthogonalAxis: an axis of the world that does not run along the vector
    FVector OrthogonalAxis() const                                          // 0x126a70
    {
        if (Abs(X) > 0.57f)
            return FVector(0.f, 1.f, 0.f);
        if (Abs(Y) > 0.57f)
            return FVector(0.f, 0.f, 1.f);
        return FVector(1.f, 0.f, 0.f);
    }
};

// USpriteEmitter::FillVertexBuffer: writes four corners for each live particle, turned to face the
// eye, along the way of the particle or to a fixed side.
template<class VertexType>
void USpriteEmitter::FillVertexBuffer(VertexType *Vertices, FLevelSceneNode *SceneNode,
                                      const FTexFlipParams *FlipParams)
{
    FVector PlaneNormal;
    FVector CameraPosition = SceneNode->ViewOrigin;
    FVector ScreenOrigin = SceneNode->Deproject(FPlane(0.f, 0.f, 0.f, 1.f));
    FVector ScreenUp = SceneNode->Deproject(FPlane(0.f, -1000.f, 0.f, 1.f)) - ScreenOrigin;
    FVector ScreenRight = SceneNode->Deproject(FPlane(1000.f, 0.f, 0.f, 1.f)) - ScreenOrigin;
    FVector ScreenNormal = ScreenRight ^ ScreenUp;

    if (CoordinateSystem == PTCS_Relative) {
        CameraPosition = CameraPosition.TransformPointBy(GMath.UnitCoords / Owner->Rotation /
                                                         Owner->Location);
        ScreenUp = ScreenUp.TransformVectorBy(GMath.UnitCoords / Owner->Rotation);
        ScreenRight = ScreenRight.TransformVectorBy(GMath.UnitCoords / Owner->Rotation);
        ScreenNormal = ScreenNormal.TransformVectorBy(GMath.UnitCoords / Owner->Rotation);
    }

    PlaneNormal = RealProjectionNormal;
    if (UseRotationFrom == PTRS_Actor && Owner)
        PlaneNormal = PlaneNormal.TransformVectorBy(GMath.UnitCoords * Owner->Rotation);

    ScreenUp.Normalize();
    ScreenRight.Normalize();
    ScreenNormal.Normalize();

    VertexType *Vertex = Vertices;
    for (INT i = 0; i < ActiveParticles; i++) {
        FParticle &Particle = Particles(i);
        if (!(Particle.Flags & PARTICLE_Active))
            continue;
        FColor Color = Particle.Color;
        FLOAT Time = Particle.Time;

        FVector Direction, Side;
        if (UseDirectionAs != PTDU_None) {
            if (UseDirectionAs == PTDU_Normal) {
                Direction = PlaneNormal;
            } else if (UseDirectionAs == PTDU_Forward) {
                Direction = Particle.Location - Particle.OldLocation;
                Direction.Normalize();
            } else {
                Direction = Particle.Location - Particle.OldLocation;
                Direction.Normalize();
                if (UseDirectionAs == PTDU_UpAndNormal ||
                    UseDirectionAs == PTDU_RightAndNormal) {
                    Side = Direction ^ RealProjectionNormal;
                } else {
                    Side = Direction ^ (Particle.Location - CameraPosition);
                    Side.Normalize();
                }
            }
        } else {
            Direction = GDefaultVector;
        }

        FVector Up, Right;
        FVector Axis = ScreenNormal;
        switch (UseDirectionAs) {
        case PTDU_None:
            Up = ScreenUp * Particle.Size.X;
            Right = ScreenRight * Particle.Size.X;
            break;
        case PTDU_Up:
        case PTDU_UpAndNormal:
            Up = Direction * Particle.Size.Y;
            Right = Side * Particle.Size.X;
            break;
        case PTDU_Right:
        case PTDU_RightAndNormal:
            Up = Side * Particle.Size.Y;
            Right = Direction * Particle.Size.X;
            break;
        case PTDU_Forward:
        case PTDU_Normal:
            Up = (Direction ^ ((const FAxisVector &)Direction).OrthogonalAxis()) *
                 Particle.Size.Y;
            Right = (Direction ^ Up).SafeNormal() * Particle.Size.X;
            Axis = Direction;
            break;
        default:
            Up = GDefaultVector;
            Right = GDefaultVector;
            break;
        }

        if (SpinParticles) {
            INT Angle;
            if (Particle.SpinsPerSecond.X < 0.f)
                Angle = 0xffff - (appRound(Particle.StartSpin.X -
                                           Time * Particle.SpinsPerSecond.X) & 0xffff);
            else
                Angle = appRound(Time * Particle.SpinsPerSecond.X + Particle.StartSpin.X) &
                        0xffff;
            Up = Up.RotateAngleAxis(Angle, Axis);
            Right = Right.RotateAngleAxis(Angle, Axis);
        }

        FLOAT OffsetU = 0.f, OffsetV = 0.f;
        FLOAT SizeU = 1.f, SizeV = 1.f;
        if (FlipParams && FlipParams->FramesU != 0.f && FlipParams->FramesV != 0.f) {
            SizeU = 1.f / FlipParams->FramesU;
            SizeV = 1.f / FlipParams->FramesV;
            if (!Particle.ComputeUVOffset) {
                OffsetU = Particle.OffsetU;
                OffsetV = Particle.OffsetV;
            } else {
                if (FlipParams->UseRandomFrame) {
                    Particle.OffsetU = floor(appFrandRaw() * FlipParams->FramesU) /
                                       FlipParams->FramesU;
                    Particle.OffsetV = floor(appFrandRaw() * FlipParams->FramesV) /
                                       FlipParams->FramesV;
                    OffsetU = Particle.OffsetU;
                    OffsetV = Particle.OffsetV;
                } else {
                    OffsetU = Particle.OffsetU = -FlipParams->CurrFrameU;
                    OffsetV = Particle.OffsetV = -FlipParams->CurrFrameV;
                }
                Particle.ComputeUVOffset = false;
            }
        }
        SizeU *= FRAME_SCALE;
        SizeV *= FRAME_SCALE;
        OffsetU *= FRAME_SCALE;
        OffsetV *= FRAME_SCALE;

        FVector Location = Particle.Location;
        FVector TangentX = Right.SafeNormal();
        FVector TangentY = -Up.SafeNormal();
        FVector Normal = TangentY ^ TangentX;

        Vertex->Position = Location - Up - Right;
        Vertex->Color = Color;
        Vertex->U = OffsetU;
        Vertex->V = SizeV + OffsetV;
        Vertex->SetBasis(Normal, TangentX, TangentY);
        Vertex++;

        Vertex->Position = Location - Up + Right;
        Vertex->Color = Color;
        Vertex->U = SizeU + OffsetU;
        Vertex->V = SizeV + OffsetV;
        Vertex->SetBasis(Normal, TangentX, TangentY);
        Vertex++;

        Vertex->Position = Location + Up - Right;
        Vertex->Color = Color;
        Vertex->U = OffsetU;
        Vertex->V = OffsetV;
        Vertex->SetBasis(Normal, TangentX, TangentY);
        Vertex++;

        Vertex->Position = Location + Up + Right;
        Vertex->Color = Color;
        Vertex->U = SizeU + OffsetU;
        Vertex->V = OffsetV;
        Vertex->SetBasis(Normal, TangentX, TangentY);
        Vertex++;
    }
}

// The original had the drawing of the sprites in this file. DrawSprites instantiates the two
// streams, and through them FillVertexBuffer at 0x125900 and 0x126bd0. With an explicit
// instantiation the compiler expands other calls.
#include "sprite_emitter_render.cpp"
