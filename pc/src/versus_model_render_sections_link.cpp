// versus_model_render_sections_link.cpp -- link context for versus_model_render_sections.cpp
//
// Bodies of functions that UModel::BuildRenderData calls, so that the linker gives each call the
// registers retail has.
#include "versus_model_render_sections.h"

inline FVector operator-(const FVector &V) { return FVector(-V.X, -V.Y, -V.Z); }
inline FLOAT operator|(const FVector &A, const FVector &B)
{
    return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
}

// FCoords::Matrix (0x50830)
__declspec(noinline) FMatrix FCoords::Matrix() const
{
    FMatrix M;
    M.M[0][0] = XAxis.X; M.M[0][1] = YAxis.X; M.M[0][2] = ZAxis.X; M.M[0][3] = 0.f;
    M.M[1][0] = XAxis.Y; M.M[1][1] = YAxis.Y; M.M[1][2] = ZAxis.Y; M.M[1][3] = 0.f;
    M.M[2][0] = XAxis.Z; M.M[2][1] = YAxis.Z; M.M[2][2] = ZAxis.Z; M.M[2][3] = 0.f;
    M.M[3][0] = -Origin | XAxis;
    M.M[3][1] = -Origin | YAxis;
    M.M[3][2] = -Origin | ZAxis;
    M.M[3][3] = 1.f;
    return M;
}

// The constructor that FBspSection calls first (0x10a250).
__declspec(noinline) FBspVertexStream::FBspVertexStream()
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe1;
    Revision = 0;
}

// FBspSection::FBspSection (0x10a730)
__declspec(noinline) FBspSection::FBspSection(UMaterial *InMaterial, DWORD InPolyFlags,
                                              INT InLightMapTexture, INT In2c)
    : NumNodes(0), Material(InMaterial), PolyFlags(InPolyFlags),
      iLightMapTexture(InLightMapTexture), unk_2c(In2c)
{
    if (Material->Slot32())
        PolyFlags |= 0x80000;
    else
        PolyFlags &= ~0x80000;
}

// FAKEMATCH: the original is the section destructor that frees both arrays, 0xa8c70.
__declspec(noinline) FBspSection::~FBspSection()
{
}
