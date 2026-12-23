// versus_pawn_execute_action_link.cpp -- the functions ASBasePawn::ExecuteAction calls, linked in
// as context
//
// Never a unit of its own. Most of these functions have a unit elsewhere. The copies here are
// written on this header's classes, so that the link gives the caller the registers retail uses.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_action_layout.h"
#include "versus_pawn_actions.h"

struct IntParms {
    INT Value;
};

__declspec(noinline) void ASBasePawn::eventBeginStickySkin()
{
    ProcessEvent(FindFunctionChecked(NAME_BeginStickySkin, 0), 0, 0);
}

__declspec(noinline) void ASBasePawn::eventRestoreSkins()
{
    ProcessEvent(FindFunctionChecked(NAME_RestoreSkins, 0), 0, 0);
}

__declspec(noinline) void ASBasePawn::eventNotifyQuickLaunch()
{
    ProcessEvent(FindFunctionChecked(NAME_NotifyQuickLaunch, 0), 0, 0);
}

__declspec(noinline) void ASBasePawn::eventAnimateBTW()
{
    ProcessEvent(FindFunctionChecked(NAME_AnimateBTW, 0), 0, 0);
}

__declspec(noinline) void ASBasePawn::eventRemoveBTWArmControl()
{
    ProcessEvent(FindFunctionChecked(NAME_RemoveBTWArmControl, 0), 0, 0);
}

__declspec(noinline) void ASBasePawn::eventExecuteActionForGoggle(INT Value)
{
    IntParms Parms;
    Parms.Value = Value;
    ProcessEvent(FindFunctionChecked(NAME_ExecuteActionForGoggle, 0), &Parms, 0);
}

__declspec(noinline) void ASBasePawn::eventEvSetWeaponLoaded(INT Value)
{
    IntParms Parms;
    Parms.Value = Value;
    ProcessEvent(FindFunctionChecked(NAME_EvSetWeaponLoaded, 0), &Parms, 0);
}

__declspec(noinline) void ASBasePawn::eventevStickyShockSfx(UBOOL Value)
{
    IntParms Parms;
    Parms.Value = Value;
    ProcessEvent(FindFunctionChecked(NAME_evStickyShockSfx, 0), &Parms, 0);
}

__declspec(noinline) UBOOL AActor::IsChannelAnimating(INT Channel)
{
    if (DrawType == DT_Mesh && Mesh) {
        Mesh->MeshGetInstance(this);
        return MeshInstance->IsAnimating(Channel);
    }
    return 0;
}

__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator Result;
    Result.Yaw = (INT)(appAtan2(Y, X) * 10430.378f);
    Result.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * 10430.378f);
    Result.Roll = 0;
    return Result;
}

void GrowChannels(void *Channels);
void ShrinkChannels(void *Channels);

__declspec(noinline) UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
{
    if (Channel > 256 || Channel < 0)
        return 0;
    if (Channels.Num() <= Channel) {
        do {
            GrowChannels(&Channels);
        } while (Channels.Num() <= Channel);
        ShrinkChannels(&Channels);
    }
    return 1;
}

__declspec(noinline) UBOOL USkeletalMeshInstance::ApplyBlendParams(INT Channel, FLOAT Alpha,
                                                                   FLOAT InTime, FLOAT OutTime,
                                                                   FName Bone, UBOOL bGlobalPose)
{
    if (!ValidateAnimChannel(Channel))
        return 0;
    if (!Channel)
        return 0;
    INT BoneIndex = MatchRefBone(Bone);
    if (BoneIndex < 0)
        BoneIndex = 0;
    FMeshAnimChannel &C = Channels(Channel);
    C.BlendAlpha = Alpha;
    C.BlendInTime = InTime <= 1.f ? InTime : 1.f;
    C.BlendOutTime = OutTime <= 1.f ? OutTime : 1.f;
    C.StartBone = BoneIndex;
    C.bBlending = 0;
    C.bGlobalPose = bGlobalPose != 0;
    return 1;
}

__declspec(noinline) void USkeletalMeshInstance::BlendToAlpha(INT Channel, FLOAT TargetAlpha,
                                                              FLOAT Seconds)
{
    if ((Channel >= 0 && Channel < Channels.Num()) || !(Seconds >= 0.f)) {
        FMeshAnimChannel &C = Channels(Channel);
        C.TargetAlpha = TargetAlpha;
        C.BlendSeconds = Seconds;
        C.bBlending = 1;
    }
}

inline void SetRate(FMeshAnimChannel &C, FLOAT Rate)
{
    C.AnimRate = Rate * C.OrigRate;
}

__declspec(noinline) void USkeletalMeshInstance::SetAnimRate(INT Channel, FLOAT Rate)
{
    if (Channel >= 0 && Channel < Channels.Num())
        SetRate(Channels(Channel), Rate);
}

__declspec(noinline) void ASBasePawn::SetLedgeAnimations()
{
    fBlendCoeffWalkAnim = 80.f;
    RightAnim = NAME_LedgStAlRt0;
    LeftAnim = NAME_LedgStAlLt0;
}

__declspec(noinline) void ASBasePawn::SetFenceAnimations()
{
    fBlendCoeffWalkAnim = 120.f;
    fRunSpeedLimit = fWalkSpeedLimit = 1000.f;
    RightAnim = NAME_FencStAlRt0;
    ForwardAnim = NAME_FencStAlUp0;
}

__declspec(noinline) void ASBasePawn::SetHorizontalPipeAnimations()
{
    fBlendCoeffWalkAnim = 126.f;
    ForwardAnim = NAME_PipHStAlFdRL;
}

__declspec(noinline) void ASBasePawn::SetProneHorizontalPipeAnimations()
{
    fBlendCoeffWalkAnim = 113.f;
    ForwardAnim = NAME_PipHPrAlFd0;
}

__declspec(noinline) void ASBasePawn::PlayAnimBlendingWithC0(INT Channel, FName Sequence,
                                                             FLOAT BlendTime, FLOAT Rate)
{
    if (Rate == 0.f)
        Rate = 1.f;
    PlayAnim(Channel, Sequence, Rate, 0.f);
    fBlendTimeWithC0 = BlendTime;
    ChannelForBlendWithC0 = Channel;
}

__declspec(noinline) void ASBasePawn::PlayRollAnimation()
{
    UMeshInstance *Instance = MeshInstance;
    Instance->GetActiveAnimSequence(4);
    FLOAT Frame = Instance->GetActiveAnimFrame(4);
    bIsRolling = 1;
    if (!(Frame < 0.1 || Frame > 0.6))
        PlayAnimBlendingWithC0(15, NAME_RollStAlFdL, 0.1f, 1.f);
    else
        PlayAnimBlendingWithC0(15, NAME_RollStAlFdR, 0.1f, 1.f);
}

__declspec(noinline) void ASBasePawn::PlayRollUpAnimation()
{
    UMeshInstance *Instance = MeshInstance;
    Instance->GetActiveAnimSequence(4);
    FLOAT Frame = Instance->GetActiveAnimFrame(4);
    bIsRolling = 1;
    if (!(Frame < 0.1 || Frame > 0.6))
        PlayAnimBlendingWithC0(15, NAME_RollStJpFdL, 0.1f, 1.f);
    else
        PlayAnimBlendingWithC0(15, NAME_RollStJpFdR, 0.1f, 1.f);
}

__declspec(noinline) void ASBasePawn::ChooseLeftPart()
{
    FLOAT Frame = MeshInstance->GetActiveAnimFrame(4);
    bIsLeftPart = !(Frame < .1f || Frame > .6f);
}

__declspec(noinline) void ASBasePawn::StandUp()
{
    setPhysics(PHYS_Walking, 0, GMath_UnitZ);
    bActionsSendByServerMove = 0;
    m_AttackedBy = 0;
    SetCollision(1, 1, 1);
    bCollideWorld = 1;
    PlayAnim(0, NAME_GrbdStAlEd0, 1.f, 0.f);
}

__declspec(noinline) AActor *GetTopOwner(AActor *Actor)
{
    while (Actor->Owner)
        Actor = Actor->Owner;
    if (Actor->bIsAPlayerController && Actor->IsA(APlayerController::StaticClass()))
        return Actor;
    return 0;
}

__declspec(noinline) void ASPlayerController::eventClientStopRM(INT TheAction)
{
    IntParms Parms;
    Parms.Value = TheAction;
    ProcessEvent(FindFunctionChecked(NAME_ClientStopRM, 0), &Parms, 0);
}

// FAKEMATCH: the original is the ledge check at 0x1e3270. Only the registers of this one are
// retail's.
__declspec(noinline) INT ASBasePawn::CheckLedgeGrab(BYTE Mode)
{
    FCheckResult Hit(1.f);
    if (!Mode)
        XLevel->SingleLineCheck(Hit, this, Location, GMath_Zero, 0x2df, GMath_UnitZ);
    return XLevel->SingleLineCheck(Hit, this, GMath_Zero, Location, 0x2df, GMath_UnitZ) + Mode;
}

__declspec(noinline) BYTE ASBasePawn::StartActionRootMotion(INT Action, FVector MoveAfter,
                                                            FLOAT Yaw)
{
    AActor *Top = GetTopOwner(this);
    if (Top && !((APlayerController *)Top)->IsLocalPlayerController() && Action == SA_TOPLEDGE
        && CheckLedgeGrab(0) != 1) {
        ((ASPlayerController *)Controller)->eventClientStopRM(SA_TOPLEDGE);
        return 0;
    }
    vMoveAfterRM = MoveAfter;
    rRotAfterRM = (INT)Yaw;
    setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
    return 1;
}

// Reaches the functions above, so that the link keeps them.
void Escape(void *);
void Driver_ExecuteActionCallees(ASBasePawn *Pawn, FVector *V)
{
    FRotator R = V->Rotation();
    Escape(&R);
}
