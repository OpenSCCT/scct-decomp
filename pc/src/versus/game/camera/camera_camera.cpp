// camera_camera.cpp -- ASPlayerCam::UpdateCamera

#include "camera_level.h"

extern "C" double __cdecl log(double);
extern "C" double __cdecl pow(double, double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(log, pow, fabs)

enum {
    TRACE_Camera = 0xde,            // names invented
    TRACE_CameraTarget = 0xdf,
    TRACE_CameraBlockers = 0x100de
};

class USkeletalMeshInstance {
public:
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

class AMover : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

FVector VInterpConstantTo(const FVector &Current, const FVector &Target, FLOAT DeltaTime,
                          FLOAT Speed);
void ASMTransformVector(const FCoords &Coords, const FVector &In, FVector &Out);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    ASMTransformVector(Coords, *this, Result);
    return Result;
}

inline FLOAT appLoge(double Value) { return (FLOAT)log(Value); }
inline FLOAT appPow(double A, double B) { return (FLOAT)pow(A, B); }

// Whether Object is of a class or of one made from it. A class's product of
// primes is divisible by the prime of each class it is made from.
inline UBOOL IsKindOf(UObject *Object, UClass *SomeBase)
{
    if (!SomeBase || Object->Class == SomeBase)
        return 1;
    return Object->Class->PrimeProduct % SomeBase->Prime == 0;
}

// Whether Mode is one of the climbing camera modes. Name invented.
inline UBOOL IsClimb(BYTE Mode) { return Mode == 4 || Mode == 0x1c || Mode == 5; }

// The distance between two points. Name invented.
inline FLOAT DistanceBetween(FVector A, FVector B) { return (A - B).Size(); }

// ASPlayerCam::UpdateCamera: places the controller behind the pawn that the camera follows, at the
// distance and offset of the camera mode, and pulls it in where the level is in the way. Name
// invented.
void ASPlayerCam::UpdateCamera()
{
    FLOAT CloseupAdjust = 0.0f;
    FVector SamLocation;
    SamLocation = m_sam->Location;
    m_volSize = 0;
    INT Pitch = m_EPC->Rotation.Pitch & 0xffff;
    if (Pitch >= 0x8000)
        Pitch -= 0x10000;

    FVector Extent;
    if (m_camParam[m_camMode].useCylColl) {
        Extent.X = m_collisionRadius;
        Extent.Y = m_collisionRadius;
        Extent.Z = m_collisionHeight;
    } else {
        Extent.X = 2.0f;
        Extent.Y = 2.0f;
        Extent.Z = 2.0f;
    }

    FVector StartPos;
    if (m_fixedTarget) {
        StartPos = VInterpConstantTo(m_prevStartPos, m_fixedTargetPos, m_fixedTargetSpeed,
                                     Level->m_dT);
    } else {
        if (m_camMode != 0x22) {
            SamLocation.Z += m_sam->CollisionHeight - m_collisionHeight;
        } else {
            FCoords Bone;
            Bone = ((USkeletalMeshInstance *)m_sam->MeshInstance)->GetBoneCoords(0, 1);
            SamLocation = Bone.Origin;
            SamLocation.Z += 30.0f;
            m_SmoothDisplacement = 1;
            m_Smoothvalue = 20.0f;
        }
        if (m_SmoothDisplacement && m_Smoothvalue > 0.0f) {
            StartPos = VInterpConstantTo(m_prevStartPos, SamLocation,
                                         m_sam->Velocity.Size() + m_Smoothvalue, Level->m_dT);
            if (!m_SmoothIsAlwaysActive
                && (m_prevStartPos - SamLocation).Size()
                    <= (m_sam->Velocity.Size() + m_Smoothvalue) * Level->m_dT)
                m_SmoothDisplacement = 0;
        } else {
            StartPos = SamLocation;
        }
    }
    m_prevStartPos = StartPos;

    FRotator SamRotation = m_sam->Rotation;
    SamRotation.Roll = 0;
    FCoords SamCoords;
    SamCoords = GMath.UnitCoords / SamRotation;
    SamCoords.Origin = StartPos;
    FCoords ToSam;
    ToSam = SamCoords.Transpose();
    FVector LocalOffset = m_camParam[m_camMode].offset[m_volSize].TransformVectorBy(ToSam);
    FVector Offset;
    Offset = m_prevOffset = VInterpConstantTo(m_prevOffset, LocalOffset,
                                              m_camParam[m_camMode].offsetSpeed, Level->m_dT);

    FVector Twig(0, 0, 0);
    if (m_camParam[m_camMode].useTwig && m_volSize != 3) {
        Twig.X = m_camParam[m_camMode].twigX * (-Pitch / 16384.0f);
        Twig.Z = m_camParam[m_camMode].twigZ * (Pitch / 16384.0f);
        FRotator Yaw(0, m_EPC->Rotation.Yaw, 0);
        FCoords ToYaw = (GMath.UnitCoords / Yaw).Transpose();
        Twig = Twig.TransformVectorBy(ToYaw);
    }
    if (m_closeupDist > 0.0f && (m_volSize != 3 || m_camMode == 0x12)) {
        m_minCleanDist = m_absoluteMinDist + m_closeupDist;
        if (m_camParam[m_camMode].useCylColl && m_prevDistance < m_minCleanDist) {
            FLOAT Adjust = m_closeupHeight * ((m_minCleanDist - m_prevDistance) / m_closeupDist);
            CloseupAdjust = (1.0f - m_closeupDamping) * m_prevCloseupAdjust
                + Adjust * m_closeupDamping;
            m_prevCloseupAdjust = Adjust;
            Twig.Z += CloseupAdjust;
        } else {
            m_prevCloseupAdjust = 0.0f;
        }
    }
    Offset.X = Offset.X + Twig.X;
    Offset.Y = Offset.Y + Twig.Y;
    Offset.Z = Offset.Z + Twig.Z;

    FVector Target;
    if (m_camParam[m_camMode].useCollTarget && !m_fixedTarget) {
        FVector End;
        End = StartPos + Offset;
        Target = TraceFromTarget(StartPos, End, Extent, TRACE_CameraTarget);
    } else {
        Target = StartPos + Offset;
    }

    FLOAT VelocityZ = m_sam->Velocity.Z;
    if (m_sam->Base && IsKindOf(m_sam->Base, AMover::StaticClass()))
        VelocityZ += m_sam->Base->Velocity.Z;
    VelocityZ = (FLOAT)fabs(VelocityZ);
    if (IsClimb(m_camMode) && VelocityZ > 0.0f)
        m_prevTargetZ = FInterpConstantTo(m_prevTargetZ, Target.Z, VelocityZ + 190.0f,
                                          Level->m_dT);
    else
        m_prevTargetZ = FInterpConstantTo(m_prevTargetZ, Target.Z,
                                         m_camParam[m_camMode].targetZSpeed + VelocityZ,
                                         Level->m_dT);
    FLOAT DeltaZ = m_prevTargetZ - Target.Z;
    if (Abs(DeltaZ) > m_targetZMaxDist)
        m_prevTargetZ = (DeltaZ >= 0.0f ? m_targetZMaxDist : -m_targetZMaxDist) + Target.Z;
    Target.Z = m_prevTargetZ;

    FLOAT Speed = m_camParam[m_camMode].interSpeed;
    FLOAT Distance = m_camParam[m_camMode].Distance[m_volSize];
    FLOAT Delta = Distance - m_prevIdealDistance;
    FVector Moved = SamLocation - m_sam->m_prevPos;
    if (Abs(Delta) / Level->m_dT > Speed) {
        if (Delta >= 0.0f)
            Distance = m_prevIdealDistance
                + Min(Max(0.0f, m_EPC->Rotation.Vector() | Moved), Speed * Level->m_dT);
        else
            Distance = m_prevIdealDistance - Speed * Level->m_dT;
    }
    m_prevIdealDistance = Distance;
    if (m_camParam[m_camMode].usePitchCurve && Pitch > 0) {
        FLOAT Ratio = Clamp((FLOAT)Pitch / m_maxPitch, 0.0f, 1.0f);
        Distance *= appPow(1.0f - Ratio, appLoge(m_pitchCurveBias) / appLoge(0.5));
    }
    Delta = Distance - m_prevDistance;
    if (Abs(Delta) / Level->m_dT > m_camParam[m_camMode].interSpeed) {
        Distance = Delta >= 0.0f ? 1.0f : -1.0f;
        Distance *= Level->m_dT;
        Distance *= m_camParam[m_camMode].interSpeed;
        Distance += m_prevDistance;
    }

    FVector TraceStart;
    FVector TraceExtent;
    {
        FCheckResult Hit;
        FVector End = Target + m_EPC->Rotation.Vector() * -Distance;
        DWORD TraceFlags = TRACE_Camera;
        if (m_camParam[m_camMode].collCBInterSpeed > 0.0f)
            TraceFlags = TRACE_CameraBlockers;
        TraceStart = Target;
        FVector TraceEnd = End;
        TraceExtent = Extent;
        if (CloseupAdjust > 0.0f) {
            TraceStart.Z -= CloseupAdjust;
            TraceEnd.Z -= CloseupAdjust;
        }
        if (m_volSize == 3)
            TraceExtent = FVector(2.0f, 2.0f, 2.0f);
        if (m_camParam[m_camMode].useColl
            && !GetLevel()->SingleLineCheck(Hit, m_sam, TraceEnd, TraceStart, TraceFlags,
                                            TraceExtent)
            && (!m_fixedTarget || Hit.Time != 0.0f)) {
            FLOAT CollSpeed;
            if (Hit.Actor->bBlockCamera && !Hit.Actor->bBlockActors && !Hit.Actor->bBlockPlayers)
                CollSpeed = m_camParam[m_camMode].collCBInterSpeed;
            else
                CollSpeed = m_camParam[m_camMode].collInterSpeed;
            Delta = DistanceBetween(Hit.Location, TraceStart);
            Distance = Delta;
            Delta -= m_prevDistance;
            if (Abs(Delta) / Level->m_dT > CollSpeed) {
                Distance = Delta >= 0.0f ? 1.0f : -1.0f;
                Distance *= Level->m_dT;
                Distance *= CollSpeed;
                Distance += m_prevDistance;
            }
        }
        if (m_volSize != 3)
            Distance = Max(m_absoluteMinDist, Distance);
        FVector CamLocation;
        CamLocation = Target + m_EPC->Rotation.Vector() * -Distance;

        if (m_camMode == 4 || m_camMode == 5) {
            if (!GetLevel()->SingleLineCheck(Hit, m_sam, CamLocation, Target, TraceFlags,
                                             FVector(2.0f, 2.0f, 2.0f))) {
                Distance = DistanceBetween(Hit.Location, Target);
                CamLocation = Target + m_EPC->Rotation.Vector() * -Distance;
            }
            if (!GetLevel()->SingleLineCheck(Hit, m_sam, CamLocation, Target, TraceFlags,
                                             FVector(12.0f, 12.0f, 12.0f))) {
                Distance = DistanceBetween(Hit.Location, Target);
                CamLocation = Target + m_EPC->Rotation.Vector() * -Distance;
            }
        } else {
            if (!GetLevel()->SingleLineCheck(Hit, m_sam, CamLocation, Target, TraceFlags,
                                             FVector(12.0f, 12.0f, 12.0f))) {
                Distance = Max(m_absoluteMinDist, (Hit.Location - Target).Size());
                CamLocation = Target + m_EPC->Rotation.Vector() * -Distance;
                if (!GetLevel()->SingleLineCheck(Hit, m_sam, CamLocation, Target, TraceFlags,
                                                 FVector(12.0f, 12.0f, 12.0f))) {
                    Distance = Max(m_absoluteMinDist, (Hit.Location - Target).Size());
                    CamLocation = Target + m_EPC->Rotation.Vector() * -Distance;
                }
            }
        }
        m_prevDistance = Distance;
        UpdateView(m_EPC->Rotation);
        GetLevel()->FarMoveActor(m_EPC, CamLocation, 0, 1, 1);

        if (m_camMode == 0x21) {
            INT ViewPitch = m_EPC->Rotation.Pitch & 0xffff;
            if (ViewPitch > 0x7fff)
                ViewPitch -= 0x10000;
            UBOOL bBlocked = 0;
            if (ViewPitch < 2000) {
                GetLevel()->SingleLineCheck(Hit, m_sam, m_EPC->Location + FVector(0, 0, 20.0f),
                                            m_EPC->Location, TraceFlags, TraceExtent);
                bBlocked = Hit.Time < 1.0f;
            }
            if (bBlocked) {
                fPitchCorrectionSpeed += Level->m_dT * 3200.0f;
                if (fPitchCorrectionSpeed > 6400.0f)
                    fPitchCorrectionSpeed = 6400.0f;
            } else {
                fPitchCorrectionSpeed -= Level->m_dT * 3200.0f;
                if (fPitchCorrectionSpeed < 0.0f)
                    fPitchCorrectionSpeed = 0.0f;
            }
            if (fPitchCorrectionSpeed > 0.0f) {
                FRotator NewRotation = m_EPC->Rotation;
                NewRotation.Pitch = (INT)(NewRotation.Pitch + Level->m_dT * fPitchCorrectionSpeed);
                GetLevel()->MoveActor(m_EPC, FVector(0, 0, 0), NewRotation, Hit, 0, 0, 0, 0, 0);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_UpdateCamera(ASPlayerCam **Cameras)
{
    Cameras[0]->UpdateCamera();
    Cameras[1]->UpdateCamera();
}

// Never a unit of its own. FCoords::Transpose is recorded from actor/actor_transpose.cpp, whose
// FCoords is a class; the camera's object file declares a structure.

// The link reads the functions below as context. Other sources record them.

void NoteHit(FCheckResult &Hit);

// FCoords::Transpose
__declspec(noinline) FCoords FCoords::Transpose() const
{
    return FCoords(-Origin.TransformVectorBy(*this), FVector(XAxis.X, YAxis.X, ZAxis.X),
                   FVector(XAxis.Y, YAxis.Y, ZAxis.Y), FVector(XAxis.Z, YAxis.Z, ZAxis.Z));
}

// VInterpConstantTo and FInterpConstantTo are recorded from
// math/interpolation.cpp.
__declspec(noinline) FVector VInterpConstantTo(const FVector &Current, const FVector &Target,
                                               FLOAT DeltaTime, FLOAT Speed)
{
    FLOAT MaxStep = DeltaTime * Speed;
    FLOAT DX = Target.X - Current.X;
    FLOAT DY = Target.Y - Current.Y;
    FLOAT DZ = Target.Z - Current.Z;
    FLOAT Dist = (FLOAT)sqrt((DX * DX + DZ * DZ) + DY * DY);
    if (Dist > MaxStep) {
        FLOAT Scale = MaxStep / Dist;
        DX *= Scale;
        DY *= Scale;
        DZ *= Scale;
    }
    return FVector(Current.X + DX, Current.Y + DY, Current.Z + DZ);
}

FLOAT FInterpConstantTo(FLOAT Current, FLOAT Target, FLOAT DeltaTime, FLOAT Speed)
{
    FLOAT MaxStep = DeltaTime * Speed;
    return Current + Clamp(Target - Current, -MaxStep, MaxStep);
}

// The camera's object takes from these two bodies that neither keeps the address of the rotation or
// the vector it is passed. They are callees of the camera, not units.
// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnknown)
{
    Actor->Rotation = NewRotation;
    Actor->Location = Actor->Location + Delta;
    NoteHit(Hit);
    return bTest + bIgnorePawns + bIgnoreBases + bNoFail + bUnknown;
}

// FAKEMATCH: the original is ULevel::FarMoveActor, 0x11b4b0
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnknown)
{
    Actor->Location = Destination;
    return bTest + bNoCheck + bUnknown;
}

// Scaffolding for the link, not part of the unit.
void Driver_Transpose(FCoords *Out, const FCoords *C) { *Out = C->Transpose(); }
void Driver_VInterpConstantTo(FVector *Out, const FVector *C, const FVector *T, FLOAT A, FLOAT B)
{
    *Out = VInterpConstantTo(*C, *T, A, B);
}
