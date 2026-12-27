// clip_to_texture_matrix.cpp -- the matrix that halves clip coordinates and centers them
//
// The matrix scales X and Y by one half and adds one half, which maps the range -1..1 to 0..1.
// Nothing names it: the name is invented.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "clip_to_texture_matrix.h"

FMatrix GClipToTextureMatrix(
    FPlane(0.5f, 0.f, 0.f, 0.f),
    FPlane(0.f, 0.5f, 0.f, 0.f),
    FPlane(0.f, 0.f, 1.f, 0.f),
    FPlane(0.5f, 0.5f, 0.f, 1.f));

// The link reads the functions below as context. Other sources record them.

