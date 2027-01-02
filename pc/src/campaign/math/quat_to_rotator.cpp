// quat_to_rotator.cpp -- a quaternion as a rotator
#include "quat_conversions.h"
#include "app_math.h"

// QuatToUnrolledRotator: the turn of a quaternion as a rotator. Straight up and straight down keep their roll and have
// yaw 0. The name is invented.
FRotator QuatToUnrolledRotator(const FQuat &Quat)
{
    FRotator Rotation;
    FLOAT Yaw, Pitch, Roll;
    FLOAT SinYaw = 2.f * (Quat.Y * Quat.W + Quat.X * Quat.Z);
    FLOAT SinPitch = 2.f * (Quat.X * Quat.W - Quat.Y * Quat.Z);
    FLOAT CosYaw = 1.f - 2.f * (Quat.X * Quat.X + Quat.Y * Quat.Y);
    FLOAT CosPitch = appSqrt(SinYaw * SinYaw + CosYaw * CosYaw);
    if (Abs(CosPitch) < 0.0001) {
        Yaw = 0.f;
        FLOAT CosRoll = 1.f - 2.f * (Quat.Y * Quat.Y + Quat.Z * Quat.Z);
        FLOAT SinRoll = 2.f * (Quat.Z * Quat.W - Quat.X * Quat.Y);
        Pitch = appAtan2(SinPitch, CosPitch);
        Roll = appAtan2(SinRoll, CosRoll);
    } else {
        FLOAT SinRoll = 2.f * (Quat.Z * Quat.W + Quat.X * Quat.Y);
        FLOAT CosRoll = 1.f - 2.f * (Quat.X * Quat.X + Quat.Z * Quat.Z);
        Yaw = appAtan2(SinYaw, CosYaw);
        Pitch = appAtan2(SinPitch, CosPitch);
        Roll = appAtan2(SinRoll, CosRoll);
    }
    Rotation.Yaw = (INT)(Yaw * 10430.219f);
    Rotation.Pitch = (INT)(Pitch * 10430.219f);
    Rotation.Roll = (INT)(Roll * 10430.219f);
    Rotation = Rotation.Normalized();
    return Rotation;
}
