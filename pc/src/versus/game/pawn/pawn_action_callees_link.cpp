// pawn_action_callees_link.cpp -- more functions ASBasePawn::ExecuteAction calls, linked
// in as context
//
// Never a unit of its own. The functions that have a unit elsewhere are copies on this header's
// classes, so that the link gives the caller the registers retail uses.
#include "pawn_action_layout.h"
#include "pawn_actions.h"
#include "../../object/uclass_defaults.h"

__declspec(noinline) void AActor::SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight)
{
    if (bCollideActors && GetLevel() && GetLevel()->Hash)
        GetLevel()->Hash->RemoveActor(this);
    CollisionRadius = NewRadius;
    CollisionHeight = NewHeight;
    if (bCollideActors && GetLevel() && GetLevel()->Hash)
        GetLevel()->Hash->AddActor(this);
    bNetDirty = 1;
}

inline void USkeletalMeshInstance::SetAnimSequence(INT Channel, FName Sequence)
{
    if (Channel >= 0 && Channel < Channels.Num())
        Channels(Channel).AnimSequence = Sequence;
}

inline void SetAlpha(USkeletalMeshInstance *Instance, INT Channel, FLOAT Target, FLOAT Rate)
{
    if (Channel >= 0 && Channel < Instance->Channels.Num()) {
        FMeshAnimChannel &C = Instance->Channels(Channel);
        FLOAT Delta = C.BlendAlpha - Target;
        if ((Delta >= 0.f ? Delta : -Delta) <= Rate)
            C.BlendAlpha = Target;
        else if (Target > C.BlendAlpha)
            C.BlendAlpha += Rate;
        else
            C.BlendAlpha -= Rate;
    }
}

__declspec(noinline) void ASBasePawn::ResetLocomotionChannels()
{
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    Instance->SetAnimSequence(5, ForwardAnim);
    Instance->SetAnimSequence(6, ForwardAnim);
    Instance->SetAnimSequence(7, RightAnim);
    Instance->SetAnimSequence(8, RightAnim);
    Instance->SetAnimSequence(4, RunAnim);
    Instance->SetAnimSequence(10, CopyForwardAnim);
    Instance->SetAnimSequence(11, CopyForwardAnim);
    Instance->SetAnimSequence(12, CopyRightAnim);
    Instance->SetAnimSequence(13, CopyRightAnim);
    Instance->SetAnimSequence(9, CopyRunAnim);
    SetAlpha(Instance, 9, 1.f, 1.e9f);
    SetAlpha(Instance, 4, 1.f, 1.e9f);
    INT Channel = 4;
    do {
        SetAlpha(Instance, Channel, 0.f, 1.e9f);
    } while (++Channel <= 8);
    for (INT Stage = 5; Stage <= 13; ++Stage)
        Instance->SetAnimFrame(Stage, 0.f, 0);
}

__declspec(noinline) void ASBasePawn::ResetWalkingChannels()
{
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    Instance->SetAnimSequence(5, ForwardAnim);
    Instance->SetAnimSequence(6, ForwardAnim);
    Instance->SetAnimSequence(7, RightAnim);
    Instance->SetAnimSequence(8, RightAnim);
    Instance->SetAnimSequence(4, RunAnim);
    SetAlpha(Instance, 4, 1.f, 1.e9f);
    for (INT Stage = 5; Stage <= 13; ++Stage)
        Instance->SetAnimFrame(Stage, 0.f, 0);
}

inline USkeletalMeshInstance *CastByWalk(UObject *Object)
{
    if (Object) {
        for (UClass *Type = Object->Class; Type; Type = (UClass *)Type->SuperField)
            if (Type == USkeletalMeshInstance::StaticClass())
                return (USkeletalMeshInstance *)Object;
    }
    return 0;
}
inline UBOOL ValidChannel(USkeletalMeshInstance *Instance, INT Channel)
{
    return Channel >= 0 && Channel < Instance->Channels.Num();
}
inline FLOAT Abs(FLOAT A) { return A >= 0.f ? A : -A; }
__declspec(noinline) void AActor::FadeChannels(INT First, INT Last, FLOAT Step)
{
    USkeletalMeshInstance *Instance = CastByWalk(MeshInstance);
    UBOOL bFaded = 1;
    for (INT i = First; i < Last; i++) {
        if (ValidChannel(Instance, i) && Instance->Channels(i).BlendAlpha > 0.f) {
            FMeshAnimChannel &Channel = Instance->Channels(i);
            bFaded = 0;
            if (Abs(Channel.BlendAlpha) <= Step)
                Channel.BlendAlpha = 0.f;
            else
                Channel.BlendAlpha = 0.f > Channel.BlendAlpha ? Channel.BlendAlpha + Step
                                                              : Channel.BlendAlpha - Step;
        }
    }
    if (bFaded) {
        for (INT j = First; j < Last; j++) {
            if (ValidChannel(Instance, j)) {
                FMeshAnimChannel &Channel = Instance->Channels(j);
                Channel.AnimRate = Channel.OrigRate * 0.f;
            }
            Instance->SetAnimFrame(j, 0.f, 0);
        }
    }
}

__declspec(noinline) void ASBasePawn::PlayJumpAnimation(INT Action)
{
    LastZipP = FVector(-10000000.f, 0.f, -10000000.f);
    UMeshInstance *Instance = MeshInstance;
    Instance->GetActiveAnimSequence(4);
    const FLOAT Frame = Instance->GetActiveAnimFrame(4);
    FVector JumpVelocity;
    JumpVelocity = Velocity;
    BlendChangeTime = .05f;
    if (sqrt(JumpVelocity.X * JumpVelocity.X + JumpVelocity.Y * JumpVelocity.Y) <= 10.0) {
        if (!bWantsToCrouch) {
            if (Action == SA_JUMP_ST_0H)
                PlayAnim(0, AJumpStart, 1.f, 0.f);
            else
                PlayAnim(0, NAME_JumpStAlFL2, 1.f, 0.f);
        }
    } else if (!(Frame < .1f || Frame > .6f)) {
        bIsLeftPart = 1;
        if (Action == SA_JUMP_ST_0H)
            PlayAnim(0, AJumpForwardL, 1.f, 0.f);
        else
            PlayAnim(0, NAME_JumpStAlFL2, 1.f, 0.f);
    } else {
        bIsLeftPart = 0;
        if (Action == SA_JUMP_ST_0H)
            PlayAnim(0, AJumpForwardR, 1.f, 0.f);
        else
            PlayAnim(0, NAME_JumpStAlFR2, 1.f, 0.f);
    }
}

__declspec(noinline) void ASBasePawn::MyDoJump()
{
    if (!Controller || Controller->RemoteRole == ROLE_AutonomousProxy)
        return;
    if (Physics == PHYS_OnVerticalPlane || sAction == SA_LEDGEFALL ||
        Physics == PHYS_OnPipe || Physics == PHYS_OnLadder) {
        const FCoords Coords = GMath.UnitCoords / Rotation;
        Velocity = Coords.XAxis * -200.f;
        Velocity.Z += 50.f;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
    } else if (Physics == PHYS_Linear) {
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
    } else if (Physics == PHYS_Falling) {
        if (nJumpNumber == 1) {
            Velocity = 250.f * vWallJumpDir;
            Velocity.Z = 700.f;
            nJumpNumber = 2;
        }
    } else if (Physics == PHYS_Vandamme) {
        Velocity.Z = 0.f;
        nJumpNumber = 0;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
    } else if (Physics == PHYS_Walking) {
        nJumpNumber = 1;
        Velocity.Z = JumpZ;
        if (Base && !Base->bWorldGeometry)
            Velocity.Z += Base->Velocity.Z;
        setPhysics(PHYS_Falling, 0, GMath_UnitZ);
    }
}

void PlayFirstPersonDamage(ASBasePawn *Pawn, INT Action);

__declspec(noinline) void ASBasePawn::PlayDamageAnimation(INT Action)
{
    USkeletalMeshInstance *Instance = static_cast<USkeletalMeshInstance *>(MeshInstance);
    if (MyWeapon && SPawnType == SPAWNDEFENSE)
        PlayFirstPersonDamage(this, Action);

    switch (Action) {
    case SA_DMG_SPECIAL_LEFT:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsLt2, 1.f, 0.f);
        return;
    case SA_DMG_SPECIAL_RIGHT:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsRt2, 1.f, 0.f);
        return;
    case SA_DMG_SPECIAL_FRONT:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsFd2, 1.f, 0.f);
        return;
    case SA_DMG_SPECIAL_BACK:
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
        PlayAnim(17, NAME_PainStHsBk2, 1.f, 0.f);
        return;
    }

    if (!Velocity.IsZero()) {
        if (Action != SA_DMG_ELECTRIC) {
            Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_B_Head, 0);
            PlayAnim(17, NAME_GoglStAlDn2, 1.f, 0.f);
            return;
        }
    } else if (Action != SA_DMG_ELECTRIC && Action != SA_DMG_ELECTRIC_NOANIMS) {
        Instance->ApplyBlendParams(17, 1.f, 0.f, 0.f, NAME_None, 0);
    }

    if (!bIsCrouched) {
        if (WeaponLoaded > 0) {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageStElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageStElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageStChestBack2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageStChestForward2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageStChestLeft2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageStChestRight2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageStArmLeft2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageStArmRight2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageStLegLeft2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageStLegRight2, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        } else {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageStElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageStElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageStChestBack0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageStChestForward0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageStChestLeft0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageStChestRight0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageStArmLeft0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageStArmRight0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageStLegLeft0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageStLegRight0, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        }
    } else {
        if (WeaponLoaded > 0) {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageCrElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageCrElectric2, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageCrChestBack2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageCrChestForward2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageCrChestLeft2, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageCrChestRight2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageCrArmLeft2, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageCrArmRight2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageCrLegLeft2, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageCrLegRight2, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        } else {
            switch (Action) {
            case SA_DMG_ELECTRIC_NOANIMS:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_B_Head, 0);
                PlayAnim(23, ADamageCrElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_ELECTRIC:
                Instance->ApplyBlendParams(23, 1.f, 0.f, 0.f, NAME_None, 0);
                PlayAnim(23, ADamageCrElectric0, 1.f, .2f, 1);
                break;
            case SA_DMG_HEAD:
            case SA_DMG_CHEST_BACK:
                PlayAnim(17, ADamageCrChestBack0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_FRONT:
                PlayAnim(17, ADamageCrChestForward0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_LEFT:
                PlayAnim(17, ADamageCrChestLeft0, 1.f, 0.f);
                break;
            case SA_DMG_CHEST_RIGHT:
                PlayAnim(17, ADamageCrChestRight0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_LEFT:
                PlayAnim(17, ADamageCrArmLeft0, 1.f, 0.f);
                break;
            case SA_DMG_ARM_RIGHT:
                PlayAnim(17, ADamageCrArmRight0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_LEFT:
                PlayAnim(17, ADamageCrLegLeft0, 1.f, 0.f);
                break;
            case SA_DMG_LEG_RIGHT:
                PlayAnim(17, ADamageCrLegRight0, 1.f, 0.f);
                break;
            default:
                Instance->ApplyBlendParams(17, 0.f, 0.f, 0.f, NAME_None, 0);
                break;
            }
        }
    }
}

__declspec(noinline) void ASBasePawn::PlayDeathAnimation(INT Direction)
{
    bLyingOnGround = 1;
    IK_Type = IKT_NONE;
    if (!bIsCrouched) {
        switch (Direction) {
        case DIE_DropAttacked:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, NAME_XxxxStAlAk0, 1.f, .25f);
            else
                PlayAnim(0, NAME_XxxxStAlAk2, 1.f, .25f);
            break;
        case DIE_Forward:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStForward);
            else
                PlayAnim(0, ADeathStForward2H);
            break;
        case DIE_Backward:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStBack);
            else
                PlayAnim(0, ADeathStBack2H);
            break;
        case DIE_Left:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStLeft);
            else
                PlayAnim(0, ADeathStLeft2H);
            break;
        case DIE_Right:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStRight);
            else
                PlayAnim(0, ADeathStRight2H);
            break;
        case DIE_InPlace:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathStDown);
            else
                PlayAnim(0, ADeathStDown2H);
            break;
        }
    } else {
        switch (Direction) {
        case DIE_DropAttacked:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, NAME_XxxxCrAlAk0);
            else
                PlayAnim(0, NAME_XxxxCrAlAk2);
            break;
        case DIE_Forward:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrForward);
            else
                PlayAnim(0, ADeathCrForward2H);
            break;
        case DIE_Backward:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrBack);
            else
                PlayAnim(0, ADeathCrBack2H);
            break;
        case DIE_Left:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrLeft);
            else
                PlayAnim(0, ADeathCrLeft2H);
            break;
        case DIE_Right:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrRight);
            else
                PlayAnim(0, ADeathCrRight2H);
            break;
        case DIE_InPlace:
            if (SPawnType == SPAWNOFFENSE)
                PlayAnim(0, ADeathCrDown);
            else
                PlayAnim(0, ADeathCrDown2H);
            break;
        }
    }
}

__declspec(noinline) BYTE ASBasePawn::UnZipSpeed(UBOOL bTest)
{
    if (Role == ROLE_SimulatedProxy)
        return 0;
    initSlowReplication = 1;
    FCheckResult Hit(1.f);
    const AActor *Defaults = ((AActor *)Class->GetDefaultObject());
    FLOAT HeightAdjust = Defaults->CollisionHeight - CollisionHeight;
    if (Role == ROLE_SimulatedProxy)
        HeightAdjust = 0.f;
    SetCollisionSize(Defaults->CollisionRadius, Defaults->CollisionHeight);
    const FVector OldLocation = Location;
    FVector NewLocation(Location.X, Location.Y, Location.Z - HeightAdjust);
    BYTE bBlocked;
    if (GetLevel()->FarMoveActor(this, NewLocation, bTest, 0, 1)) {
        bBlocked = 0;
        if (!bTest) {
            PrePivot = ((AActor *)Class->GetDefaultObject())->PrePivot;
            bIsZipSpeed = 0;
            ZoneConfig = 0;
            ZoneConfigForClient = 0;
        }
    } else {
        bBlocked = 1;
    }
    if (bBlocked || bTest) {
        SetCollisionSize(CollisionRadius, ZipHeight);
        GetLevel()->FarMoveActor(this, OldLocation, bTest, 0, 1);
    }
    return bTest ? !bBlocked : bIsZipSpeed;
}

__declspec(noinline) BYTE ASBasePawn::SetColAfterPipe4(UBOOL bTest)
{
    if (!bIsPipe4Decal)
        return 1;
    if (CollisionHeight != Pipe4Height)
        return 1;
    if (Role == ROLE_SimulatedProxy)
        return 0;
    initSlowReplication = 1;
    FCheckResult Hit(1.f);
    FLOAT OldHeight = CollisionHeight;
    const AActor *Defaults = ((AActor *)Class->GetDefaultObject());
    FLOAT HeightAdjust = CollisionHeight - Defaults->CollisionHeight;
    if (Role == ROLE_SimulatedProxy)
        HeightAdjust = 0.f;
    SetCollisionSize(CollisionRadius, Defaults->CollisionHeight);
    const FVector OldLocation = Location;
    FVector NewLocation(Location);
    NewLocation.Z += HeightAdjust;
    BYTE bBlocked;
    if (GetLevel()->FarMoveActor(this, NewLocation, 1, 0, 1)) {
        bBlocked = 0;
        if (!bTest) {
            PrePivot = ((AActor *)Class->GetDefaultObject())->PrePivot;
            bIsPipe4Decal = 0;
            ZoneConfig = 0;
            ZoneConfigForClient = 0;
        }
    } else {
        bBlocked = 1;
    }
    if (bBlocked || bTest) {
        SetCollisionSize(CollisionRadius, OldHeight);
        GetLevel()->FarMoveActor(this, OldLocation, 1, 0, 1);
    }
    return bTest ? !bBlocked : !bIsPipe4Decal;
}

__declspec(noinline) void ASBasePawn::SetZipSpeed()
{
    if (CollisionHeight == ZipHeight)
        return;
    if (Role == ROLE_SimulatedProxy)
        return;
    initSlowReplication = 1;
    FVector DefaultPrePivot = ((AActor *)Class->GetDefaultObject())->PrePivot;
    FLOAT OldHeight = CollisionHeight;
    SetCollisionSize(CrouchRadius, ZipHeight);
    FLOAT HeightAdjust = OldHeight - ZipHeight;
    FVector NewLocation(Location);
    NewLocation.Z += HeightAdjust;
    GetLevel()->FarMoveActor(this, NewLocation, 0, 0, 1);
    PrePivot = DefaultPrePivot;
    PrePivot.Z -= HeightAdjust;
    bIsZipSpeed = 1;
    ZoneConfig = 2;
    ZoneConfigForClient = 2;
}

__declspec(noinline) void ASBasePawn::SetColForPipe4()
{
    if (bIsPipe4Decal)
        return;
    if (Role == ROLE_SimulatedProxy)
        return;
    bIsPipe4Decal = 1;
    if (CollisionHeight == Pipe4Height)
        return;
    FLOAT HeightAdjust = CollisionHeight - Pipe4Height;
    initSlowReplication = 1;
    SetCollisionSize(CollisionRadius, Pipe4Height);
    FVector NewLocation(Location);
    NewLocation.Z += HeightAdjust;
    GetLevel()->FarMoveActor(this, NewLocation, 1, 0, 1);
    PrePivot = ((AActor *)Class->GetDefaultObject())->PrePivot;
    PrePivot.Z -= Pipe4DecalCol;
    ZoneConfig = 3;
    ZoneConfigForClient = 3;
}

__declspec(noinline) void ASBasePawn::ResetCollisionToDefault()
{
    initSlowReplication = 1;
    if (Role == ROLE_SimulatedProxy) {
        bIsCrouched = 0;
        return;
    }
    FLOAT HeightAdjust =
        ((AActor *)Class->GetDefaultObject())->CollisionHeight - CollisionHeight;
    PrePivot = ((AActor *)Class->GetDefaultObject())->PrePivot;
    SetCollisionSize(((AActor *)Class->GetDefaultObject())->CollisionRadius,
                     ((AActor *)Class->GetDefaultObject())->CollisionHeight);
    FCheckResult Hit(1.f);
    BYTE bOldCollideWorld = bCollideWorld;
    bCollideWorld = 0;
    GetLevel()->MoveActor(this, FVector(0.f, 0.f, HeightAdjust), Rotation, Hit, 0, 0, 0, 0, 0);
    bCollideWorld = bOldCollideWorld;
    ZoneConfig = 0;
    ZoneConfigForClient = 0;
    bIsCrouched = 0;
}

// The animation the base channel of an actor plays.
inline FName CurrentAnim(AActor *Actor)
{
    if (!Actor->Mesh)
        return NAME_None;
    Actor->Mesh->UMesh::MeshGetInstance(Actor);
    return Actor->MeshInstance->GetActiveAnimSequence(0);
}

__declspec(noinline) void ASBasePawn::PlayWalkingAction(INT Action)
{
    FLOAT TweenTime = .25f;
    OldBTW = 0;
    setPhysics(PHYS_Walking, 0, GMath_UnitZ);
    if (Controller)
        ((APlayerController *)Controller)->bDoubleJump = 0;
    LastZipP = FVector(-10000000.f, 0.f, -10000000.f);
    fWalkSpeedLimit = 200.f;
    fRunSpeedLimit = 250.f;
    if (OldPhysics == PHYS_RootMotion || OldPhysics == PHYS_Falling)
        TweenTime = 0.f;
    FName Anim = CurrentAnim(this);
    if (Anim == AJumpForwardR || Anim == AJumpForwardL) {
        BlendChangeTime = .1f;
        TweenTime = .1f;
    } else {
        BlendChangeTime = .25f;
    }
    if (OldBTW)
        TweenTime = .3f;
    OldBTW = 0;
    switch (Action) {
    case 20:
        RightAnim = TurnAnim = NAME_GrabStSpRt0;
        fWalkSpeedLimit = fRunSpeedLimit = 150000.f;
        fBlendCoeffWalkAnim = fBlendCoeffRunAnim = 57.f;
        ForwardAnim = RunAnim = NAME_GrabStAlFd0;
        PlayAnim(0, NAME_GrabStAlNt0, 1.f, TweenTime, 1);
        break;
    case 32:
        fWalkSpeedLimit = fRunSpeedLimit = 150000.f;
        fBlendCoeffWalkAnim = fBlendCoeffRunAnim = 57.f;
        ForwardAnim = NAME_GrbdStAlFd0;
        RightAnim = NAME_GrbdStAlRt0;
        LeftAnim = NAME_GrbdStAlLt0;
        PlayAnim(0, NAME_GrbdStAlNt0, 1.f, TweenTime, 1);
        break;
    case 75:
    case 80:
    case 83:
        SetCollision(1, 1, 1);
        TurnAnim = AWalkCrTurnRt0;
        ForwardAnim = AWalkCrFd0;
        RunAnim = AJoggCrFd0;
        RightAnim = AWalkCrRt0;
        fBlendCoeffWalkAnim = 60.f;
        fBlendCoeffRunAnim = 90.f;
        PlayAnim(0, AWaitCr0, 1.f, TweenTime, 1);
        break;
    case 76:
    case 79:
    case 82:
        SetCollision(1, 1, 1);
        RightAnim = AWalkCrRt2;
        IK_Type = 0;
        ForwardAnim = AWalkCrFd2;
        if (SPawnType == SPAWNDEFENSE) {
            LeftAnim = NAME_WalkCrSpLt2;
            fWalkSpeedLimit = 125.f;
            fRunSpeedLimit = 150.f;
            RunAnim = AJoggCrFd2;
        } else {
            fWalkSpeedLimit = 200.f;
            fRunSpeedLimit = 800.f;
            RunAnim = AWalkCrFd2;
        }
        fBlendCoeffWalkAnim = 130.f;
        fBlendCoeffRunAnim = 160.f;
        TurnAnim = AWalkCrTurnRt2;
        PlayAnim(0, AWaitCr2, 1.f, TweenTime, 1);
        break;
    case 84:
    case 85:
    case 89:
        TurnAnim = AWalkStTurnRt0;
        ForwardAnim = AWalkStFd0;
        RightAnim = AWalkStRt0;
        RunAnim = ARunStFd0;
        fBlendCoeffWalkAnim = 120.6f;
        fBlendCoeffRunAnim = 250.f;
        PlayAnim(0, AWaitSt0, 1.f, TweenTime, 1);
        break;
    case 87:
        RightAnim = NAME_JoggStAlRt2;
        LeftAnim = NAME_JoggStAlLt2;
        ForwardAnim = NAME_JoggStAlFd2;
        fWalkSpeedLimit = 1000.f;
        fRunSpeedLimit = 2000.f;
        fBlendCoeffWalkAnim = 327.f;
        TurnAnim = AWalkStTurnRt2;
        PlayAnim(0, AWaitSt2, 1.f, TweenTime, 1);
        break;
    }
}

__forceinline void StartWakeRootMotion(ASBasePawn *Pawn)
{
    Pawn->iLockRootMotionType = 1;
    Pawn->setPhysics(PHYS_None, 0, GMath_UnitZ);
    Pawn->setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
    Pawn->bUseRootMotionAdditionnalPhysics = 1;
    Pawn->RootMotionAdditionnalPhysics = 1;
    Pawn->vMoveAfterRM = GMath_Zero;
    Pawn->rRotAfterRM = 0;
}

__declspec(noinline) void ASBasePawn::PlayWakeAnimation()
{
    FName Current = NAME_None;
    FName Sequence;

    if (Mesh) {
        Mesh->UMesh::MeshGetInstance(this);
        Current = MeshInstance->GetActiveAnimSequence(0);
    }

    if (SPawnType == SPAWNDEFENSE) {
        if (Current == ADeathCrForward) {
            Sequence = AWakeCrForward;
        } else if (Current == ADeathCrLeft) {
            Sequence = AWakeCrLeft;
        } else if (Current == ADeathCrRight) {
            Sequence = AWakeCrRight;
        } else if (Current == ADeathCrDown) {
            Sequence = AWakeCrDown;
        } else if (Current == NAME_XxxxCrAlAk0) {
            Sequence = NAME_WakeCrSpFd0;
        } else if (Current == ADeathCrBack || (Current == NAME_StrkCrAlBk0 && StrkType == 0)) {
            StartWakeRootMotion(this);
            Sequence = AWakeCrBack;
        } else if (Current == ADeathStForward) {
            Sequence = AWakeStForward;
        } else if (Current == ADeathStBack || (Current == NAME_StrkCrAlBk0 && StrkType == 1)
                   || Current == NAME_GrabStMmEd1) {
            StartWakeRootMotion(this);
            Sequence = AWakeStBack;
        } else if (Current == ADeathStLeft) {
            Sequence = AWakeStLeft;
        } else if (Current == ADeathStRight) {
            Sequence = AWakeStRight;
        } else if (Current == ADeathStDown) {
            Sequence = AWakeStDown;
        } else if (Current == ADeathCrForward2H) {
            Sequence = AWakeCrForward2H;
        } else if (Current == ADeathCrBack2H || (Current == NAME_StrkCrAlBk0 && StrkType == 2)) {
            StartWakeRootMotion(this);
            Sequence = AWakeCrBack2H;
        } else if (Current == ADeathCrLeft2H) {
            Sequence = AWakeCrLeft2H;
        } else if (Current == ADeathCrRight2H) {
            Sequence = AWakeCrRight2H;
        } else if (Current == ADeathCrDown2H) {
            Sequence = AWakeCrDown2H;
        } else if (Current == ADeathStForward2H) {
            Sequence = AWakeStForward2H;
        } else if (Current == ADeathStBack2H || (Current == NAME_StrkCrAlBk0 && StrkType == 3)) {
            StartWakeRootMotion(this);
            Sequence = AWakeStBack2H;
        } else if (Current == ADeathStLeft2H) {
            Sequence = AWakeStLeft2H;
        } else if (Current == ADeathStRight2H) {
            Sequence = AWakeStRight2H;
        } else if (Current == ADeathStDown2H) {
            Sequence = AWakeStDown2H;
        } else if (Current == NAME_GrbdStAlXxa || Current == NAME_GrbdStAlXxb
                   || Current == NAME_GrbdStAlKo0) {
            Sequence = NAME_GrbdStAlWkA;
        } else if (Current == NAME_XxxxStAlAk0) {
            Sequence = NAME_WakeStSpFd0;
        } else if (Current == NAME_XxxxStAlAk2) {
            Sequence = NAME_WakeStSpFd2;
        } else if (Current == NAME_XxxxCrAlAk2) {
            Sequence = NAME_WakeCrSpFd2;
        } else if (Current == NAME_XxxxDnAlBk0) {
            if (bIsCrouched)
                Sequence = AWakeCrBack2H;
            else
                Sequence = AWakeStBack2H;
        } else if (Current == NAME_LandStXxBk2) {
            Sequence = NAME_WakeStSpBk2;
            StartWakeRootMotion(this);
        } else {
            return;
        }
    } else {
        StartWakeRootMotion(this);
        if (bIsCrouched) {
            if (!WeaponLoaded)
                Sequence = AWakeCrBack;
            else
                Sequence = AWakeCrBack2H;
        } else {
            if (!WeaponLoaded)
                Sequence = AWakeStBack;
            else
                Sequence = AWakeStBack2H;
        }
    }

    if (Sequence != NAME_None) {
        PlayAnim(0, Sequence, 1.f, 0.f);
        Mesh->UMesh::MeshGetInstance(this);
        void *Anim = MeshInstance->GetAnimNamed(Sequence);
        if (Mesh->UMesh::MeshGetInstance(this)->GetAnimCount()
            && Mesh->UMesh::MeshGetInstance(this)->AnimGetRate(Anim) > 0.f)
            iLastWakeTime = Mesh->UMesh::MeshGetInstance(this)->AnimGetFrameCount(Anim)
                / Mesh->UMesh::MeshGetInstance(this)->AnimGetRate(Anim) + Level->TimeSeconds;
    }
}

__declspec(noinline) void ASBasePawn::PlayLandAnimation(INT Action)
{
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    FName Sequence = NAME_None;
    FLOAT TweenTime = 0.f;
    Instance->GetActiveAnimSequence(0);
    switch (Action) {
    case SA_LAND_ST_0H_HIGH:
        TweenTime = .05f;
        if (bIsCrouched && SPawnType == SPAWNOFFENSE)
            Sequence = NAME_landCrAlHi0;
        else
            Sequence = ALandHi;
        break;
    case SA_LAND_ST_0H_LOW:
        Sequence = ALandLow;
        TweenTime = .083333f;
        break;
    case SA_LAND_CR_0H_QUIET:
        Sequence = ALandQuiet;
        TweenTime = .083333f;
        break;
    case SA_LAND_ST_2H_HIGH:
        Sequence = ALandHi2H;
        TweenTime = .05f;
        break;
    case SA_LAND_ST_2H_LOW:
        Sequence = ALandLow2H;
        TweenTime = .083333f;
        break;
    case SA_LAND_CR_2H_QUIET:
        Sequence = ALandQuiet2H;
        TweenTime = .083333f;
        break;
    case SA_LAND_DROPATTACK:
        Sequence = WeaponLoaded ? NAME_LandStAkDA2 : NAME_LandStAkDA0;
        TweenTime = 0.f;
        break;
    case SA_WALK_ST_LAND_OH:
        PlayAnim(1, NAME_JoggStRpFd0, 1.f, 0.f);
        Instance->ApplyBlendParams(1, 1.f, 0.f, 0.f, NAME_None, 0);
        break;
    case SA_LAND_INERTE:
        iLockRootMotionType = 1;
        setPhysics(PHYS_RootMotion, 0, GMath_UnitZ);
        bUseRootMotionAdditionnalPhysics = 1;
        RootMotionAdditionnalPhysics = 1;
        vMoveAfterRM = GMath_Zero;
        rRotAfterRM = 0;
        TweenTime = .083333f;
        Sequence = NAME_LandStXxBk2;
        break;
    case SA_LAND_ST_0HTo2H_HIGH:
        TweenTime = 0.f;
        Instance->ApplyBlendParams(19, 1.f, 0.f, 0.f, NAME_None, 0);
        if (WeaponLoaded)
            PlayAnim(19, NAME_LandStAkKA2, 1.f, 0.f);
        else
            PlayAnim(19, NAME_LandStAkKA0, 1.f, 0.f);
        break;
    }
    if (Action != SA_LAND_INERTE)
        setPhysics(PHYS_Walking, 0, GMath_UnitZ);
    if (Sequence != NAME_None)
        PlayAnim(0, Sequence, 1.f, TweenTime);
}

void EndCrouch(ASBasePawn *Pawn, FLOAT HeightAdjust);

// FAKEMATCH: the original is ASBasePawn::UnCrouch, 0x1ccc10, which sends the EndCrouch event
// itself (game/pawn/pawn_uncrouch.cpp).
__declspec(noinline) BYTE ASBasePawn::UnCrouch(UBOOL bTest)
{
    initSlowReplication = 1;
    if (Role == ROLE_SimulatedProxy && !bTest) {
        bIsCrouched = 0;
        return 0;
    }
    FCheckResult Hit(1.f);
    FLOAT HeightAdjust = ((AActor *)Class->GetDefaultObject())->CollisionHeight - CollisionHeight;
    FVector End = Location;
    End.Z += 2.f * HeightAdjust;
    GetLevel()->SingleLineCheck(Hit, this, End, Location, 0x2df,
                                FVector(CollisionRadius, CollisionRadius, CollisionHeight));
    BYTE bCanStand = Hit.Time == 1.f;
    if (bTest)
        return bCanStand;
    if (bCanStand) {
        PrePivot = ((AActor *)Class->GetDefaultObject())->PrePivot;
        SetCollisionSize(((AActor *)Class->GetDefaultObject())->CollisionRadius,
                         ((AActor *)Class->GetDefaultObject())->CollisionHeight);
        GetLevel()->MoveActor(this, FVector(0.f, 0.f, HeightAdjust), Rotation, Hit);
        bIsCrouched = 0;
        ZoneConfig = 0;
        ZoneConfigForClient = 0;
        EndCrouch(this, HeightAdjust);
    }
    return bIsCrouched;
}
