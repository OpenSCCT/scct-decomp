// versus_uniaudio_frame_update_link.cpp -- what UUNIAudioSubsystem::Update is linked with
#include "versus_uniaudio_frame_scene.h"

// FAKEMATCH: the original is FMatrix::TransformFPlane, hand-written assembly at 0x4fe60. This is
// the same product in C.
FPlane FMatrix::TransformFPlane(const FPlane &P) const
{
    FPlane Result;
    for (INT i = 0; i < 4; i++) {
        FLOAT Sum = 0.f;
        for (INT j = 0; j < 4; j++)
            Sum += (&P.X)[j] * M[j][i];
        (&Result.X)[i] = Sum;
    }
    return Result;
}
