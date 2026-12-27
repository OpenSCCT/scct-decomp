// spot_shadow_setup.cpp -- matrices and view volume of a shadow-casting spot light (Versus)

#include "spot_shadow_setup.h"
#include "../math/core_perspective_matrix.h"

#include "../math/clipping_planes.h"

enum { LE_ESpotShadow = 22 };

// FSpotShadowLight::SetupMatrices
void FSpotShadowLight::SetupMatrices(FSceneNode *SceneNode)
{
    FMatrix Projection;

    if (Actor->LightEffect == LE_ESpotShadow && Actor->NearPlaneRatio < 0.99f) {
        FLOAT Ratio = Actor->NearPlaneRatio > 0.f ? Actor->NearPlaneRatio : 0.f;
        FLOAT Near = Ratio * Actor->EchelonRange / (1.f - Ratio);
        FLOAT NearWidth = Ratio * Actor->SpotWidth;
        FLOAT NearHeight = Ratio * Actor->SpotHeight;
        FLOAT MinZ = Near;
        FLOAT MaxZ;
        FLOAT Scale;
        if (Actor->bTorchLightHack) {
            MinZ = Near + 8.f;
            MaxZ = Near + Actor->EchelonRange;
            Scale = MaxZ / (Actor->EchelonRange - 8.f);
        } else {
            MaxZ = Near + Actor->EchelonRange;
            Scale = MaxZ / Actor->EchelonRange;
        }
        FLOAT InvRange = 1.f / (MaxZ - MinZ);
        unk_278 = InvRange;
        unk_27c = -(InvRange * MinZ);
        Projection = FMatrix(FPlane(Near / NearWidth, 0.f, 0.f, 0.f),
                             FPlane(0.f, Near / NearHeight, 0.f, 0.f),
                             FPlane(0.f, 0.f, Scale, 1.f),
                             FPlane(0.f, 0.f, -(Scale * MinZ), 0.f));
        ShadowOrigin = Actor->Location - Actor->Rotation.Vector() * Near;
        unk_34_b2 = 0;
        unk_34_b3 = 0;
    } else {
        Projection = FMatrix(FPlane(1.f / Actor->SpotWidth, 0.f, 0.f, 0.f),
                             FPlane(0.f, 1.f / Actor->SpotHeight, 0.f, 0.f),
                             FPlane(0.f, 0.f, 1.f / Actor->EchelonRange, 0.f),
                             FPlane(0.f, 0.f, 0.f, 1.f));
        ShadowOrigin = Actor->Location;
        unk_34_b2 = 1;
        unk_34_b3 = 0;
    }

    Radius = appSqrt(Actor->SpotHeight * Actor->SpotHeight +
                     Actor->EchelonRange * Actor->EchelonRange +
                     Actor->SpotWidth * Actor->SpotWidth);
    FCoords LightCoords = GMath.ViewCoords / Actor->Rotation + ShadowOrigin;
    WorldToLight = LightCoords.Matrix();

    FViewFrustum LightFrustum;
    LightFrustum.Set(WorldToLight * Projection);
    Frustum = LightFrustum;

    FMatrix LightView = WorldToLight;
    FLOAT Bias;
    if (Actor->bIsPerspective) {
        Bias = BuildPerspectiveShadow(LightToScreen, WorldToLight, Actor, ShadowOrigin,
                                      SceneNode);
    } else {
        LightToScreen = Projection;
        WorldToLight = LightView;
        Actor->bInversZTest = 0;
        if (GShadowMapFormat == 21)
            Bias = 0.f;
        else
            Bias = Actor->EchelonBias;
    }

    if (!Actor->FrustumPointer)
        Actor->FrustumPointer = (FViewFrustum *)appMalloc(sizeof(FViewFrustum), L"ActorFrustum");
    *Actor->FrustumPointer = Frustum;
    InLightList = 0;
    unk_34_b5 = 0;

    WorldToScreen = LightView * Projection * *GClipToTexture;

    // Clip space to texture coordinates. An inverted depth test takes the bias the other way.
    FLOAT DepthRange = unk_10c78b90;
    FLOAT DepthBias = -((DepthRange + GUnnamedOne_114b90) * Bias);
    FMatrix TexMatrix;
    if (Actor->bInversZTest)
        TexMatrix = FMatrix(FPlane(0.5f, 0.f, 0.f, 0.f),
                            FPlane(0.f, -0.5f, 0.f, 0.f),
                            FPlane(0.f, 0.f, DepthRange, 0.f),
                            FPlane(0.5f / unk_10c78b68 + 0.5f, 0.5f / unk_10c78b8c + 0.5f,
                                   -DepthBias, GUnnamedOne_114b90));
    else
        TexMatrix = FMatrix(FPlane(0.5f, 0.f, 0.f, 0.f),
                            FPlane(0.f, -0.5f, 0.f, 0.f),
                            FPlane(0.f, 0.f, DepthRange, 0.f),
                            FPlane(0.5f / unk_10c78b68 + 0.5f, 0.5f / unk_10c78b8c + 0.5f,
                                   DepthBias, GUnnamedOne_114b90));
    if (GShadowMapFormat == 21) {
        TexMatrix.M[2][2] = 1.f;
        TexMatrix.M[3][2] = DepthBias / unk_10c78b90;
    }
    WorldToTexture = WorldToLight * LightToScreen * TexMatrix;
    const FMatrix *Texture = &WorldToTexture;
    if (Actor->UsesLightBeam)
        WorldToBeamTexture = *Texture;

    unk_260 = Color.X * Actor->EchelonNormalInfluence;
    unk_264 = Color.Y * Actor->EchelonNormalInfluence;
    unk_268 = Color.Z * Actor->EchelonNormalInfluence;
    unk_26c = Color.X * (1.f - Actor->EchelonNormalInfluence);
    unk_270 = Color.Y * (1.f - Actor->EchelonNormalInfluence);
    unk_274 = Color.Z * (1.f - Actor->EchelonNormalInfluence);
    unk_34_b7 = 0;
    Visible = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_SpotShadowSetup(FSpotShadowLight *Light, FSceneNode *SceneNode)
{
    Light[0].SetupMatrices(SceneNode);
    Light[1].SetupMatrices(SceneNode);
}

// The link reads the functions below as context. Other sources record them.

extern "C" DOUBLE __cdecl fabs(DOUBLE X);
extern "C" DOUBLE __cdecl atan(DOUBLE X);
extern "C" DOUBLE __cdecl tan(DOUBLE X);
#pragma intrinsic(fabs, atan, tan)

inline FLOAT appTan(FLOAT X) { return (FLOAT)tan(X); }
inline FLOAT appAtan(FLOAT X) { return (FLOAT)atan(X); }
inline FLOAT Abs(FLOAT X) { return (FLOAT)fabs(X); }

// FCoords::operator+
// FAKEMATCH: a copy for the link; the original is the same function at 0x7c470, a unit of its own.
__declspec(noinline) FCoords FCoords::operator+(const FVector &Point) const
{
    FCoords Result(*this);
    Result.Origin += Point;
    return Result;
}

// FMatrix::operator*
// FAKEMATCH: a copy for the link; the original is the same function at 0x7b110, a unit of its own.
__declspec(noinline) FMatrix FMatrix::operator*(const FMatrix &Other) const
{
    FMatrix Result;
    Result.M[0][0] = M[0][0] * Other.M[0][0] + M[0][1] * Other.M[1][0] +
        M[0][2] * Other.M[2][0] + M[0][3] * Other.M[3][0];
    Result.M[0][1] = M[0][0] * Other.M[0][1] + M[0][1] * Other.M[1][1] +
        M[0][2] * Other.M[2][1] + M[0][3] * Other.M[3][1];
    Result.M[0][2] = M[0][0] * Other.M[0][2] + M[0][1] * Other.M[1][2] +
        M[0][2] * Other.M[2][2] + M[0][3] * Other.M[3][2];
    Result.M[0][3] = M[0][0] * Other.M[0][3] + M[0][1] * Other.M[1][3] +
        M[0][2] * Other.M[2][3] + M[0][3] * Other.M[3][3];
    Result.M[1][0] = M[1][0] * Other.M[0][0] + M[1][1] * Other.M[1][0] +
        M[1][2] * Other.M[2][0] + M[1][3] * Other.M[3][0];
    Result.M[1][1] = M[1][0] * Other.M[0][1] + M[1][1] * Other.M[1][1] +
        M[1][2] * Other.M[2][1] + M[1][3] * Other.M[3][1];
    Result.M[1][2] = M[1][0] * Other.M[0][2] + M[1][1] * Other.M[1][2] +
        M[1][2] * Other.M[2][2] + M[1][3] * Other.M[3][2];
    Result.M[1][3] = M[1][0] * Other.M[0][3] + M[1][1] * Other.M[1][3] +
        M[1][2] * Other.M[2][3] + M[1][3] * Other.M[3][3];
    Result.M[2][0] = M[2][0] * Other.M[0][0] + M[2][1] * Other.M[1][0] +
        M[2][2] * Other.M[2][0] + M[2][3] * Other.M[3][0];
    Result.M[2][1] = M[2][0] * Other.M[0][1] + M[2][1] * Other.M[1][1] +
        M[2][2] * Other.M[2][1] + M[2][3] * Other.M[3][1];
    Result.M[2][2] = M[2][0] * Other.M[0][2] + M[2][1] * Other.M[1][2] +
        M[2][2] * Other.M[2][2] + M[2][3] * Other.M[3][2];
    Result.M[2][3] = M[2][0] * Other.M[0][3] + M[2][1] * Other.M[1][3] +
        M[2][2] * Other.M[2][3] + M[2][3] * Other.M[3][3];
    Result.M[3][0] = M[3][0] * Other.M[0][0] + M[3][1] * Other.M[1][0] +
        M[3][2] * Other.M[2][0] + M[3][3] * Other.M[3][0];
    Result.M[3][1] = M[3][0] * Other.M[0][1] + M[3][1] * Other.M[1][1] +
        M[3][2] * Other.M[2][1] + M[3][3] * Other.M[3][1];
    Result.M[3][2] = M[3][0] * Other.M[0][2] + M[3][1] * Other.M[1][2] +
        M[3][2] * Other.M[2][2] + M[3][3] * Other.M[3][2];
    Result.M[3][3] = M[3][0] * Other.M[0][3] + M[3][1] * Other.M[1][3] +
        M[3][2] * Other.M[2][3] + M[3][3] * Other.M[3][3];
    return Result;
}

// FCoords::Matrix
// FAKEMATCH: a copy for the link; the original is the same function at 0x50830, a unit of its own.
__declspec(noinline) FMatrix FCoords::Matrix() const
{
    FMatrix Result;
    Result.M[0][0] = XAxis.X;
    Result.M[0][1] = YAxis.X;
    Result.M[0][2] = ZAxis.X;
    Result.M[0][3] = 0.f;
    Result.M[1][0] = XAxis.Y;
    Result.M[1][1] = YAxis.Y;
    Result.M[1][2] = ZAxis.Y;
    Result.M[1][3] = 0.f;
    Result.M[2][0] = XAxis.Z;
    Result.M[2][1] = YAxis.Z;
    Result.M[2][2] = ZAxis.Z;
    Result.M[2][3] = 0.f;
    Result.M[3][0] = -Origin | XAxis;
    Result.M[3][1] = -Origin | YAxis;
    Result.M[3][2] = -Origin | ZAxis;
    Result.M[3][3] = 1.f;
    return Result;
}

class UViewport {
public:
    BYTE unk_00[0xa0];
    INT SizeX;
    INT SizeY;
};

class FSceneNode {
public:
    virtual ~FSceneNode() {}

    UViewport *Viewport;
    void *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
    FMatrix WorldToCamera;
    FMatrix CameraToWorld;
};

// FPerspectiveMatrix::FPerspectiveMatrix
// FAKEMATCH: a copy for the link; the original is the same function at 0x140d40, a unit of its own.
__declspec(noinline)
FPerspectiveMatrix::FPerspectiveMatrix(FLOAT HalfFOV, FLOAT Width, FLOAT Height, FLOAT MinZ,
                                       FLOAT MaxZ)
    : FMatrix(FPlane(1.f / appTan(HalfFOV), 0.f, 0.f, 0.f),
              FPlane(0.f, Width / appTan(HalfFOV) / Height, 0.f, 0.f),
              FPlane(0.f, 0.f, MaxZ / (MaxZ - MinZ), 1.f),
              FPlane(0.f, 0.f, -MinZ * (MaxZ / (MaxZ - MinZ)), 0.f))
{
}

// IsPointInFrontOfCamera_13c200 (name invented)
// FAKEMATCH: a copy for the link; the original is the same function at 0x13c200, a unit of its own.
__declspec(noinline) bool IsPointInFrontOfCamera_13c200(FSceneNode *SceneNode, FPlane Point,
                                                        FMatrix WorldToCamera)
{
    FPlane CamOrigin(SceneNode->CameraToWorld.M[3][0], SceneNode->CameraToWorld.M[3][1],
                     SceneNode->CameraToWorld.M[3][2], 0.0f);
    FPlane ForwardPoint(
        CamOrigin.X + WorldToCamera.M[0][2],
        CamOrigin.Y + WorldToCamera.M[1][2],
        CamOrigin.Z + WorldToCamera.M[2][2],
        0.0f);
    FVector DiffCam = CamOrigin - Point;
    FVector DiffFwd = ForwardPoint - Point;
    return DiffFwd.Size() < DiffCam.Size();
}

// BuildBiasedProjection_13c2c0 (name invented)
// FAKEMATCH: a copy for the link; the original is the same function at 0x13c2c0, a unit of its own.
__declspec(noinline) FLOAT BuildBiasedProjection_13c2c0(
    FSceneNode *SceneNode,
    const FVector &Dir,
    const FPlane &Point,
    FMatrix &OutMatrix,
    INT DepthBias,
    INT UnusedFlag)
{
    FMatrix LocalWorldToCamera = SceneNode->WorldToCamera;
    FLOAT Dot = LocalWorldToCamera.M[0][2] * Dir.X + LocalWorldToCamera.M[1][2] * Dir.Y +
                LocalWorldToCamera.M[2][2] * Dir.Z;

    FLOAT SlopeBias = (FLOAT)fabs(Dot) * 50.0f + DepthBias;
    FLOAT NearClip = GNearClippingPlane;
    FLOAT FarClip = GFarClippingPlane;
    FLOAT AngleFactor = 1.0f / ((Dot + 1.0f) * 1.7f) - 1.0f;
    AngleFactor = !(1.0f < AngleFactor) ? ((AngleFactor > 0.0f) ? AngleFactor : 0.0f) : 1.0f;
    FLOAT DistBias = AngleFactor * 1000.0f + 500.0f;

    FLOAT Shift;
    if (IsPointInFrontOfCamera_13c200(SceneNode, Point, SceneNode->WorldToCamera)) {
        Shift = DistBias + SlopeBias;
        NearClip += Shift;
    } else {
        FLOAT BaseShift = DistBias + SlopeBias;
        NearClip += BaseShift;
        Shift = BaseShift * 2.0f - DistBias;
    }

    LocalWorldToCamera.M[3][2] += Shift;
    FMatrix Proj = FPerspectiveMatrix(
        appAtan((FarClip * 0.66577375f) / (FarClip + Shift)),
        (FLOAT)SceneNode->Viewport->SizeX,
        (FLOAT)SceneNode->Viewport->SizeY,
        NearClip,
        FarClip + Shift);
    OutMatrix = LocalWorldToCamera * Proj;
    return Dot;
}

// MakeLookAtMatrix
// FAKEMATCH: a copy for the link; the original is the same function at 0x13c040, a unit of its own.
__declspec(noinline) void MakeLookAtMatrix(FMatrix &Result, const FPlane &Target, const FPlane &Eye,
                                            const FVector &Up)
{
    FVector ZAxis = Target - Eye;
    ZAxis.Normalize();
    FVector XAxis = ZAxis ^ Up;
    XAxis.Normalize();
    FVector YAxis = XAxis ^ ZAxis;
    YAxis.Normalize();
    Result = FMatrix(
        FPlane(XAxis.X, YAxis.X, ZAxis.X, 0.f),
        FPlane(XAxis.Y, YAxis.Y, ZAxis.Y, 0.f),
        FPlane(XAxis.Z, YAxis.Z, ZAxis.Z, 0.f),
        FPlane(-(XAxis | Eye), -(YAxis | Eye), -(ZAxis | Eye), 1.f));
}

#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))

// BuildPerspectiveShadow (name invented)
// FAKEMATCH: the original is the function at 0x13c470. This body does not match it yet; it gives
// the caller the register convention (the scene node in ebx).
__declspec(noinline)
FLOAT BuildPerspectiveShadow(FMatrix &LightToScreen, FMatrix &WorldToLight, AActor *Actor,
                             FVector Origin, FSceneNode *SceneNode)
{
    FPlane Point(Origin, 1.f);
    FVector End = (GMath.UnitCoords / Actor->Rotation).XAxis + Origin;
    FVector Direction = Origin - End;
    Direction.Normalize();
    FMatrix View;
    FLOAT Dot = BuildBiasedProjection_13c2c0(SceneNode, Direction, Point, View,
                                             Actor->perspectiveViewSlideBack, 0);
    Point = FPlane(Direction, 0.f);
    FPlane Screen = View.TransformFPlane(Point);
    FPlane LightPoint;
    if (Screen.W >= 0.007f) {
        FLOAT RW = 1.f / Screen.W;
        LightPoint = FPlane(Screen.X * RW, Screen.Y * RW, Screen.Z * RW, 1.f);
    }
    if (Screen.W < 0.007f || LightPoint.Z == 0.f) {
        Actor->bInversZTest = 1;
        FVector Reversed = -Direction;
        FPlane Back(Reversed, 0.f);
        Screen = View.TransformFPlane(Back);
        if (Screen.W < 0.007f) {
            Back = FPlane(0.f, 0.f, 0.f, 0.f);
        } else {
            FLOAT RW = 1.f / Screen.W;
            Back = FPlane(Screen.X * RW, Screen.Y * RW, Screen.Z * RW, 1.f);
        }
        LightPoint = Back;
        if (LightPoint.Z == 0.f) {
            Back = FPlane(Reversed, 0.f);
            Screen = View.TransformFPlane(Back);
            Screen.Z = 0.f;
            Screen.W = 0.f;
            Screen.Normalize();
            LightPoint.X = Screen.X * 30.f;
            LightPoint.Y = Screen.Y * 30.f;
            LightPoint.Z = GFarClippingPlane / (GFarClippingPlane - GNearClippingPlane);
        }
    } else {
        Actor->bInversZTest = 0;
    }

    FVector Axis(-LightPoint.X, -LightPoint.Y, 0.5f - LightPoint.Z);
    FLOAT Distance = Axis.Size();
    FMatrix LookAt;
    MakeLookAtMatrix(LookAt, FPlane(0.f, 0.f, 0.5f, 1.f), LightPoint, FVector(0.f, 0.f, 1.f));
    FLOAT Spread = min(Abs(Dot * Dot) + 0.75f, 1.f);
    FLOAT HalfAngle = (FLOAT)atan(1.5f / min(Distance, 50.f)) * Spread * 0.7f;
    Axis.Normalize();
    FLOAT Left = -1.f - LightPoint.X;
    FLOAT Bottom = -1.f - LightPoint.Y;
    FLOAT Far = 1.f - LightPoint.Z;
    FLOAT Right = 1.f - LightPoint.X;
    FLOAT Top = 1.f - LightPoint.Y;
    FLOAT Near = -LightPoint.Z;
    FLOAT MinZ = FVector(Left, Bottom, Far) | Axis;
    MinZ = min(MinZ, FVector(Left, Top, Far) | Axis);
    MinZ = min(MinZ, FVector(Right, Bottom, Far) | Axis);
    MinZ = min(MinZ, FVector(Right, Top, Far) | Axis);
    MinZ = max(MinZ, 0.001f);
    FLOAT MaxZ = FVector(Left, Bottom, Near) | Axis;
    MaxZ = max(MaxZ, FVector(Left, Top, Near) | Axis);
    MaxZ = max(MaxZ, FVector(Right, Bottom, Near) | Axis);
    MaxZ = max(MaxZ, FVector(Right, Top, Near) | Axis);
    FMatrix Lens = FPerspectiveMatrix(HalfAngle, Actor->SpotWidth, Actor->SpotHeight, MinZ, MaxZ);
    LightToScreen = View * LookAt * Lens;
    for (INT Row = 0; Row < 4; Row++)
        for (INT Column = 0; Column < 4; Column++)
            WorldToLight.M[Row][Column] = Row == Column ? 1.f : 0.f;
    if (Abs(Dot) > 0.7f)
        return Actor->EchelonBias;
    return (10.f - Abs(Dot) * 12.857142857142858f) * Actor->EchelonBias;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ShadowLink(FCoords *Coords, FMatrix *Matrix, const FPlane *Planes)
{
    Escape(&GMath);
    Escape(&GMalloc);
    Coords[0] = Coords[1] + Coords[2].Origin;
    Matrix[0] = Coords[3].Matrix();
    Matrix[1] = FMatrix(Planes[0], Planes[1], Planes[2], Planes[3]);
}
