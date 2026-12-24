// quat_conversions.h -- a quaternion made from the other forms of a turn
#ifndef CAMPAIGN_MATH_QUAT_CONVERSIONS_H
#define CAMPAIGN_MATH_QUAT_CONVERSIONS_H

#include "core_math.h"

FQuat RotatorToQuat(const FRotator &Rotation);  // 0x3fbc80; the name is invented
FQuat MatrixToQuat(const FMatrix &Matrix);      // 0x3fbdb0; the name is invented

#endif // CAMPAIGN_MATH_QUAT_CONVERSIONS_H
