// versus_spot_shadow_perspective_link.cpp -- link context for versus_spot_shadow_perspective.cpp:
// the functions it
// calls, with bodies that give them the retail register conventions
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_spot_shadow_setup.h"
#include "versus_clipping_planes.h"

extern "C" DOUBLE __cdecl fabs(DOUBLE X);
extern "C" DOUBLE __cdecl atan(DOUBLE X);
extern "C" DOUBLE __cdecl tan(DOUBLE X);
#pragma intrinsic(fabs, atan, tan)

inline FLOAT Abs(FLOAT X) { return (FLOAT)fabs(X); }
inline FLOAT appAtan(FLOAT X) { return (FLOAT)atan(X); }
inline FLOAT appTan(FLOAT X) { return (FLOAT)tan(X); }

#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))

struct FPerspectiveMatrix : public FMatrix {
    FPerspectiveMatrix(FLOAT HalfFOV, FLOAT Width, FLOAT Height, FLOAT MinZ, FLOAT MaxZ);
};

class UViewport {
public:
    BYTE unk_00[0xa0];
    INT SizeX; // 0xa0
    INT SizeY; // 0xa4
};

class FSceneNode {
public:
    virtual ~FSceneNode() {}

    UViewport *Viewport;   // 0x04
    BYTE unk_08[0x14 - 0x08];
    FMatrix WorldToCamera; // 0x14
    FMatrix CameraToWorld; // 0x54
};

// FMatrix::FMatrix
// FAKEMATCH: a copy for the link; the original is the same function at 0x4fbc0, a unit of its own.
__declspec(noinline) inline FMatrix::FMatrix(const FPlane &InX, const FPlane &InY,
                                              const FPlane &InZ, const FPlane &InW)
{
    M[0][0] = InX.X;
    M[0][1] = InX.Y;
    M[0][2] = InX.Z;
    M[0][3] = InX.W;
    M[1][0] = InY.X;
    M[1][1] = InY.Y;
    M[1][2] = InY.Z;
    M[1][3] = InY.W;
    M[2][0] = InZ.X;
    M[2][1] = InZ.Y;
    M[2][2] = InZ.Z;
    M[2][3] = InZ.W;
    M[3][0] = InW.X;
    M[3][1] = InW.Y;
    M[3][2] = InW.Z;
    M[3][3] = InW.W;
}

// FVector::Normalize
// FAKEMATCH: a copy for the link; the original is the same function at 0x4f7a0, a unit of its own.
__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// MakeLookAtMatrix
// FAKEMATCH: a copy for the link; the original is the same function at 0x13c040, a unit of its own.
__declspec(noinline) void MakeLookAtMatrix(FMatrix &Result, const FPlane &Eye, const FPlane &Target,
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

// FAKEMATCH: the original is a local of the function at 0x13c2c0 whose declaration is not found
// yet; see versus_spot_shadow_projection.cpp.
struct FClipDistance {
    FLOAT Value;

    FClipDistance(FLOAT InValue) : Value(InValue) {}
};

// BuildBiasedProjection (name invented)
// FAKEMATCH: a copy for the link; the original is the same function at 0x13c2c0, a unit of its own.
__declspec(noinline)
FLOAT BuildBiasedProjection(FMatrix &Result, FSceneNode *SceneNode, const FVector &Direction,
                            const FPlane &Origin, INT SlideBack, INT /* not read, 0 */)
{
    FMatrix View = SceneNode->WorldToCamera;
    FLOAT Dot = View.M[0][2] * Direction.X + View.M[1][2] * Direction.Y +
        View.M[2][2] * Direction.Z;
    FLOAT ViewSlide = Abs(Dot) * 50.f + SlideBack;
    FLOAT MinZ = GNearClippingPlane;
    FClipDistance MaxZ(GFarClippingPlane);

    FLOAT Ratio = 1.f / ((Dot + 1.f) * 1.7f) - 1.f;
    Ratio = max(min(1.f, Ratio), 0.f);
    FLOAT AngleSlide = Ratio * 1000.f + 500.f;

    FLOAT Shift;
    if (IsPointInFrontOfCamera_13c200(SceneNode, Origin, SceneNode->WorldToCamera)) {
        Shift = AngleSlide + ViewSlide;
        MinZ += Shift;
    } else {
        Shift = AngleSlide + ViewSlide;
        MinZ += Shift;
        Shift = Shift * 2.f - AngleSlide;
    }

    View.M[3][2] += Shift;
    FMatrix Projection = FPerspectiveMatrix(
        appAtan(MaxZ.Value * 0.66577375f / (MaxZ.Value + Shift)),
        (FLOAT)SceneNode->Viewport->SizeX, (FLOAT)SceneNode->Viewport->SizeY,
        MinZ, MaxZ.Value + Shift);
    Result = View * Projection;
    return Dot;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PerspectiveShadowLink(FMatrix *Matrix, const FPlane *Planes, FVector *Vectors)
{
    Matrix[0] = FMatrix(Planes[0], Planes[1], Planes[2], Planes[3]);
    Vectors[0].Normalize();
    Escape(&GNearClippingPlane);
    Escape(&GFarClippingPlane);
}
