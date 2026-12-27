// player_cam.cpp -- the camera that follows the player: where it stands, what it collides with,
// how it turns

#include "level.h"
#include "../objects/actor_layout.h"
#include "../objects/objects_globals.h"

// ASPlayerCam::TraceFromTarget: how far a box of size Extent gets from Start on its way to End. The
// pawn that the camera follows does not stop it. Name invented.
__declspec(noinline) FVector ASPlayerCam::TraceFromTarget(const FVector &Start,
                                                          const FVector &End,
                                                          const FVector &Extent,
                                                          DWORD TraceFlags)
{
    FCheckResult Hit;
    if (!GetLevel()->SingleLineCheck(Hit, m_sam, End, Start, TraceFlags & ~TRACE_Pawns,
                                     Extent))
        return Hit.Location;
    return End;
}

// ASPlayerCam::UpdateView: turns the controller to Rot with the camera's hit roll, shake and tilt
// added. The hit roll fades out; a shake or tilt that has reached its target swings back to the
// other side by less.
void ASPlayerCam::UpdateView(FRotator Rot)
{
    if (m_hitRoll) {
        Rot.Roll = m_hitRoll;
        m_hitRoll = (INT)FInterpConstantTo(m_hitRoll, 0, m_hitFadeOut, Level->m_dT);
    }
    if (m_shakeRoll || m_shakeTargetRoll) {
        Rot.Roll = m_shakeRoll;
        if (m_shakeRoll == m_shakeTargetRoll)
            m_shakeTargetRoll = (INT)-FInterpConstantTo(m_shakeTargetRoll, 0, m_shakeFadeOut, Level->m_dT);
        m_shakeRoll = (INT)FInterpConstantTo(m_shakeRoll, m_shakeTargetRoll, m_shakeSpeed,
                                             Level->m_dT);
    }
    if (m_tiltPitch || m_tiltTargetPitch) {
        Rot.Pitch += m_tiltPitch;
        if (m_tiltPitch == m_tiltTargetPitch)
            m_tiltTargetPitch = (INT)-FInterpConstantTo(m_tiltTargetPitch, 0, m_tiltFadeOut, Level->m_dT);
        m_tiltPitch = (INT)FInterpConstantTo(m_tiltPitch, m_tiltTargetPitch, m_tiltSpeed,
                                             Level->m_dT);
    }
    FCheckResult Hit(1.0f);
    GetLevel()->MoveActor(m_EPC, GMath_Zero, Rot, Hit, 0, 0, 0, 0, 0);
}

// ASPlayerCam::execUpdateView
void ASPlayerCam::execUpdateView(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(Rot);
    P_FINISH;
    UpdateView(Rot);
}

enum { ECM_MAX = 35 };

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// ASPlayerCam::execInitCameraSettings: loads the parameters of every camera mode
void ASPlayerCam::execInitCameraSettings(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    memset(CameraLoaded, 0, sizeof(CameraLoaded));
    memset(CameraLoading, 0, sizeof(CameraLoading));
    for (INT Mode = 0; Mode < ECM_MAX; Mode++)
        LoadCameraParameters(Mode);
}

// ASPlayerCam::execSetMode: changes the camera mode and keeps a distance for the way back
void ASPlayerCam::execSetMode(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Mode);
    P_FINISH;
    if (m_camMode == Mode)
        return;
    if (m_camMode == ECM_MAX - 1)
        m_SmoothDisplacement = 1;
    if (!((m_camMode == 0 && Mode == 2) || (m_camMode == 1 && Mode == 3))) {
        if (m_camParam[m_camMode].useColl && !m_camParam[Mode].useColl)
            m_prevIdealDistance = m_prevDistance;
        else
            m_prevIdealDistance = m_camParam[Mode].Distance[m_volSize];
    }
    m_camMode = Mode;
}

enum ECamMode {
    ECM_Walking,
    ECM_WalkingCr,
    ECM_Running,
    ECM_RunningCr,
    ECM_SecondPerson,
    ECM_SecondPersonCr,
    ECM_Grab,
    ECM_GrabFP,
    ECM_Carry,
    ECM_CarryCr,
    ECM_Throw,
    ECM_ThrowCr,
    ECM_Sniping,
    ECM_HSphere,
    ECM_FSphere,
    ECM_HOH,
    ECM_HOHFU,
    ECM_HOHFP,
    ECM_BTW,
    ECM_BTWPeakLeft,
    ECM_BTWPeakRight,
    ECM_BTWLeftFP,
    ECM_BTWRightFP,
    ECM_Rapel,
    ECM_RapelFP,
    ECM_DoorPeekRight,
    ECM_DoorPeekLeft,
    ECM_SplitJump,
    ECM_SplitJumpFP,
    ECM_FirstPerson,
    ECM_OnLedge,
    ECM_HOHFPHanged,
    ECM_OnLadder,
    ECM_NoTargetCol,
    ECM_SmoothTransitionCentered
};

// ASPlayerCam::GetCamModeStringFromEnum: the name of a camera mode
FString ASPlayerCam::GetCamModeStringFromEnum(INT Mode)
{
    if (Mode == ECM_Walking)
        return FString(L"ECM_Walking");
    if (Mode == ECM_WalkingCr)
        return FString(L"ECM_WalkingCr");
    if (Mode == ECM_Running)
        return FString(L"ECM_Running");
    if (Mode == ECM_RunningCr)
        return FString(L"ECM_RunningCr");
    if (Mode == ECM_SecondPerson)
        return FString(L"ECM_SecondPerson");
    if (Mode == ECM_SecondPersonCr)
        return FString(L"ECM_SecondPersonCr");
    if (Mode == ECM_Grab)
        return FString(L"ECM_Grab");
    if (Mode == ECM_GrabFP)
        return FString(L"ECM_GrabFP");
    if (Mode == ECM_Carry)
        return FString(L"ECM_Carry");
    if (Mode == ECM_CarryCr)
        return FString(L"ECM_CarryCr");
    if (Mode == ECM_Throw)
        return FString(L"ECM_Throw");
    if (Mode == ECM_ThrowCr)
        return FString(L"ECM_ThrowCr");
    if (Mode == ECM_Sniping)
        return FString(L"ECM_Sniping");
    if (Mode == ECM_HSphere)
        return FString(L"ECM_HSphere");
    if (Mode == ECM_FSphere)
        return FString(L"ECM_FSphere");
    if (Mode == ECM_HOH)
        return FString(L"ECM_HOH");
    if (Mode == ECM_HOHFU)
        return FString(L"ECM_HOHFU");
    if (Mode == ECM_HOHFP)
        return FString(L"ECM_HOHFP");
    if (Mode == ECM_BTW)
        return FString(L"ECM_BTW");
    if (Mode == ECM_BTWPeakLeft)
        return FString(L"ECM_BTWPeakLeft");
    if (Mode == ECM_BTWPeakRight)
        return FString(L"ECM_BTWPeakRight");
    if (Mode == ECM_BTWLeftFP)
        return FString(L"ECM_BTWLeftFP");
    if (Mode == ECM_BTWRightFP)
        return FString(L"ECM_BTWRightFP");
    if (Mode == ECM_Rapel)
        return FString(L"ECM_Rapel");
    if (Mode == ECM_RapelFP)
        return FString(L"ECM_RapelFP");
    if (Mode == ECM_DoorPeekRight)
        return FString(L"ECM_DoorPeekRight");
    if (Mode == ECM_DoorPeekLeft)
        return FString(L"ECM_DoorPeekLeft");
    if (Mode == ECM_SplitJump)
        return FString(L"ECM_SplitJump");
    if (Mode == ECM_SplitJumpFP)
        return FString(L"ECM_SplitJumpFP");
    if (Mode == ECM_FirstPerson)
        return FString(L"ECM_FirstPerson");
    if (Mode == ECM_OnLedge)
        return FString(L"ECM_OnLedge");
    if (Mode == ECM_HOHFPHanged)
        return FString(L"ECM_HOHFPHanged");
    if (Mode == ECM_OnLadder)
        return FString(L"ECM_OnLadder");
    if (Mode == ECM_NoTargetCol)
        return FString(L"ECM_NoTargetCol");
    if (Mode == ECM_SmoothTransitionCentered)
        return FString(L"ECM_SmoothTransitionCentered");
    return FString(L"");
}

// ASPlayerCam::execSGetCamModeStringFromEnum
void ASPlayerCam::execSGetCamModeStringFromEnum(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Mode);
    P_FINISH;
    *(FString *)Result = GetCamModeStringFromEnum(Mode);
}

extern "C" int __cdecl abs(int Value);

// How far to turn towards an angle that is Delta away when a step is at most Step. Name invented.
__forceinline INT StepTo(INT Delta, FLOAT Step)
{
    Delta = (INT)(Delta > Step ? Step : Delta);
    Delta = (INT)(Delta < -Step ? -Step : Delta);
    return abs(Delta);
}

// ASPlayerCam::SmoothAngle: the angle that lies between Current and Target after DeltaTime, the
// short way round. Name invented.
INT ASPlayerCam::SmoothAngle(INT Current, INT Target, FLOAT Speed, FLOAT DeltaTime)
{
    FLOAT Step = Speed * DeltaTime;
    Current &= 0xffff;
    Target &= 0xffff;
    if (!m_SmoothIsAlwaysActive && Target == Current)
        m_SmoothDisplacement = 0;
    if (Target > Current) {
        if (Target - Current > 0x7fff) {
            Target = StepTo(Current - Target + 0x10000, Step);
            goto TurnBack;
        }
        Target = (Current + StepTo(Target - Current, Step)) & 0xffff;
    } else if (Current > Target) {
        if (Current - Target > 0x7fff)
            return (Current + StepTo(Target - Current + 0x10000, Step)) & 0xffff;
        Target = StepTo(Current - Target, Step);
        goto TurnBack;
    }
    return Target;

TurnBack:
    return (Current - Target) & 0xffff;
}

class UMesh {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class UMeshInstance {
public:
    INT MatchRefBone(FName Name);
    FCoords GetBoneCoords(DWORD Bone, DWORD bUnknown);
};

// ASPlayerCam::GetControllerView: the view from the controller's pawn: from the bone that the
// camera is attached to, or from its eyes. Name invented.
void ASPlayerCam::GetControllerView(FVector &OutLocation, FRotator &OutRotation)
{
    if (m_EPC && m_EPC->Pawn) {
        if (m_bAttachToBone) {
            m_EPC->Pawn->Mesh->MeshGetInstance(m_EPC->Pawn);
            INT Bone = m_EPC->Pawn->MeshInstance->MatchRefBone(m_parentBone);
            FCoords BoneCoords =
                m_EPC->Pawn->MeshInstance->GetBoneCoords(Bone < 0 ? 0 : Bone, 0);
            FCoords ViewCoords;
            ViewCoords.XAxis = -BoneCoords.YAxis;
            ViewCoords.YAxis = -BoneCoords.ZAxis;
            ViewCoords.ZAxis = BoneCoords.XAxis;
            OutRotation = ViewCoords.OrthoRotation();
            FVector Position = BoneCoords.Origin;
            OutLocation = Position;
            if (m_EPC->SPawnType == 0)
                OutLocation += FVector(0, 0, 15);
            else
                m_EPC->Rotation = OutRotation;
            FCoords Coords = GMath.UnitCoords / OutRotation;
            Coords = GMath.UnitCoords * Coords;
            Coords.Origin = GMath_Zero;
            OutLocation += m_vRelativeLocation.TransformPointBy(Coords);
        } else {
            OutRotation = m_EPC->Rotation;
            OutRotation.Roll = 0;
            OutLocation += FVector(0, 0, m_EPC->Pawn->EyeHeight) + m_EPC->Pawn->WalkBob;
            UpdateView(OutRotation);
        }
        OutLocation += m_EPC->ShakeOffset;
        if (m_SmoothDisplacement && m_Smoothvalue > 0.0f)
            OutRotation.Yaw = SmoothAngle(m_PrevRotation.Yaw, OutRotation.Yaw, m_Smoothvalue,
                                          Level->m_dT);
        m_PrevRotation = OutRotation;
        if (DebugCamMode != 1)
            vFixedPos = OutLocation;
    }
}

// ASPlayerCam::GetView: where the camera is and where it looks. The introduction cinematic moves
// the camera itself. Name invented.
__declspec(noinline) void ASPlayerCam::GetView(FVector &OutLocation, FRotator &OutRotation)
{
    if (DebugCamMode == 1 && m_EPC->SPawnType == 1)
        GetDebugView(0, OutLocation, OutRotation, 0);
    else if (StateFrame->StateNode->GetFName() != NAME_s_IntroCinematic)
        GetControllerView(OutLocation, OutRotation);
}

// Scaffolding for the link, not part of the units.
void Driver_TraceFromTarget(ASPlayerCam *Camera, FVector *Points, DWORD Flags)
{
    Points[0] = Camera->TraceFromTarget(Points[1], Points[2], Points[6], Flags);
    Points[3] = Camera->TraceFromTarget(Points[4], Points[5], Points[7], Flags + 2);
}

Native Driver_UpdateView() { return (Native)&ASPlayerCam::execUpdateView; }
void Driver_UpdateView2(ASPlayerCam *Camera, FRotator Rot, FRotator Other)
{
    Camera->UpdateView(Rot);
    Camera->UpdateView(Other);
}

Native Driver_ModeNames()
{
    return (Native)&ASPlayerCam::execSGetCamModeStringFromEnum;
}

void Driver_SmoothAngle(ASPlayerCam *Camera, INT *Angles, FLOAT *Times)
{
    Angles[2] = Camera->SmoothAngle(Angles[0], Angles[1], Times[0], Times[1]);
    Angles[3] = Camera->SmoothAngle(Angles[4], Angles[5], Times[2], Times[3]);
}

void Driver_GetControllerView(ASPlayerCam *Camera, FVector *Location, FRotator *Rotation)
{
    Camera->GetControllerView(Location[0], Rotation[0]);
    Camera->GetControllerView(Location[1], Rotation[1]);
}

void Driver_GetView(ASPlayerCam *Camera, FVector *Location, FRotator *Rotation)
{
    Camera->GetView(Location[0], Rotation[0]);
    Camera->GetView(Location[1], Rotation[1]);
}

// Its own source is recorded from collision/check_result.cpp; this is the same body against the
// camera's declarations.

// The link reads the functions below as context. Other sources record them.

// FCheckResult::FCheckResult (retail 0x927b0)
FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : FIteratorActorList(InNext, 0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), unk_34(0)
{
}
