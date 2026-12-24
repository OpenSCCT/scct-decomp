// instance_aim.cpp -- how a USkeletalMeshInstance turns its upper body towards something
#include "skeletal_mesh.h"
#include "../math/app_math.h"

// AlignQuat: turns the sign of a quaternion, so that the way between the two is the short one. The name is invented.
void AlignQuat(FQuat &Q, const FQuat &Other)
{
    FLOAT DiffX = Q.X - Other.X;
    FLOAT DiffY = Q.Y - Other.Y;
    FLOAT DiffZ = Q.Z - Other.Z;
    FLOAT DiffW = Q.W - Other.W;
    FLOAT SumX = Q.X + Other.X;
    FLOAT SumY = Q.Y + Other.Y;
    FLOAT SumZ = Q.Z + Other.Z;
    FLOAT SumW = Q.W + Other.W;
    if (DiffX * DiffX + DiffY * DiffY + DiffZ * DiffZ + DiffW * DiffW
        > SumX * SumX + SumY * SumY + SumZ * SumZ + SumW * SumW) {
        Q.X = -Q.X;
        Q.Y = -Q.Y;
        Q.Z = -Q.Z;
        Q.W = -Q.W;
    }
}

// USkeletalMeshInstance::ReturnAimAngle: brings an angle nearer to zero. The name is invented.
void USkeletalMeshInstance::ReturnAimAngle(FLOAT &Angle)
{
    if (Angle > 0.f)
        Angle = Max(0.f, Angle - AimReturnSpeed * AimDeltaTime);
    else if (Angle < 0.f)
        Angle = Min(0.f, Angle + AimReturnSpeed * AimDeltaTime);
}

// USkeletalMeshInstance::ReturnAimAngles: brings two angles nearer to zero so that both arrive together. The name is
// invented.
void USkeletalMeshInstance::ReturnAimAngles(FLOAT &Yaw, FLOAT &Pitch)
{
    FLOAT YawSpeed = AimReturnSpeed;
    FLOAT PitchSpeed = AimReturnSpeed;
    if (Yaw != 0.f && Pitch != 0.f) {
        FLOAT Ratio = Yaw / Pitch;
        if (Abs(Ratio) > 1.f)
            PitchSpeed = Abs(AimReturnSpeed / Ratio);
        else
            YawSpeed = Abs(Ratio * AimReturnSpeed);
    }
    if (Yaw > 0.f)
        Yaw = Max(0.f, Yaw - YawSpeed * AimDeltaTime);
    else if (Yaw < 0.f)
        Yaw = Min(0.f, Yaw + YawSpeed * AimDeltaTime);
    if (Pitch > 0.f)
        Pitch = Max(0.f, Pitch - PitchSpeed * AimDeltaTime);
    else if (Pitch < 0.f)
        Pitch = Min(0.f, Pitch + PitchSpeed * AimDeltaTime);
}

// USkeletalMeshInstance::UpdateAimPitch: moves the pitch towards the target. The name is invented.
void USkeletalMeshInstance::UpdateAimPitch(FLOAT Weight, FLOAT Speed, FLOAT &Pitch)
{
    FLOAT Delta = appAsin(Clamp(AimTarget.Z, -1.f, 1.f));
    Delta *= Weight;
    Delta -= Pitch;
    FLOAT MaxDelta = Speed * AimDeltaTime;
    Delta = Clamp(Delta, -MaxDelta, MaxDelta);
    Pitch = Clamp(Pitch + Delta, Weight * AimMinPitch, Weight * AimMaxPitch);
}

// USkeletalMeshInstance::UpdateAimYaw: moves the yaw towards the target. The name is invented.
void USkeletalMeshInstance::UpdateAimYaw(FLOAT Weight, FLOAT Speed, FLOAT &Yaw)
{
    FVector Forward = AimForward;
    Forward.Z = 0;
    Forward = Forward.SafeNormal();
    FVector Target = AimTarget;
    Target.Z = 0;
    Target = Target.SafeNormal();
    FLOAT Angle = appAcos(Clamp(Forward | Target, -1.f, 1.f));
    if ((Forward ^ Target).Z > 0.f)
        Angle = -Angle;
    FLOAT Delta = Angle * Weight - Yaw;
    FLOAT MaxDelta = Speed * AimDeltaTime;
    Delta = Clamp(Delta, -MaxDelta, MaxDelta);
    Yaw = Clamp(Yaw + Delta, Weight * AimMinYaw, Weight * AimMaxYaw);
}

// USkeletalMeshInstance::UpdateAimYawAndPitch: turns a pair of angles towards the target so that both arrive together. The
// name is invented.
void USkeletalMeshInstance::UpdateAimYawAndPitch(FLOAT Weight, FLOAT Speed, FLOAT &Yaw, FLOAT &Pitch)
{
    FLOAT YawSpeed = Speed;
    FLOAT PitchSpeed = Speed;
    FLOAT PitchDelta = appAsin(Clamp(AimTarget.Z, -1.f, 1.f));
    PitchDelta *= Weight;
    PitchDelta -= Pitch;
    FVector Forward = AimForward;
    Forward.Z = 0;
    Forward = Forward.SafeNormal();
    FVector Target = AimTarget;
    Target.Z = 0;
    Target = Target.SafeNormal();
    FLOAT Angle = appAcos(Clamp(Forward | Target, -1.f, 1.f));
    if ((Forward ^ Target).Z > 0.f)
        Angle = -Angle;
    FLOAT YawDelta = Angle * Weight - Yaw;
    if (PitchDelta != 0.f && YawDelta != 0.f) {
        FLOAT Ratio = YawDelta / PitchDelta;
        if (Abs(Ratio) > 1.f)
            PitchSpeed = Abs(Speed / Ratio);
        else
            YawSpeed = Abs(Ratio * Speed);
    }
    FLOAT MaxDelta = YawSpeed * AimDeltaTime;
    YawDelta = Clamp(YawDelta, -MaxDelta, MaxDelta);
    Yaw = Clamp(Yaw + YawDelta, Weight * AimMinYaw, Weight * AimMaxYaw);
    MaxDelta = PitchSpeed * AimDeltaTime;
    PitchDelta = Clamp(PitchDelta, -MaxDelta, MaxDelta);
    Pitch = Clamp(Pitch + PitchDelta, Weight * AimMinPitch, Weight * AimMaxPitch);
}

// USkeletalMeshInstance::TurnBoneAboutYawAxis: turns a bone about the axis of the yaw. The name is invented.
void USkeletalMeshInstance::TurnBoneAboutYawAxis(INT BoneIndex, FLOAT Angle)
{
    FCoords Coords = MeshCoords(BoneIndex).Transpose();
    Coords.RotateAboutAxis(AimYawAxis, Angle);
    Coords = Coords.Transpose();
    MeshCoords(BoneIndex).XAxis = Coords.XAxis;
    MeshCoords(BoneIndex).YAxis = Coords.YAxis;
    MeshCoords(BoneIndex).ZAxis = Coords.ZAxis;
}

// USkeletalMeshInstance::TurnBoneAboutUpAxis: turns a bone about the axis that points up. The name is invented.
void USkeletalMeshInstance::TurnBoneAboutUpAxis(INT BoneIndex, FLOAT Angle)
{
    FCoords Coords = MeshCoords(BoneIndex).Transpose();
    Coords.RotateAboutAxis(FVector(0, 0, 1), Angle);
    Coords = Coords.Transpose();
    MeshCoords(BoneIndex).XAxis = Coords.XAxis;
    MeshCoords(BoneIndex).YAxis = Coords.YAxis;
    MeshCoords(BoneIndex).ZAxis = Coords.ZAxis;
}

// USkeletalMeshInstance::TurnBoneYawUp: turns a bone about both axes. The name is invented.
void USkeletalMeshInstance::TurnBoneYawUp(INT BoneIndex, FLOAT YawAngle, FLOAT UpAngle)
{
    FCoords Coords = MeshCoords(BoneIndex).Transpose();
    Coords.RotateAboutAxis(AimYawAxis, YawAngle);
    Coords.RotateAboutAxis(FVector(0, 0, 1), UpAngle);
    Coords = Coords.Transpose();
    MeshCoords(BoneIndex).XAxis = Coords.XAxis;
    MeshCoords(BoneIndex).YAxis = Coords.YAxis;
    MeshCoords(BoneIndex).ZAxis = Coords.ZAxis;
}

// USkeletalMeshInstance::TurnBoneRollPitch: turns a bone about the axis of the roll and one across both. The name is invented.
void USkeletalMeshInstance::TurnBoneRollPitch(INT BoneIndex, FLOAT RollAngle, FLOAT PitchAngle)
{
    FCoords Coords = MeshCoords(BoneIndex).Transpose();
    const FVector &Roll = AimRollAxis;
    Coords.RotateAboutAxis(Roll, RollAngle);
    Coords.RotateAboutAxis(Roll ^ AimYawAxis, PitchAngle);
    Coords = Coords.Transpose();
    MeshCoords(BoneIndex).XAxis = Coords.XAxis;
    MeshCoords(BoneIndex).YAxis = Coords.YAxis;
    MeshCoords(BoneIndex).ZAxis = Coords.ZAxis;
}

// USkeletalMeshInstance::TurnBoneRollPitch2: the same as TurnBoneRollPitch, for another bone of its caller. The name is invented.
void USkeletalMeshInstance::TurnBoneRollPitch2(INT BoneIndex, FLOAT RollAngle, FLOAT PitchAngle)
{
    FCoords Coords = MeshCoords(BoneIndex).Transpose();
    const FVector &Roll = AimRollAxis;
    Coords.RotateAboutAxis(Roll, RollAngle);
    Coords.RotateAboutAxis(Roll ^ AimYawAxis, PitchAngle);
    Coords = Coords.Transpose();
    MeshCoords(BoneIndex).XAxis = Coords.XAxis;
    MeshCoords(BoneIndex).YAxis = Coords.YAxis;
    MeshCoords(BoneIndex).ZAxis = Coords.ZAxis;
}

// USkeletalMeshInstance::TurnBone: turns a bone about any axis. The name is invented.
void USkeletalMeshInstance::TurnBone(INT BoneIndex, FVector Axis, FLOAT Angle)
{
    FCoords Coords = MeshCoords(BoneIndex).Transpose();
    Coords.RotateAboutAxis(Axis, Angle);
    Coords = Coords.Transpose();
    MeshCoords(BoneIndex).XAxis = Coords.XAxis;
    MeshCoords(BoneIndex).YAxis = Coords.YAxis;
    MeshCoords(BoneIndex).ZAxis = Coords.ZAxis;
}

// USkeletalMeshInstance::UpdateAim: moves the angles of the way of aiming that is in use and lets the others return. The name
// is invented.
void USkeletalMeshInstance::UpdateAim()
{
    if (!AimFlags) {
        ReturnAimAngles(AimYaw1, AimPitch1);
        ReturnAimAngle(AimRoll);
        ReturnAimAngles(AimPitch2, AimYaw2);
        ReturnAimAngles(AimYaw3, AimPitch3);
        ReturnAimAngles(AimYaw4, AimPitch4);
        ReturnAimAngles(AimYaw5, AimPitch5);
    } else if (AimFlags & 1) {
        UpdateAimYawAndPitch(0.7f, AimSpeed, AimYaw1, AimPitch1);
        ReturnAimAngle(AimRoll);
        ReturnAimAngles(AimPitch2, AimYaw2);
        ReturnAimAngles(AimYaw3, AimPitch3);
        ReturnAimAngles(AimYaw4, AimPitch4);
        ReturnAimAngles(AimYaw5, AimPitch5);
    } else if (AimFlags & 2) {
        ReturnAimAngles(AimYaw1, AimPitch1);
        UpdateAimPitch(0.9f, AimSpeed, AimRoll);
        ReturnAimAngles(AimPitch2, AimYaw2);
        ReturnAimAngles(AimYaw3, AimPitch3);
        ReturnAimAngles(AimYaw4, AimPitch4);
        ReturnAimAngles(AimYaw5, AimPitch5);
    } else if (AimFlags & 4) {
        ReturnAimAngles(AimYaw1, AimPitch1);
        ReturnAimAngles(AimYaw3, AimPitch3);
        ReturnAimAngle(AimRoll);
        FVector Target = AimTarget;
        Target.Z = 0;
        Target = Target.SafeNormal();
        FVector Forward = AimForward;
        Forward.Z = 0;
        Forward = Forward.SafeNormal();
        FLOAT MaxDelta = AimSpeed * AimDeltaTime;
        FVector Side;
        Side = AimForward ^ FVector(0.f, 0.f, 1.f);
        FLOAT Pitch;
        if ((Target ^ AimForward).Z > 0.f)
            Pitch = AimMinPitch;
        else {
            Side = -Side;
            Pitch = AimMaxPitch;
        }
        AimPitch2 = Clamp(Clamp(Pitch - AimPitch2, -MaxDelta, MaxDelta) + AimPitch2, AimMinPitch, AimMaxPitch);
        Side = Side.SafeNormal();
        FLOAT Angle = AngleOfCosine(Side | Target);
        Forward = Side ^ Target;
 if (Forward.Z > 0.f)
            Angle = -Angle;
        AimYaw2 = Clamp(Clamp(Angle - AimYaw2, -MaxDelta, MaxDelta) + AimYaw2, AimMinYaw, AimMaxYaw);
        ReturnAimAngles(AimYaw4, AimPitch4);
        ReturnAimAngles(AimYaw5, AimPitch5);
    } else if (AimFlags & 0x200) {
        ReturnAimAngles(AimYaw1, AimPitch1);
        ReturnAimAngle(AimRoll);
        ReturnAimAngles(AimPitch2, AimYaw2);
        AimYaw3 = 0;
        AimPitch3 = 0;
        ReturnAimAngles(AimYaw4, AimPitch4);
        ReturnAimAngles(AimYaw5, AimPitch5);
    } else if (AimFlags & 8) {
        ReturnAimAngles(AimYaw1, AimPitch1);
        ReturnAimAngle(AimRoll);
        ReturnAimAngles(AimPitch2, AimYaw2);
        ReturnAimAngles(AimYaw3, AimPitch3);
        UpdateAimYawAndPitch(0.9f, AimSpeed, AimYaw4, AimPitch4);
        ReturnAimAngles(AimYaw5, AimPitch5);
    } else if (AimFlags & 0x10) {
        ReturnAimAngles(AimYaw1, AimPitch1);
        ReturnAimAngle(AimRoll);
        ReturnAimAngles(AimPitch2, AimYaw2);
        ReturnAimAngles(AimYaw3, AimPitch3);
        ReturnAimAngles(AimYaw4, AimPitch4);
        UpdateAimYawAndPitch(0.85f, AimSpeed, AimYaw5, AimPitch5);
    } else if (AimFlags & 0x20 || AimFlags & 0x40 || AimFlags & 0x80 || AimFlags & 0x100) {
        ReturnAimAngles(AimYaw1, AimPitch1);
        ReturnAimAngle(AimRoll);
        ReturnAimAngles(AimPitch2, AimYaw2);
        ReturnAimAngles(AimYaw3, AimPitch3);
        ReturnAimAngles(AimYaw4, AimPitch4);
        ReturnAimAngles(AimYaw5, AimPitch5);
    }
    AimFlags = 0;
}

// USkeletalMeshInstance::AimAt: what the upper body is to look at, how far it may turn and which bones turn. The flags and
// the name are invented.
void USkeletalMeshInstance::AimAt(DWORD Flags, const FVector &Target, const FVector &Forward, FLOAT MinYaw, FLOAT MaxYaw,
                                  FLOAT MinPitch, FLOAT MaxPitch)
{
    DWORD NewFlags = Flags;
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    if (AimFlags & 0x20)
        NewFlags |= 0x20;
    if (AimFlags & 0x40)
        NewFlags |= 0x40;
    if (AimFlags & 0x80)
        NewFlags |= 0x80;
    if (AimFlags & 0x100)
        NewFlags |= 0x100;
    if (NewFlags & 0x20)
        AimFlags |= NewFlags;
    else if (NewFlags & 0x40)
        AimFlags |= NewFlags;
    else if (NewFlags & 0x80)
        AimFlags |= NewFlags;
    else if (NewFlags & 0x100)
        AimFlags |= NewFlags;
    else
        AimFlags = NewFlags;
    if (AimedBones.Num()) {
        if (NewFlags & 8) {
            AimedBones(Mesh->AimBone4).bAimed = 1;
            AimedBones(Mesh->AimBone3).bAimed = 1;
            AimTarget = Target;
            AimForward = Forward;
            AimMinYaw = DegreesToRadians(MinYaw);
            AimMaxYaw = DegreesToRadians(MaxYaw);
            AimMinPitch = DegreesToRadians(MinPitch);
            AimMaxPitch = DegreesToRadians(MaxPitch);
        } else if (NewFlags & 5 || NewFlags & 0x200) {
            AimedBones(Mesh->AimBone3).bAimed = 1;
            AimedBones(Mesh->AimBone9).bAimed = 1;
            AimedBones(Mesh->AimBone10).bAimed = 1;
            AimTarget = Target;
            AimForward = Forward;
            AimMinYaw = DegreesToRadians(MinYaw);
            AimMaxYaw = DegreesToRadians(MaxYaw);
            AimMinPitch = DegreesToRadians(MinPitch);
            AimMaxPitch = DegreesToRadians(MaxPitch);
        } else if (NewFlags & 0x12) {
            AimedBones(Mesh->AimBone1).bAimed = 1;
            AimedBones(Mesh->AimBone2).bAimed = 1;
            AimTarget = Target;
            AimForward = Forward;
            AimMinYaw = DegreesToRadians(MinYaw);
            AimMaxYaw = DegreesToRadians(MaxYaw);
            AimMinPitch = DegreesToRadians(MinPitch);
            AimMaxPitch = DegreesToRadians(MaxPitch);
        }
        if (AimFlags & 0x20)
            AimedBones(Mesh->AimBone5).bAimed = 1;
        if (AimFlags & 0x40)
            AimedBones(Mesh->AimBone6).bAimed = 1;
        if (AimFlags & 0x80)
            AimedBones(Mesh->AimBone8).bAimed = 1;
        if (AimFlags & 0x100)
            AimedBones(Mesh->AimBone7).bAimed = 1;
    }
}
