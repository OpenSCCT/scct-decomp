// sam_rotation.cpp -- AEPlayerCam: how the player turns the view around Sam
#include "../../core/app_memory.h"
#include "../../level/level.h"
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../actor/player_input.h"
#include "../../math/core_math.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/trap_mover.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "player_cam.h"

// Unk_10c07af0: the speed of the view for a setting of the mouse
float Unk_10c07af0(float Value)
{
    float Clamped = Value < 5.0f ? 5.0f : Value < 195.0f ? Value : 195.0f;

    if (Clamped > 100.0f)
        return 100.0f / (200.0f - Clamped);
    return Clamped * 0.01f;
}

// NormalizeAngle: the same angle between -32768 and 32767. The name is invented.
static inline INT NormalizeAngle(INT Angle)
{
    Angle &= 65535;
    if (Angle > 32767)
        Angle -= 65536;
    return Angle;
}

// FRotator::Normalized: the same turn with each angle between -32768 and 32767. The name is invented.
inline FRotator FRotator::Normalized() const
{
    return FRotator(NormalizeAngle(Pitch), NormalizeAngle(Yaw), NormalizeAngle(Roll));
}

// NormalizeRotation: brings each angle between -32768 and 32767. The name is invented.
static inline void NormalizeRotation(FRotator &Rotation)
{
    Rotation = Rotation.Normalized();
}

// AEPlayerCam::LinearBias: the part of a full deflection that a deflection stands for: a fixed slope up to the cut, a
// line to the full one above it. The C++ block of the script class declares it.
FLOAT AEPlayerCam::LinearBias(FLOAT strenght, FLOAT cut, FLOAT slope)
{
    if (Abs(strenght) < cut)
        return slope;
    return (cut * slope + (1.0 - cut * slope) / (1.0f - cut) * (strenght - cut)) / strenght;
}

// AEPlayerCam::UpdateRotationForSam: turns the view around Sam by the stick or the mouse, within the limits of the
// kind of camera. The C++ block of the script class declares it.
void AEPlayerCam::UpdateRotationForSam()
{
    FRotator SamRotation = m_sam->Rotation;
    if (m_camMode == ECM_HOHFUFP || m_camMode == ECM_HangOver || m_camMode == ECM_TomoeNage)
        m_EPC->Rotation.Yaw -= 32768;
    NormalizeRotation(m_EPC->Rotation);
    NormalizeRotation(SamRotation);
    FRotator NewRotation = m_EPC->Rotation;
    NewRotation.Roll = 0;
    FLOAT Turn;
    FLOAT LookUp;
    UBOOL bMouse;
    bMouse = m_EPC->aMouseX != 0.0f || m_EPC->aMouseY != 0.0f;
    if (bMouse) {
        Turn = m_EPC->aTurn;
        m_dampedTurn = Turn;
        LookUp = m_EPC->aLookUp;
        m_dampedLookUp = LookUp;
        FLOAT Strength = Clamp((FLOAT)appSqrt(Turn * Turn + LookUp * LookUp), 0.0f, 1.0f);
        FLOAT Scale = LinearBias(Strength, m_camParam[m_camMode].biasCut, m_camParam[m_camMode].biasSlope);
        Scale *= Unk_10c07af0(m_EPC->PlayerInput->MouseSensitivity);
        Turn *= Scale;
        LookUp *= Scale;
    } else {
        m_dampedTurn = DampFloat(Clamp(m_dampedTurn, -1.0f, 1.0f), Clamp(m_EPC->aTurn, -1.0f, 1.0f),
            m_camParam[m_camMode].Damping, ((AEchelonLevelInfo *)Level)->m_dT);
        m_dampedLookUp = DampFloat(Clamp(m_dampedLookUp, -1.0f, 1.0f), Clamp(m_EPC->aLookUp, -1.0f, 1.0f),
            m_camParam[m_camMode].Damping, ((AEchelonLevelInfo *)Level)->m_dT);
        Turn = m_dampedTurn;
        LookUp = m_dampedLookUp;
        FLOAT Strength = Clamp((FLOAT)appSqrt(Turn * Turn + LookUp * LookUp), 0.0f, 1.0f);
        FLOAT Scale = LinearBias(Strength, m_camParam[m_camMode].biasCut, m_camParam[m_camMode].biasSlope);
        if (m_camParam[m_camMode].alignPawn || m_camMode == ECM_HOHFP || m_camMode == ECM_RapelFP
            || m_camMode == ECM_SplitJumpFP || m_camMode == ECM_HOHFUFP || m_camMode == ECM_TeamShoulder)
            Scale *= Unk_10c07af0(m_EPC->PlayerInput->MouseSensitivity);
        Turn *= Scale;
        LookUp *= Scale;
    }
    FLOAT TurnScale = 1.0f;
    m_EPC->eventReduceCameraSpeed(TurnScale);
    if (m_forceRotation)
        TurnScale = 0.0f;
    Turn *= TurnScale;
    LookUp *= TurnScale;
    INT YawStep = (INT)(Turn * m_yawSpeed * ((AEchelonLevelInfo *)Level)->m_dT);
    INT PitchStep = (INT)-(LookUp * m_pitchSpeed * ((AEchelonLevelInfo *)Level)->m_dT);
    NewRotation.Yaw += YawStep;
    NewRotation.Pitch += PitchStep;
    INT MinPitch = m_camParam[m_camMode].minPitch;
    INT MaxPitch = m_camParam[m_camMode].maxPitch;
    INT MinYaw = m_camParam[m_camMode].minYaw;
    INT MaxYaw = m_camParam[m_camMode].maxYaw;
    INT Speed = (INT)m_constraintSpeed;
    if (m_camMode == ECM_SplitJumpEEV || m_camMode == ECM_DoorPeekRight || m_camMode == ECM_DoorPeekLeft)
        Speed *= 4;
    if (m_sam->m_topHanging || m_sam->m_topClimbing) {
        for (INT i = 0; i < m_sam->Touching.Num(); i++) {
            AActor *Other = m_sam->Touching(i);
            if (Other && Other->Owner && Other->Owner->IsA(AETrapMover::StaticClass())) {
                AETrapMover *Trap = (AETrapMover *)Other->Owner;
                if (Trap->KeyNum == 0) {
                    Speed = (INT)(Speed * 2.0f);
                    MinPitch = 0;
                    MaxPitch = 0;
                    MinYaw = -12000;
                    MaxYaw = 12000;
                    break;
                }
            }
        }
    }
    if (m_EPC->bPeeking && m_sam->IsMirrorAnim()) {
        INT Swapped = MinYaw;
        MinYaw = -MaxYaw;
        MaxYaw = -Swapped;
    }
    if (m_abMaxPitch)
        MaxPitch = m_abMaxPitch;
    static FName NarrowGap(L"s_NarrowGap", FNAME_Intrinsic);
    static FName SideToWall(L"s_SideToWall", FNAME_Intrinsic);
    if (m_camMode == ECM_Walking) {
        if (m_sam->eCTEMode > 0 || (m_sam->bIsCrouched && m_EPC->IsInState(SideToWall)))
            MaxPitch = 7000;
        if (m_sam->bIsCrouched && m_EPC->IsInState(NarrowGap))
            MaxPitch = 1000;
    }
    if (m_camParam[m_camMode].useAngles) {
        FRotator Delta(NewRotation.Pitch - SamRotation.Pitch, NewRotation.Yaw - SamRotation.Yaw, 0);
        Delta.Pitch = NormalizeAngle(Delta.Pitch);
        if (Delta.Pitch < MinPitch)
            Delta.Pitch = DampInt(NormalizeAngle(Delta.Pitch - PitchStep), MinPitch, Speed, ((AEchelonLevelInfo *)Level)->m_dT);
        else if (Delta.Pitch > MaxPitch)
            Delta.Pitch = DampInt(NormalizeAngle(Delta.Pitch - PitchStep), MaxPitch, Speed, ((AEchelonLevelInfo *)Level)->m_dT);
        Delta.Yaw = NormalizeAngle(Delta.Yaw);
        if (Delta.Yaw < MinYaw)
            Delta.Yaw = DampInt(NormalizeAngle(Delta.Yaw - YawStep), MinYaw, Speed, ((AEchelonLevelInfo *)Level)->m_dT);
        else if (Delta.Yaw > MaxYaw)
            Delta.Yaw = DampInt(NormalizeAngle(Delta.Yaw - YawStep), MaxYaw, Speed, ((AEchelonLevelInfo *)Level)->m_dT);
        NewRotation = SamRotation + Delta;
        NewRotation.Roll = 0;
    } else {
        NewRotation.Pitch = NormalizeAngle(NewRotation.Pitch);
        NewRotation.Pitch = Max(m_minPitch, NewRotation.Pitch);
        NewRotation.Pitch = Min(m_maxPitch, NewRotation.Pitch);
    }
    if (m_camParam[m_camMode].alignPawn) {
        if (bMouse)
            m_sam->RotateTowardsRotator(NewRotation,
                (INT)(Abs(NewRotation.Yaw - SamRotation.Yaw) / ((AEchelonLevelInfo *)Level)->m_dT), 0.0f);
        else
            m_sam->RotateTowardsRotator(NewRotation, 0, 0.0f);
    }
    if (m_camMode == ECM_HOHFUFP || m_camMode == ECM_HangOver || m_camMode == ECM_TomoeNage)
        NewRotation.Yaw += 32768;
    if (m_forceRotation) {
        NewRotation.Yaw = InterpolateRotatorValue(((AEchelonLevelInfo *)Level)->m_dT * 40000.0f, NewRotation.Yaw,
            m_targetRotation.Yaw);
        NewRotation.Pitch = InterpolateRotatorValue(((AEchelonLevelInfo *)Level)->m_dT * 40000.0f,
            NewRotation.Pitch, m_targetRotation.Pitch);
    }
    UpdateView(NewRotation, 0);
}
