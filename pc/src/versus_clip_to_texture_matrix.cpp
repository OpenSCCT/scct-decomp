// versus_clip_to_texture_matrix.cpp -- the matrix that halves clip coordinates and centers them
//
// The matrix scales X and Y by one half and adds one half, which maps the range -1..1 to 0..1.
// Nothing names it: the name is invented. The initializer at RVA 0x2da640 stores its address in
// the pointer at RVA 0x3a7060.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

FMatrix GClipToTextureMatrix(                                           // RVA 0x3a7020
    FPlane(0.5f, 0.f, 0.f, 0.f),
    FPlane(0.f, 0.5f, 0.f, 0.f),
    FPlane(0.f, 0.f, 1.f, 0.f),
    FPlane(0.5f, 0.5f, 0.f, 1.f));
