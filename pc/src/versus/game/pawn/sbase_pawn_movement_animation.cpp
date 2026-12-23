// sbase_pawn_movement_animation.cpp -- the animation blend of a pawn that moves
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "sbase_pawn_movement_layout.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)

inline FLOAT appFabs(FLOAT Value) { return (FLOAT)fabs(Value); }

// The slowest speed the walking animation is played at, as a part of its full speed. The name is
// invented.
FLOAT GMinWalkRate = 1.0f;

// An angle between -0x8000 and 0x7fff. The name is invented and so is the __forceinline: retail
// has the code expanded at every use.
__forceinline INT SignedAngle(INT Angle)
{
    Angle &= 0xffff;
    if (Angle > 0x7fff)
        Angle -= 0x10000;
    return Angle;
}

// ASBasePawn::UpdateMovementAnimation: picks and blends the animation channels for the way the
// pawn moves.
void ASBasePawn::UpdateMovementAnimation(FLOAT DeltaTime)
{
    FVector Movement = Velocity;
    if (Base)
        Movement -= Base->Velocity;

    ProcessEvent(FindFunctionChecked(NAME_TurnHead, 0), 0, 0);
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance)
        return;

    if (Health > 0 && !bLyingOnGround) {
        if (fBlendTimeWithC0 > 0.0f) {
            DeltaTime /= fBlendTimeWithC0;
            Instance->UpdateBlendAlpha(ChannelForBlendWithC0, 1.0f, DeltaTime);
            UnkFunc_109b04d0(4, 14, DeltaTime);
            fDistantTurnRate = 0.0f;
            return;
        }

        FLOAT Frame = Instance->GetActiveFrame(5);
        if (Instance->GetActiveSequence(0) == NAME_None)
            PlayAnim(0, AWaitSt0, 1.0f, 0.1f, 1);

        if (!bInitializeAnimation) {
            Instance->ValidateAnimChannel(24);
            bInitializeAnimation = 1;
            PlayAnim(2, AWaitSt0, 1.0f, 0.1f, 1);
            PlayAnim(3, AWaitSt0, 1.0f, 0.1f, 1, 1);
            PlayAnim(5, AWaitSt0, 1.0f, 0.1f, 1);
            PlayAnim(10, AWaitSt0, 1.0f, 0.1f, 1);
            PlayAnim(6, AWaitSt0, 1.0f, 0.1f, 1, 1);
            PlayAnim(11, AWaitSt0, 1.0f, 0.1f, 1, 1);
            PlayAnim(8, AWaitSt0, 1.0f, 0.1f, 1);
            PlayAnim(13, AWaitSt0, 1.0f, 0.1f, 1);
            if (SPawnType == SPAWNOFFENSE) {
                PlayAnim(7, AWaitSt0, 1.0f, 0.1f, 1, 1);
                PlayAnim(12, AWaitSt0, 1.0f, 0.1f, 1, 1);
            } else {
                PlayAnim(7, AWaitSt0, 1.0f, 0.1f, 1);
                PlayAnim(12, AWaitSt0, 1.0f, 0.1f, 1);
            }
            PlayAnim(4, AWaitSt0, 1.0f, 0.1f, 1);
            PlayAnim(9, AWaitSt0, 1.0f, 0.1f, 1);
            for (INT i = 2; i <= 13; i++) {
                if (Instance->ValidateAnimChannel(i))
                    Instance->Channels(i).unk_48 = 1;
                Instance->SetBlendAlpha(i, 0.0f);
            }
            if (Instance->ValidateAnimChannel(5))
                Instance->Channels(5).unk_48 = 0;
        }

        FLOAT BlendStep = DeltaTime / BlendChangeTime;
        if (Role == ROLE_SimulatedProxy && Physics != OldPhysics) {
            if (Physics == PHYS_RootMotion) {
                UMesh *SkeletalMesh = Mesh;
                if (SkeletalMesh && SkeletalMesh->IsA(USkeletalMesh::StaticClass())) {
                    SkeletalMesh->MeshGetInstance(this);
                    ((USkeletalMeshInstance *)MeshInstance)->LockRootMotion(iLockRootMotionType);
                }
            } else if (OldPhysics == PHYS_RootMotion) {
                UMesh *SkeletalMesh = Mesh;
                if (SkeletalMesh && SkeletalMesh->IsA(USkeletalMesh::StaticClass())) {
                    SkeletalMesh->MeshGetInstance(this);
                    ((USkeletalMeshInstance *)MeshInstance)->LockRootMotion(0);
                }
            }
        }

        if (bNoRunAnimation && Physics != PHYS_Walking && !Movement.IsZero()) {
            Instance->UpdateBlendAlpha(1, 0.0f, BlendStep);
            if (Velocity.Z < 0.0f) {
                Instance->UpdateBlendAlpha(1, 0.0f, 10.0f);
                bNoRunAnimation = 0;
            }
        }

        if (Physics == PHYS_Vandamme && IK_Type == IKT_JCVD) {
            FLOAT Horizontal = SignedAngle(iYawPitchFromView - Rotation.Yaw) * (1.0f / 12000.0f);
            if (Horizontal < -1.0f)
                Horizontal = -1.0f;
            else if (Horizontal > 1.0f)
                Horizontal = 1.0f;
            FLOAT Vertical = SignedAngle((iYawPitchFromView >> 16) + 0x951) * (1.0f / 9115.0f);
            if (Vertical < -1.0f)
                Vertical = -1.0f;
            else if (Vertical > 1.0f)
                Vertical = 1.0f;
            AnimateHanging(DeltaTime, Horizontal, Vertical);
            if (bWeaponTransit) {
                Mesh->MeshGetInstance(this);
                if (MeshInstance->VirtualSlot56(14)) {
                    if (WeaponLoaded == 0)
                        Instance->UpdateBlendAlpha(14, 0.0f, DeltaTime * 5.0f);
                    else
                        Instance->UpdateBlendAlpha(14, 1.0f, DeltaTime * 5.0f);
                } else {
                    if (WeaponLoaded > 0)
                        Instance->UpdateBlendAlpha(14, 0.0f, DeltaTime * (1.0f / 0.3f));
                    else
                        Instance->UpdateBlendAlpha(14, 1.0f, DeltaTime * 10.0f);
                }
            }
            fDistantTurnRate = 0.0f;
            return;
        } else if (PipHFire == PipH2 && IK_Type == IKT_PIPH) {
            // FAKEMATCH: the original keeps the masks of the view angle and of the result apart.
            // The rotator that holds the difference here does that; what the original held it in is
            // not known.
            FLOAT Horizontal = SignedAngle(
                FRotator(0, (iYawPitchFromView & 0xffff) - Rotation.Yaw, 0).Yaw)
                * (1.0f / 12000.0f);
            if (Horizontal < -1.0f)
                Horizontal = -1.0f;
            else if (Horizontal > 1.0f)
                Horizontal = 1.0f;
            FLOAT Vertical = SignedAngle(iYawPitchFromView >> 16) * (1.0f / 9115.0f);
            if (Vertical < -1.0f)
                Vertical = -1.0f;
            else if (Vertical > 1.0f)
                Vertical = 1.0f;
            AnimateHanging(DeltaTime, Horizontal, Vertical);
            fDistantTurnRate = 0.0f;
            return;
        } else if (PipHFire == PipH4 && IK_Type == IKT_PIPH) {
            // FAKEMATCH: the original keeps the masks of the view angle and of the result apart.
            // The rotator that holds the difference here does that; what the original held it in is
            // not known.
            FLOAT Horizontal = SignedAngle(
                FRotator(0, (iYawPitchFromView & 0xffff) - Rotation.Yaw + 0x8000, 0).Yaw)
                * (1.0f / 16300.0f);
            if (Horizontal < -1.0f)
                Horizontal = -1.0f;
            else if (Horizontal > 1.0f)
                Horizontal = 1.0f;
            FLOAT Vertical = SignedAngle(iYawPitchFromView >> 16) * (1.0f / 10000.0f);
            if (Vertical < -1.0f)
                Vertical = -1.0f;
            else if (Vertical > 1.0f)
                Vertical = 1.0f;
            AnimateHanging(DeltaTime, Horizontal, Vertical);
            fDistantTurnRate = 0.0f;
            return;
        }

        if (!BTW && !(bBeginSpecial12Anim && Physics == PHYS_Ledge)) {
            if (Physics == PHYS_FollowParent) {
                AnimateGrabbed(DeltaTime);
                fDistantTurnRate = 0.0f;
                return;
            }
            if ((Physics == PHYS_OnPipe || Physics == PHYS_OnLadder) && bBeginSpecial12Anim) {
                AnimateClimbing(DeltaTime);
                fDistantTurnRate = 0.0f;
                return;
            }
            if (Physics != PHYS_RootMotion && Physics != PHYS_Linear && Physics != PHYS_OnPipe
                && Physics != PHYS_OnLadder && Physics != PHYS_Vandamme) {
                if (Level->TimeSeconds - 2.0f < fTimeOfFeetLedge) {
                    Instance->UpdateBlendAlpha(4, 1.0f, 1.0f);
                    for (INT i = 5; i <= 13; i++)
                        Instance->UpdateBlendAlpha(i, 0.0f, 1.e9f);
                    if (bIsLeftPart) {
                        Frame = 0.0f;
                        Instance->SetAnimFrame(5, Frame, 0);
                    } else {
                        Frame = 0.5f;
                        Instance->SetAnimFrame(5, Frame, 0);
                    }
                    fTimeOfFeetLedge = Level->TimeSeconds - 3.0f;
                }
                bBeginSpecial12Anim = 0;

                if (Physics != PHYS_Falling && !(MovementBlendStartTime > Level->TimeSeconds)) {
                    if ((Movement.X * Movement.X + Movement.Y * Movement.Y < 2.0f
                         && (Physics != PHYS_OnVerticalPlane || appFabs(Movement.Z) < 1.0f))
                        || Physics == PHYS_Ledge) {
                        if (bNoRunAnimation) {
                            Instance->UpdateBlendAlpha(4, Instance->GetBlendAlpha(1), 10.0f);
                            Instance->UpdateBlendAlpha(1, 0.0f, 10.0f);
                            bNoRunAnimation = 0;
                        }
                        UnkFunc_109b04d0(4, 14, BlendStep);
                        if (Physics == PHYS_Walking) {
                            BlendStep = DeltaTime * (1.0f / 0.15f);
                            FLOAT TurnAlpha = bIsCrouched ? 0.75f : 0.5f;
                            FLOAT TurnRate = SignedAngle(Rotation.Yaw - (INT)OldRotYaw) / DeltaTime;
                            if (fDistantTurnRate != 0.0f
                                && !(Role > ROLE_SimulatedProxy && DeltaTime >= 0.1f)
                                && !(DeltaTime >= 0.3f)
                                && (!Controller || !Controller->IsLocalPlayerController())) {
                                if (Role <= ROLE_SimulatedProxy)
                                    fDistantTurnRate = (fDistantTurnRate * (0.3f - DeltaTime)
                                                        + TurnRate * DeltaTime) * (1.0f / 0.3f);
                                else
                                    fDistantTurnRate = (fDistantTurnRate * (0.1f - DeltaTime)
                                                        + TurnRate * DeltaTime) * 10.0f;
                                TurnRate = fDistantTurnRate;
                            } else {
                                fDistantTurnRate = TurnRate;
                            }
                            FLOAT TurnAnimRate = appFabs(TurnRate) * (1.0f / 24000.0f);
                            UBOOL bTurnLeft = -TurnRate > 5000.0f;
                            UBOOL bTurnRight = -TurnRate < -5000.0f;
                            if (bTurnLeft) {
                                Instance->SetAnimSequence(2, TurnAnim);
                                Instance->UpdateBlendAlpha(2, TurnAlpha, BlendStep);
                                Instance->SetAnimRate(2, TurnAnimRate);
                            } else {
                                UnkFunc_109b04d0(2, 3, BlendStep);
                            }
                            if (bTurnRight) {
                                Instance->SetAnimSequence(3, TurnAnim);
                                Instance->UpdateBlendAlpha(3, TurnAlpha, BlendStep);
                                Instance->SetAnimRate(3, TurnAnimRate);
                            } else {
                                UnkFunc_109b04d0(3, 4, BlendStep);
                            }
                        } else {
                            UnkFunc_109b04d0(2, 4, BlendStep);
                            fDistantTurnRate = 0.0f;
                        }
                        OldRotYaw = Rotation.Yaw;
                        return;
                    }

                    UnkFunc_109b04d0(2, 4, BlendStep);
                    OldRotYaw = Rotation.Yaw;
                    fDistantTurnRate = 0.0f;
                    FVector Forward = Rotation.Vector();
                    if (Physics == PHYS_Walking || Physics == PHYS_OnVerticalPlane
                        || Physics == PHYS_FollowParent)
                        Forward.Z = 0.0f;
                    Forward = Forward.SafeNormal();
                    FVector Heading = Velocity.SafeNormal();
                    FVector Right = Forward ^ GMath_UnitZ;
                    Right = Right.SafeNormal();
                    FLOAT ForwardPart = Forward | Heading;
                    FLOAT RightPart = Right | Heading;
                    FLOAT ForwardAlpha = ForwardPart * ForwardPart;
                    FLOAT RightAlpha = RightPart * RightPart;

                    if (Physics == PHYS_Ledge) {
                        ForwardPart = 0.0f;
                        ForwardAlpha = 0.0f;
                        if (appFabs(Velocity.Size2D()) < 40.0f
                            || OldPhysics != PHYS_Ledge)
                            RightPart = 0.0f;
                        else if (RightPart > 0.0f)
                            RightPart = 1.0f;
                        else if (RightPart < 0.0f)
                            RightPart = -1.0f;
                        RightAlpha = RightPart * RightPart;
                        BlendStep = ZERO_ANIMATION_BLEND_TIME;
                    } else {
                        if (Physics == PHYS_OnPipeH) {
                            RightPart = 0.0f;
                            RightAlpha = 0.0f;
                            if (ForwardPart > 0.0f)
                                ForwardPart = 1.0f;
                            else if (ForwardPart < 0.0f)
                                ForwardPart = -1.0f;
                            if (fBlendCoeffWalkAnim < 120.0f)
                                ForwardPart = -ForwardPart;
                            ForwardAlpha = ForwardPart * ForwardPart;
                        }
                        if (ForwardAlpha > 0.0f) {
                            ForwardAlpha = 1.0f;
                            if (RightAlpha > 0.1f) {
                                if (ForwardPart > 0.0f)
                                    RightAlpha = (1.0f - RightAlpha) * ForwardStrafeBias
                                        + RightAlpha;
                                else
                                    RightAlpha = (1.0f - RightAlpha) * BackwardStrafeBias
                                        + RightAlpha;
                            }
                        }
                    }

                    FLOAT MoveRate;
                    if (Physics != PHYS_Walking && Physics != PHYS_FollowParent
                        && Physics != PHYS_OnVerticalPlane && Physics != PHYS_Repositionnal) {
                        MoveRate = Instance->GetActiveAnimRate(5);
                        if (ForwardAnim != Instance->GetActiveSequence(5)) {
                            if (Instance->GetBlendAlpha(10) < Instance->GetBlendAlpha(5))
                                Instance->CopyAnimation(5, 10);
                            Instance->SetAnimSequence(5, ForwardAnim);
                            if (Instance->GetBlendAlpha(11) < Instance->GetBlendAlpha(6))
                                Instance->CopyAnimation(6, 11);
                            Instance->SetAnimSequence(6, ForwardAnim);
                        }
                        if (RightAnim != Instance->GetActiveSequence(7)) {
                            if (Instance->GetBlendAlpha(12) < Instance->GetBlendAlpha(7))
                                Instance->CopyAnimation(5, 12);
                            Instance->SetAnimSequence(7, RightAnim);
                            if (Instance->GetBlendAlpha(13) < Instance->GetBlendAlpha(8))
                                Instance->CopyAnimation(8, 13);
                            Instance->SetAnimSequence(8, RightAnim);
                        }
                        if (ForwardPart >= 0.0f) {
                            Instance->UpdateBlendAlpha(5, ForwardAlpha, BlendStep);
                            Instance->UpdateBlendAlpha(6, 0.0f, BlendStep);
                        } else {
                            Instance->UpdateBlendAlpha(5, 0.0f, BlendStep);
                            Instance->UpdateBlendAlpha(6, ForwardAlpha, BlendStep);
                        }
                        if (RightPart >= 0.0f) {
                            Instance->UpdateBlendAlpha(7, RightAlpha, BlendStep);
                            Instance->UpdateBlendAlpha(8, 0.0f, BlendStep);
                        } else {
                            Instance->UpdateBlendAlpha(7, 0.0f, BlendStep);
                            Instance->UpdateBlendAlpha(8, RightAlpha, BlendStep);
                        }
                        INT i;
                        for (i = 9; i <= 13; i++)
                            Instance->UpdateBlendAlpha(i, 0.0f, BlendStep);
                        Instance->UpdateBlendAlpha(4, 0.0f, BlendStep);
                        for (i = 4; i <= 13; i++)
                            Instance->SetAnimRate(i, MoveRate / Instance->GetActiveAnimRate(i));
                        for (i = 6; i <= 13; i++)
                            Instance->SetAnimFrame(i, Frame, 0);
                        return;
                    }

                    FLOAT ForwardSpeed = Forward | Velocity;
                    FLOAT RightSpeed = Right | Velocity;
                    if (Physics == PHYS_OnVerticalPlane)
                        ForwardSpeed = Velocity.Z;
                    if (bNoRunAnimation)
                        Instance->UpdateBlendAlpha(1, 1.0f, DeltaTime * 10.0f);
                    FLOAT AbsRightSpeed = appFabs(RightSpeed);
                    MoveRate = (appFabs(ForwardSpeed) + AbsRightSpeed) / fBlendCoeffWalkAnim;
                    FLOAT SideAlpha;
                    if (AbsRightSpeed > 1.0f)
                        SideAlpha = 1.0f / (appFabs(ForwardSpeed / RightSpeed) + 1.0f);
                    else
                        SideAlpha = 0.0f;

                    if (ForwardAnim != Instance->GetActiveSequence(5)) {
                        Instance->CopyAnimation(5, 10);
                        Instance->SetBlendAlpha(10, Instance->GetBlendAlpha(5));
                        Instance->CopyAnimation(6, 11);
                        Instance->SetBlendAlpha(11, Instance->GetBlendAlpha(6));
                        Instance->SetAnimSequence(5, ForwardAnim);
                        Instance->SetAnimSequence(6, ForwardAnim);
                    }
                    if (RightAnim != Instance->GetActiveSequence(8)) {
                        if (SPawnType == SPAWNOFFENSE) {
                            Instance->CopyAnimation(7, 12);
                            Instance->SetBlendAlpha(12, Instance->GetBlendAlpha(7));
                            Instance->SetAnimSequence(7, RightAnim);
                        }
                        Instance->CopyAnimation(8, 13);
                        Instance->SetBlendAlpha(13, Instance->GetBlendAlpha(8));
                        Instance->SetAnimSequence(8, RightAnim);
                    }
                    if (LeftAnim != Instance->GetActiveSequence(7) && SPawnType == SPAWNDEFENSE) {
                        Instance->CopyAnimation(7, 12);
                        Instance->SetBlendAlpha(12, Instance->GetBlendAlpha(7));
                        Instance->SetAnimSequence(7, LeftAnim);
                    }
                    if (RunAnim != Instance->GetActiveSequence(4)) {
                        if (bNoRunAnimation) {
                            Instance->SetBlendAlpha(4, Instance->GetBlendAlpha(1));
                            Instance->SetBlendAlpha(1, 0.0f);
                            bNoRunAnimation = 0;
                        }
                        Instance->CopyAnimation(4, 9);
                        Instance->SetBlendAlpha(9, Instance->GetBlendAlpha(4));
                        Instance->SetAnimSequence(4, RunAnim);
                    }

                    FLOAT MoveAlpha = 1.0f;
                    FLOAT WalkAlpha = 1.0f;
                    FLOAT RunRange = fRunSpeedLimit - fWalkSpeedLimit;
                    if (RunRange > 0.0f && !bIsCrouched && MoveRate < GMinWalkRate
                        && fBlendCoeffWalkAnim != 385.0f) {
                        MoveAlpha = MoveRate / GMinWalkRate;
                        MoveRate = GMinWalkRate;
                        if (MoveAlpha < 1.0f)
                            WalkAlpha = 1.0f - SideAlpha;
                    }
                    if (ForwardSpeed >= 0.0f) {
                        if (MoveAlpha < 1.0f) {
                            if (RunRange < 0.0f)
                                Instance->UpdateBlendAlpha(5, 0.0f, BlendStep);
                            else
                                Instance->UpdateBlendAlpha(4, 0.0f, BlendStep);
                            if (fRunSpeedLimit - fWalkSpeedLimit < 0.0f)
                                Instance->UpdateBlendAlpha(4, WalkAlpha * MoveAlpha, BlendStep);
                            else
                                Instance->UpdateBlendAlpha(5, WalkAlpha * MoveAlpha, BlendStep);
                        } else {
                            if (appFabs(SideAlpha) < 0.7f && RunAnim != NAME_None) {
                                FLOAT Speed = appFabs(ForwardSpeed);
                                FLOAT RunAlpha;
                                if (RunRange < 0.0f) {
                                    RunAlpha = (Speed - fRunSpeedLimit)
                                        / (fWalkSpeedLimit - fRunSpeedLimit);
                                    if (RunAlpha < 0.0f)
                                        RunAlpha = 0.0f;
                                    else if (RunAlpha > 1.0f)
                                        RunAlpha = 1.0f;
                                    RunAlpha = 1.0f - RunAlpha;
                                } else {
                                    RunAlpha = (Speed - fWalkSpeedLimit) / RunRange;
                                    if (RunAlpha < 0.0f)
                                        RunAlpha = 0.0f;
                                    else if (RunAlpha > 1.0f)
                                        RunAlpha = 1.0f;
                                }
                                MoveRate = (appFabs(RightSpeed) + Speed)
                                    * (RunAlpha / fBlendCoeffRunAnim
                                       + (1.0f - RunAlpha) / fBlendCoeffWalkAnim);
                                WalkAlpha = 1.0f - RunAlpha;
                                if (RunAlpha > 0.0f) {
                                    if (bNoRunAnimation)
                                        Instance->UpdateBlendAlpha(4, 0.0f, 10.0f);
                                    else
                                        Instance->UpdateBlendAlpha(4, 1.0f, BlendStep);
                                } else {
                                    Instance->UpdateBlendAlpha(4, 0.0f, BlendStep);
                                }
                            } else {
                                Instance->UpdateBlendAlpha(4, 0.0f, BlendStep);
                            }
                            Instance->UpdateBlendAlpha(5, WalkAlpha * MoveAlpha, BlendStep);
                        }
                        Instance->UpdateBlendAlpha(6, 0.0f, BlendStep);
                    } else {
                        Instance->UpdateBlendAlpha(5, 0.0f, BlendStep);
                        Instance->UpdateBlendAlpha(6, WalkAlpha * MoveAlpha, BlendStep);
                        Instance->UpdateBlendAlpha(4, 0.0f, BlendStep);
                    }
                    if (RightPart >= 0.0f) {
                        Instance->UpdateBlendAlpha(7, MoveAlpha * SideAlpha, BlendStep);
                        Instance->UpdateBlendAlpha(8, 0.0f, BlendStep);
                    } else {
                        Instance->UpdateBlendAlpha(7, 0.0f, BlendStep);
                        Instance->UpdateBlendAlpha(8, MoveAlpha * SideAlpha, BlendStep);
                    }
                    INT i;
                    for (i = 9; i <= 13; i++)
                        Instance->UpdateBlendAlpha(i, 0.0f, BlendStep);
                    Instance->SetAnimRate(5, MoveRate);
                    for (i = 6; i <= 13; i++)
                        Instance->SetAnimFrame(i, Frame, 0);
                    Instance->SetAnimFrame(4, Frame, 0);
                    if (bNoRunAnimation)
                        Instance->SetAnimFrame(1, Frame, 0);
                } else {
                    UnkFunc_109b04d0(2, 14, BlendStep);
                    if (Physics == PHYS_Falling && bIsRolling) {
                        FLOAT RollFrame = Instance->GetActiveFrame(15);
                        if (RollFrame > 0.65f) {
                            UnkFunc_109b04d0(15, 16, BlendStep);
                            if (Instance->GetBlendAlpha(15) == 0.0f)
                                bIsRolling = 0;
                            if (RollFrame >= 1.0f) {
                                UnkFunc_109b04d0(15, 16, 100000.0f);
                                bIsRolling = 0;
                            }
                        }
                    }
                    OldRotYaw = Rotation.Yaw;
                    fDistantTurnRate = 0.0f;
                }
            } else {
                UnkFunc_109b04d0(2, 14, ZERO_ANIMATION_BLEND_TIME);
                fDistantTurnRate = 0.0f;
            }
        } else {
            AnimateAgainstWall(DeltaTime);
            fDistantTurnRate = 0.0f;
        }
    } else {
        for (INT i = 1; i <= 24; i++) {
            Instance->UpdateBlendAlpha(i, 0.0f, DeltaTime * 10.0f);
            Instance->SetAnimRate(i, 0.0f);
        }
        fDistantTurnRate = 0.0f;
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASBasePawn::*PawnAnimation)(FLOAT);
PawnAnimation Driver_UpdateMovementAnimation() { return &ASBasePawn::UpdateMovementAnimation; }
