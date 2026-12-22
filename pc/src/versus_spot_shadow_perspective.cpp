// versus_spot_shadow_perspective.cpp -- the matrix of a spot light's perspective shadow map, in the
// space of the viewer's own projection (Versus)
#include "versus_spot_shadow_setup.h"

extern "C" DOUBLE __cdecl fabs(DOUBLE X);
extern "C" DOUBLE __cdecl atan(DOUBLE X);
#pragma intrinsic(fabs, atan)

// The parentheses around the call are the original's: the compiler keeps them in its own code, and
// they decide where BuildPerspectiveShadow compares the value.
inline FLOAT Abs(FLOAT X) { return (FLOAT)(fabs(X)); }
inline FLOAT appAtan(FLOAT X) { return (FLOAT)atan(X); }

// All four members are subtracted. A free function because the shared FPlane does not declare it.
inline FPlane operator-(const FPlane &A, const FPlane &B)
{
    return FPlane(A.X - B.X, A.Y - B.Y, A.Z - B.Z, A.W - B.W);
}

#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))

struct FPerspectiveMatrix : public FMatrix {
    FPerspectiveMatrix(FLOAT HalfFOV, FLOAT Width, FLOAT Height, FLOAT MinZ, FLOAT MaxZ);
};

extern FLOAT GNearClippingPlane; // 0x10c73b08
extern FLOAT GFarClippingPlane;  // 0x10c73b0c

// 0x13c2c0, name invented: the world-to-screen matrix of a viewer moved back by a distance that
// depends on the angle between Direction and the view. Returns the cosine of that angle.
FLOAT BuildBiasedProjection(FMatrix &Result, FSceneNode *SceneNode, const FVector &Direction,
                            const FPlane &Origin, INT SlideBack, INT /* not read, 0 */);

// 0x13c040, name invented: the world-to-view matrix of a viewer at Eye that looks at Target.
void MakeLookAtMatrix(FMatrix &Result, const FPlane &Eye, const FPlane &Target, const FVector &Up);

// Project (name invented)
// Transforms V by M and divides by W. The result is zero when V is not in front of the viewer.
__forceinline FPlane Project(const FMatrix &M, const FPlane &V)
{
    FPlane Result;
    Result = M.TransformFPlane(V);
    if (Result.W < 0.007f)
        return FPlane(0.f, 0.f, 0.f, 0.f);
    FLOAT RW = 1.f / Result.W;
    Result.X *= RW;
    Result.Y *= RW;
    Result.Z *= RW;
    return FPlane(Result, 1.f);
}

// SetIdentity (written as a function of its own because the shared FMatrix does not declare it)
inline void SetIdentity(FMatrix &Matrix)
{
    Matrix.M[0][0] = 1.f;
    Matrix.M[0][1] = 0.f;
    Matrix.M[0][2] = 0.f;
    Matrix.M[0][3] = 0.f;
    Matrix.M[1][0] = 0.f;
    Matrix.M[1][1] = 1.f;
    Matrix.M[1][2] = 0.f;
    Matrix.M[1][3] = 0.f;
    Matrix.M[2][0] = 0.f;
    Matrix.M[2][1] = 0.f;
    Matrix.M[2][2] = 1.f;
    Matrix.M[2][3] = 0.f;
    Matrix.M[3][0] = 0.f;
    Matrix.M[3][1] = 0.f;
    Matrix.M[3][2] = 0.f;
    Matrix.M[3][3] = 1.f;
}

// BuildPerspectiveShadow (name invented)
// Writes to LightToScreen the matrix that takes a point from the world to the shadow map: the
// viewer's projection, then a view from the light's place in that projection towards its centre,
// wide enough for the unit box around it. WorldToLight becomes the identity. Returns the depth
// bias, larger when the light is seen from the side.
FLOAT BuildPerspectiveShadow(FMatrix &LightToScreen, FMatrix &WorldToLight, AActor *Actor,
                             FVector Origin, FSceneNode *SceneNode)
{
    FPlane LightOrigin(Origin, 1.f);
    FVector Facing = Actor->Rotation.Vector();
    FPlane Ahead(Origin.X + Facing.X, Origin.Y + Facing.Y, Origin.Z + Facing.Z, 1.f);
    FVector Direction = LightOrigin - Ahead;
    Direction.Normalize();
    FMatrix WorldToScreen;
    FLOAT Dot = BuildBiasedProjection(WorldToScreen, SceneNode, Direction, LightOrigin,
                                      Actor->perspectiveViewSlideBack, 0);

    // guess: the light is taken as a direction. When that is behind the viewer, the opposite
    // direction is used and the depth test is turned round.
    FPlane Eye = Project(WorldToScreen, FPlane(Direction, 0.f));
    if (Eye.Z == 0.f) {
        Actor->bInversZTest = 1;
        FVector Reversed = -Direction;
        Eye = Project(WorldToScreen, FPlane(Reversed, 0.f));
        if (Eye.Z == 0.f) {
            FPlane Side;
            Side = WorldToScreen.TransformFPlane(FPlane(Reversed, 0.f));
            Side.Z = 0.f;
            Side.W = 0.f;
            Side.Normalize();
            Eye.X = Side.X * 30.f;
            Eye.Y = Side.Y * 30.f;
            Eye.Z = GFarClippingPlane / (GFarClippingPlane - GNearClippingPlane);
        }
    } else {
        Actor->bInversZTest = 0;
    }

    FVector Axis(0.f - Eye.X, 0.f - Eye.Y, 0.5f - Eye.Z);
    FLOAT Distance = Axis.Size();
    FMatrix LookAt;
    MakeLookAtMatrix(LookAt, Eye, FPlane(0.f, 0.f, 0.5f, 1.f), FVector(0.f, 0.f, 1.f));
    FLOAT Spread = Abs(Dot * Dot) + 0.75f;
    Spread = min(Spread, 1.f);
    FLOAT HalfFOV = appAtan(1.5f / min(Distance, 50.f)) * Spread * 0.7f;
    Axis.Normalize();

    // The nearest and the farthest corner of the unit box along the axis.
    FVector Corner(-1.f - Eye.X, -1.f - Eye.Y, 1.f - Eye.Z);
    FLOAT MinZ = Corner | Axis;
    MinZ = min(MinZ, (FVector(-1.f, 1.f, 1.f) - Eye) | Axis);
    MinZ = min(MinZ, (FVector(1.f, -1.f, 1.f) - Eye) | Axis);
    MinZ = min(MinZ, (FVector(1.f, 1.f, 1.f) - Eye) | Axis);
    MinZ = max(0.03, MinZ);
    FLOAT MaxZ = (FVector(-1.f, -1.f, 0.f) - Eye) | Axis;
    MaxZ = max(MaxZ, (FVector(-1.f, 1.f, 0.f) - Eye) | Axis);
    MaxZ = max(MaxZ, (FVector(1.f, -1.f, 0.f) - Eye) | Axis);
    MaxZ = max(MaxZ, (FVector(1.f, 1.f, 0.f) - Eye) | Axis);

    FMatrix Projection =
        FPerspectiveMatrix(HalfFOV, Actor->SpotWidth, Actor->SpotHeight, MinZ, MaxZ);
    LightToScreen = WorldToScreen * LookAt * Projection;
    SetIdentity(WorldToLight);

    if (Abs(Dot) > 0.7f)
        return Actor->EchelonBias;
    return (10.f - Abs(Dot) * 12.857143f) * Actor->EchelonBias;
}

// Scaffolding for the link, not part of the unit.
void Driver_PerspectiveShadow(FMatrix *Matrices, AActor *Actor, const FVector *Origins,
                              FSceneNode *SceneNode, FLOAT *Biases)
{
    Biases[0] = BuildPerspectiveShadow(Matrices[0], Matrices[1], Actor, Origins[0], SceneNode);
    Biases[1] = BuildPerspectiveShadow(Matrices[2], Matrices[3], Actor + 1, Origins[1], SceneNode);
}
