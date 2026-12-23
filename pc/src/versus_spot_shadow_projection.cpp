// versus_spot_shadow_projection.cpp -- the scene node's world-to-screen matrix, pushed back from
// the viewer so that a spot light's perspective shadow keeps its near geometry (Versus)
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_spot_shadow_setup.h"
#include "versus_clipping_planes.h"

extern "C" DOUBLE __cdecl fabs(DOUBLE X);
extern "C" DOUBLE __cdecl atan(DOUBLE X);
#pragma intrinsic(fabs, atan)

inline FLOAT Abs(FLOAT X) { return (FLOAT)fabs(X); }
inline FLOAT appAtan(FLOAT X) { return (FLOAT)atan(X); }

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
};

// 0x13c200, name invented: whether Point is on the side of the camera that the camera faces.
bool IsPointInFrontOfCamera_13c200(FSceneNode *SceneNode, FPlane Point, FMatrix WorldToCamera);

// FAKEMATCH: the original is a local whose real declaration is not found yet. With a plain FLOAT
// the compiler adds it to the shift on the FPU stack with one instruction; retail loads it first and
// pops the shift afterwards, which this one-member structure reproduces. The editor's build of the
// function (0x111a4ab0) has the same instructions.
struct FClipDistance {
    FLOAT Value;

    FClipDistance(FLOAT InValue) : Value(InValue) {}
};

// BuildBiasedProjection (name invented)
// Moves the camera of SceneNode back by a distance that depends on the angle between Direction and
// the view, and writes the resulting world-to-screen matrix. Returns the cosine of that angle.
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
void Driver_BiasedProjection(FMatrix *Results, FSceneNode *SceneNode, const FVector *Directions,
                             const FPlane *Origins, INT SlideBack, FLOAT *Cosines)
{
    Cosines[0] =
        BuildBiasedProjection(Results[0], SceneNode, Directions[0], Origins[0], SlideBack, 0);
    Cosines[1] =
        BuildBiasedProjection(Results[1], SceneNode, Directions[1], Origins[1], SlideBack + 1, 0);
}
