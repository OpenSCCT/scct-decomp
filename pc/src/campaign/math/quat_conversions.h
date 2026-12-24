// quat_conversions.h -- a quaternion made from the other forms of a turn
#ifndef CAMPAIGN_MATH_QUAT_CONVERSIONS_H
#define CAMPAIGN_MATH_QUAT_CONVERSIONS_H

#include "core_math.h"

FQuat RotatorToQuat(const FRotator &Rotation);  // 0x3fbc80; the name is invented
FQuat MatrixToQuat(const FMatrix &Matrix);      // 0x3fbdb0; the name is invented
FRotator QuatToRotator(const FQuat &Quat);      // 0x3fbf10; the name is invented
FQuat SlerpQuat(const FQuat &A, const FQuat &B, FLOAT Alpha);                               // 0xc8f60, the name is invented
FVector InterpolateVector(FLOAT Alpha, const FVector &A, const FVector &B);                 // 0x3fcd80, the name is invented
void AlignQuat(FQuat &Q, const FQuat &Other);                                               // 0xd2d00, the name is invented

// The turn that changes nothing. The name is invented.
extern FQuat GIdentityQuat;                     // 0x111c9b90

#endif // CAMPAIGN_MATH_QUAT_CONVERSIONS_H
