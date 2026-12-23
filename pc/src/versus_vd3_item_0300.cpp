// Item 0300: RVA 0x7bde0. A Direct3D render-interface helper.
// Names are neutral guesses (UnnamedRenderInterface etc.), following item 0295.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"


// ---------------------------------------------------------------------------
// RVA 0x7bde0: projector matrix update (LTCG: this in ECX, source in EAX,
// owner on the stack). Unreal math types follow UnMath.h.

extern "C" double __cdecl acos(double);
extern "C" double __cdecl tan(double);
#pragma intrinsic(acos, tan)

struct D3DXMATRIX;
extern const FCoords GMath_UnitCoords;              // GMath.UnitCoords

D3DXMATRIX *__stdcall D3DXMatrixMultiply(D3DXMATRIX *Out, const D3DXMATRIX *M1, const D3DXMATRIX *M2);
D3DXMATRIX *__stdcall D3DXMatrixInverse(D3DXMATRIX *Out, FLOAT *Determinant, const D3DXMATRIX *M);

// Out-of-line UnMath helpers (RVAs 0x7c470, 0x50830, 0x4fbc0, 0x7b110, 0x74860;
// not part of this item). Retail did not inline them.
__declspec(noinline) FCoords FCoords::operator/(const FVector &Point) const
{
    FCoords Result;
    Result.Origin.X = Origin.X + Point.X;
    Result.Origin.Y = Origin.Y + Point.Y;
    Result.Origin.Z = Origin.Z + Point.Z;
    Result.XAxis = XAxis;
    Result.YAxis = YAxis;
    Result.ZAxis = ZAxis;
    return Result;
}
__declspec(noinline) FMatrix FCoords::Matrix() const
{
    FMatrix R;
    R.M[0][0] = XAxis.X; R.M[0][1] = YAxis.X; R.M[0][2] = ZAxis.X; R.M[0][3] = 0.f;
    R.M[1][0] = XAxis.Y; R.M[1][1] = YAxis.Y; R.M[1][2] = ZAxis.Y; R.M[1][3] = 0.f;
    R.M[2][0] = XAxis.Z; R.M[2][1] = YAxis.Z; R.M[2][2] = ZAxis.Z; R.M[2][3] = 0.f;
    R.M[3][0] = -(Origin.X * XAxis.X + Origin.Y * XAxis.Y + Origin.Z * XAxis.Z);
    R.M[3][1] = -(Origin.X * YAxis.X + Origin.Y * YAxis.Y + Origin.Z * YAxis.Z);
    R.M[3][2] = -(Origin.X * ZAxis.X + Origin.Y * ZAxis.Y + Origin.Z * ZAxis.Z);
    R.M[3][3] = 1.f;
    return R;
}
__declspec(noinline) FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
{
    M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
    M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
    M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
    M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
}
__declspec(noinline) FMatrix FMatrix::operator*(const FMatrix &Other) const
{
    FMatrix Result;
    Result.M[0][0] = M[0][0] * Other.M[0][0] + M[0][1] * Other.M[1][0] + M[0][2] * Other.M[2][0] + M[0][3] * Other.M[3][0];
    Result.M[0][1] = M[0][0] * Other.M[0][1] + M[0][1] * Other.M[1][1] + M[0][2] * Other.M[2][1] + M[0][3] * Other.M[3][1];
    Result.M[0][2] = M[0][0] * Other.M[0][2] + M[0][1] * Other.M[1][2] + M[0][2] * Other.M[2][2] + M[0][3] * Other.M[3][2];
    Result.M[0][3] = M[0][0] * Other.M[0][3] + M[0][1] * Other.M[1][3] + M[0][2] * Other.M[2][3] + M[0][3] * Other.M[3][3];
    Result.M[1][0] = M[1][0] * Other.M[0][0] + M[1][1] * Other.M[1][0] + M[1][2] * Other.M[2][0] + M[1][3] * Other.M[3][0];
    Result.M[1][1] = M[1][0] * Other.M[0][1] + M[1][1] * Other.M[1][1] + M[1][2] * Other.M[2][1] + M[1][3] * Other.M[3][1];
    Result.M[1][2] = M[1][0] * Other.M[0][2] + M[1][1] * Other.M[1][2] + M[1][2] * Other.M[2][2] + M[1][3] * Other.M[3][2];
    Result.M[1][3] = M[1][0] * Other.M[0][3] + M[1][1] * Other.M[1][3] + M[1][2] * Other.M[2][3] + M[1][3] * Other.M[3][3];
    Result.M[2][0] = M[2][0] * Other.M[0][0] + M[2][1] * Other.M[1][0] + M[2][2] * Other.M[2][0] + M[2][3] * Other.M[3][0];
    Result.M[2][1] = M[2][0] * Other.M[0][1] + M[2][1] * Other.M[1][1] + M[2][2] * Other.M[2][1] + M[2][3] * Other.M[3][1];
    Result.M[2][2] = M[2][0] * Other.M[0][2] + M[2][1] * Other.M[1][2] + M[2][2] * Other.M[2][2] + M[2][3] * Other.M[3][2];
    Result.M[2][3] = M[2][0] * Other.M[0][3] + M[2][1] * Other.M[1][3] + M[2][2] * Other.M[2][3] + M[2][3] * Other.M[3][3];
    Result.M[3][0] = M[3][0] * Other.M[0][0] + M[3][1] * Other.M[1][0] + M[3][2] * Other.M[2][0] + M[3][3] * Other.M[3][0];
    Result.M[3][1] = M[3][0] * Other.M[0][1] + M[3][1] * Other.M[1][1] + M[3][2] * Other.M[2][1] + M[3][3] * Other.M[3][1];
    Result.M[3][2] = M[3][0] * Other.M[0][2] + M[3][1] * Other.M[1][2] + M[3][2] * Other.M[2][2] + M[3][3] * Other.M[3][2];
    Result.M[3][3] = M[3][0] * Other.M[0][3] + M[3][1] * Other.M[1][3] + M[3][2] * Other.M[2][3] + M[3][3] * Other.M[3][3];
    return Result;
}
__declspec(noinline) UBOOL FMatrix::operator==(const FMatrix &Other) const
{
    for (INT i = 0; i < 4; i++)
        for (INT j = 0; j < 4; j++)
            if (M[i][j] != Other.M[i][j])
                return 0;
    return 1;
}

// Neutral names: the actor-like object the projector follows.
struct UnnamedProjectedActor {
    char unk_0[0x80];
    FVector Location;                   // +0x80
    char unk_8c[0xe0 - 0x8c];
    FRotator Rotation;                  // +0xe0
    char unk_ec[0x2d7 - 0xec];
    BYTE Angle;                         // +0x2d7
};
struct UnnamedProjectorSource {
    UnnamedProjectedActor *Actor;       // +0x00
    char unk_4[0x30 - 4];
    FLOAT Range;                        // +0x30
};
struct UnnamedTransformState2 {
    char unk_0[0x78];
    FMatrix View;                       // +0x78
};
struct UnnamedRenderInterface2 {
    char unk_0[0x7c];
    struct UnnamedProjector {
        DWORD Field0;
        UnnamedProjectorSource *Source; // +0x04
        FMatrix Matrix;                 // +0x08
        void SetSource(UnnamedProjectorSource *NewSource, UnnamedRenderInterface2 *Owner);
    } Projector;                        // +0x7c
    char unk_c4[0x2af10 - 0x7c - 0x48];
    UnnamedTransformState2 *State;      // +0x2af10
};

// RVA 0x7bde0
void UnnamedRenderInterface2::UnnamedProjector::SetSource(UnnamedProjectorSource *NewSource, UnnamedRenderInterface2 *Owner)
{
    if (Source == NewSource)
        return;
    Source = NewSource;
    if (!NewSource)
        return;

    FCoords Coords = GMath_UnitCoords / NewSource->Actor->Rotation / NewSource->Actor->Location;
    FMatrix ViewMatrix = Coords.Matrix();

    FLOAT C = 1.f - Source->Actor->Angle / 256.f;
    FLOAT T = 0.5f / (FLOAT)tan(acos(C * C));
    FMatrix Projection(
        FPlane(T, 0.f, 0.f, 0.f),
        FPlane(0.f, -T, 0.f, 0.f),
        FPlane(0.5f, 0.5f, 1.f, 1.f / Source->Range),
        FPlane(0.f, 0.f, 0.f, 0.f));
    FMatrix Result = ViewMatrix * Projection;

    FMatrix Inverse;
    D3DXMatrixInverse((D3DXMATRIX *)&Inverse, 0, (D3DXMATRIX *)&Owner->State->View);
    if (!(Result == FMatrix::Identity))
        D3DXMatrixMultiply((D3DXMATRIX *)&Matrix, (D3DXMATRIX *)&Inverse, (D3DXMATRIX *)&Result);
    else
        Matrix = Inverse;
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
void Driver_7bde0(UnnamedRenderInterface2 *RI, UnnamedProjectorSource *NewSource)
{
    Escape((void *)&GMath_UnitCoords);
    Escape(&FMatrix::Identity);
    RI->Projector.SetSource(NewSource, RI);
}
