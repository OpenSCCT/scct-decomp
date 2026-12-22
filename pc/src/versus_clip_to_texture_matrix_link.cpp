// versus_clip_to_texture_matrix_link.cpp -- the matrix constructor, linked as context
//
// With its body in view the link passes the matrix and two of the rows in registers, as retail
// does.
#include "versus_build.h"
#include "unreal_types.h"

struct FPlane {
    FLOAT X, Y, Z, W;
};

struct FMatrix {
    FPlane XPlane, YPlane, ZPlane, WPlane;

    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
};

// FMatrix::FMatrix (RVA 0x4fbc0), recorded elsewhere.
__declspec(noinline) FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ,
                                      const FPlane &InW)
    : XPlane(InX), YPlane(InY), ZPlane(InZ), WPlane(InW)
{
}
