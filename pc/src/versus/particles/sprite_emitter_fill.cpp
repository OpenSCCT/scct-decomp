// sprite_emitter_fill.cpp -- the four corners of every live sprite particle

#include "sprite_emitter_fill.h"

// USpriteEmitter::FillVertexBuffer: writes four vertices for each live particle, turned to face the
// camera, the particle's motion or a fixed normal.
INT USpriteEmitter::FillVertexBuffer(FSpriteParticleVertex *Vertices, FSceneNode *SceneNode)
{
    FVector CameraPosition = SceneNode->ViewOrigin;
    FVector ScreenOrigin = SceneNode->Deproject(FPlane(0, 0, 0, 1));
    FVector ScreenUp = SceneNode->Deproject(FPlane(0, -1000, 0, 1)) - ScreenOrigin;
    FVector ScreenRight = SceneNode->Deproject(FPlane(1000, 0, 0, 1)) - ScreenOrigin;
    FVector ScreenNormal = ScreenRight ^ ScreenUp;

    if (CoordinateSystem == PTCS_Relative) {
        FCoords WorldToOwner = GMath.UnitCoords / Owner->Rotation;
        FCoords PointToOwner = WorldToOwner + Owner->Location;
        CameraPosition = CameraPosition.TransformPointBy(PointToOwner);
        ScreenUp = ScreenUp.TransformVectorBy(WorldToOwner);
        ScreenRight = ScreenRight.TransformVectorBy(WorldToOwner);
        ScreenNormal = ScreenNormal.TransformVectorBy(WorldToOwner);
    }

    FVector PlaneNormal = RealProjectionNormal;
    if (UseRotationFrom == PTRS_Actor && Owner) {
        FCoords OwnerToWorld = GMath.UnitCoords * Owner->Rotation;
        PlaneNormal = PlaneNormal.TransformVectorBy(OwnerToWorld);
    }

    ScreenUp.Normalize();
    ScreenRight.Normalize();
    ScreenNormal.Normalize();

    FSpriteParticleVertex *Vertex = Vertices;
    for (INT i = 0; i < ActiveParticles; i++) {
        FParticle &Particle = Particles(i);
        if (Particle.Flags & 1) {
            FColor Color = Particle.Color;
            FLOAT Time = Particle.Time;
            FLOAT RelativeTime = Particle.MaxLifetime != 0.f
                                     ? Clamp(Time / Particle.MaxLifetime, 0.f, 1.f) : 0.f;

            BYTE DirectionUsage = UseDirectionAs;
            FVector Direction, Side;
            if (DirectionUsage == PTDU_Normal) {
                Direction = PlaneNormal;
            } else if (DirectionUsage == PTDU_Forward) {
                Direction = Particle.Location - Particle.OldLocation;
                Direction.Normalize();
            } else {
                Direction = Particle.Location - Particle.OldLocation;
                Direction.Normalize();
                if (DirectionUsage == PTDU_UpAndNormal || DirectionUsage == PTDU_RightAndNormal) {
                    Side = Direction ^ RealProjectionNormal;
                } else {
                    Side = Direction ^ (Particle.Location - CameraPosition);
                    Side.Normalize();
                }
            }

            FVector Up, Right;
            FVector Axis = ScreenNormal;
            switch (DirectionUsage) {
            case PTDU_None:
                Up = ScreenUp * Particle.Size.X;
                Right = ScreenRight * Particle.Size.X;
                break;
            case PTDU_Scale:
                Up = ScreenUp * Particle.Size.Y;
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
                Up = (Direction ^ Direction.OrthogonalAxis()) * Particle.Size.Y;
                Right = (Direction ^ Up).SafeNormal() * Particle.Size.X;
                Axis = Direction;
                break;
            default:
                Up = GMath_Zero;
                Right = GMath_Zero;
                break;
            }

            if (SpinParticles) {
                INT Angle;
                if (Particle.SpinsPerSecond.X < 0.f)
                    Angle = 0xffff - (appRound(Particle.StartSpin.X
                                                     - Time * Particle.SpinsPerSecond.X) & 0xffff);
                else
                    Angle = appRound(Particle.StartSpin.X
                                           + Time * Particle.SpinsPerSecond.X) & 0xffff;
                Up = Up.RotateAngleAxis(Angle, Axis);
                Right = Right.RotateAngleAxis(Angle, Axis);
            }

            // The texture rectangle of the current subdivision and of the one it blends into.
            FLOAT LowU = 0.f, LowV = 0.f, NextLowU = 0.f, NextHighU = 1.f;
            FLOAT HighV = 1.f, NextLowV = 0.f, NextHighV = 1.f, HighU = 1.f;
            INT Subdivision = Particle.Subdivision;
            if (TextureUSubdivisions && TextureVSubdivisions) {
                FLOAT UStep = 1.f / TextureUSubdivisions;
                FLOAT VStep = 1.f / TextureVSubdivisions;
                if (Subdivision != -1) {
                    LowV = (Subdivision % TextureVSubdivisions) * VStep;
                    HighV = Min(VStep + LowV, 1.f);
                    LowU = (Subdivision / TextureVSubdivisions) * UStep;
                    HighU = Min(UStep + LowU, 1.f);
                } else if (Particle.MaxLifetime != 0.f) {
                    INT NumSubdivisions = TextureVSubdivisions * TextureUSubdivisions;
                    INT Index;
                    if (UseSubdivisionScale) {
                        for (Index = 0; Index < SubdivisionScale.Num(); Index++) {
                            if (RelativeTime <= SubdivisionScale(Index))
                                break;
                        }
                    } else if (SubdivisionEnd) {
                        NumSubdivisions = Max(1, SubdivisionEnd - SubdivisionStart);
                        Index = appFloor(NumSubdivisions * RelativeTime) + SubdivisionStart;
                    } else {
                        Index = appFloor(NumSubdivisions * RelativeTime);
                    }
                    Index = Clamp(Index, 0, TextureUSubdivisions * TextureVSubdivisions - 1);
                    LowV = (Index % TextureVSubdivisions) * VStep;
                    HighV = Min(VStep + LowV, 1.f);
                    LowU = (Index / TextureVSubdivisions) * UStep;
                    HighU = Min(UStep + LowU, 1.f);

                    if (BlendBetweenSubdivisions) {
                        Index++;
                        if (Index != NumSubdivisions) {
                            NextLowV = (Index % TextureVSubdivisions) * VStep;
                            NextHighV = VStep + NextLowV;
                            NextLowU = (Index / TextureVSubdivisions) * UStep;
                            NextHighU = UStep + NextLowU;
                        } else {
                            NextLowV = LowV;
                            NextHighV = HighV;
                            NextLowU = LowU;
                            NextHighU = HighU;
                        }
                        FLOAT Alpha;
                        if (UseSubdivisionScale && SubdivisionScale.Num() > NumSubdivisions) {
                            Index--;
                            FLOAT Start = Index == 0 ? 0.f : SubdivisionScale(Index - 1);
                            FLOAT End = Min(1.f, SubdivisionScale(Index));
                            Alpha = (RelativeTime - Start) / (End - Start);
                        } else {
                            Alpha = appFractional(NumSubdivisions * RelativeTime);
                        }
                        Color.A = (BYTE)(Alpha * 255.f);
                    }
                }
            }

            FVector Location = Particle.Location;
            Vertex->Position = Location - Up - Right;
            Vertex->Color = Color;
            Vertex->U = LowU;
            Vertex->U2 = NextLowU;
            Vertex->V = HighV;
            Vertex->V2 = NextHighV;
            Vertex++;
            Vertex->Position = Location - Up + Right;
            Vertex->Color = Color;
            Vertex->U = HighU;
            Vertex->U2 = NextHighU;
            Vertex->V = HighV;
            Vertex->V2 = NextHighV;
            Vertex++;
            Vertex->Position = Location + Up - Right;
            Vertex->Color = Color;
            Vertex->U = LowU;
            Vertex->U2 = NextLowU;
            Vertex->V = LowV;
            Vertex->V2 = NextLowV;
            Vertex++;
            Vertex->Position = Location + Up + Right;
            Vertex->Color = Color;
            Vertex->U = HighU;
            Vertex->U2 = NextHighU;
            Vertex->V = LowV;
            Vertex->V2 = NextLowV;
            Vertex++;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
INT (USpriteEmitter::*GDriverFill)(FSpriteParticleVertex *, FSceneNode *) =
    &USpriteEmitter::FillVertexBuffer;

// Context for the link, never a unit of its own. The bodies follow the recorded units at the
// addresses given.

// The link reads the functions below as context. Other sources record them.

// FSceneNode::Deproject (0x112dd0)
__declspec(noinline) FVector FSceneNode::Deproject(const FPlane &Screen)
{
    return ScreenToWorld.TransformFPlane(FPlane(Screen.X * Screen.W, Screen.Y * Screen.W,
                                                Screen.Z * Screen.W, Screen.W));
}

// FCoords::operator+ (0x7c470)
__declspec(noinline) FCoords FCoords::operator+(const FVector &Point) const
{
    FCoords Result(*this);
    Result.Origin += Point;
    return Result;
}

// FVector::RotateAngleAxis (0x40ba0)
__declspec(noinline) FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
{
    FLOAT S, C;
    GMath.SinCos(Angle, &S, &C);

    const FLOAT XS = Axis.X * S;
    const FLOAT YS = Axis.Y * S;
    const FLOAT ZS = Axis.Z * S;
    const FLOAT OMC = 1.f - C;
    const FLOAT XY = (Axis.Y * Axis.X) * OMC;
    const FLOAT YZ = (Axis.Z * Axis.Y) * OMC;
    const FLOAT ZX = (Axis.Z * Axis.X) * OMC;

    return FVector(
        ((Axis.X * Axis.X) * OMC + C) * X + (XY - ZS) * Y + (ZX + YS) * Z,
        (XY + ZS) * X + ((Axis.Y * Axis.Y) * OMC + C) * Y + (YZ - XS) * Z,
        (ZX - YS) * X + (YZ + XS) * Y + ((Axis.Z * Axis.Z) * OMC + C) * Z);
}
