// pawn_replication.cpp -- the replication list of ASBasePawn (SBase)

#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_replication.h"
#include "sbase_pawn_moves.h"

// The property is looked up once for the whole array; each element has an index of its own.
#define DOREP_ARRAY(Class, Field) \
    { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        for (DWORD Element = 0; Element < sizeof(Field) / sizeof(Field[0]); Element++) \
            if (NEQ(Field[Element], ((Class *)Recent)->Field[Element], Map, Channel)) \
                *Ptr++ = Property_##Field->RepIndex + Element; \
    }

// ASBasePawn::GetOptimizedRepList
INT *ASBasePawn::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASBasePawn, PoisonnedBy);
        DOREP(ASBasePawn, bGasMask);
        DOREP(ASBasePawn, bPoisonned);
        DOREP_OBJECT(ASBasePawn, UsedObject);
        DOREP(AActor, Role);
        DOREP(AActor, RemoteRole);
        DOREP(AActor, bTearOff);
        DOREP(AActor, bEMFIsOn);
        DOREP(AActor, EMFOpacity);
        DOREP(AActor, EMFIntensity);
        DOREP(AActor, HeatIntensity);
        DOREP(AActor, bHidden);
        DOREP_OBJECT(AActor, AmbientSound);
        DOREP(ASBasePawn, HandItem);
        DOREP(ASBasePawn, CarriedFlag);
        DOREP(ASBasePawn, m_AttackedBy);
        DOREP(ASBasePawn, m_AttackTarget);
        DOREP(ASBasePawn, m_InteractionTarget);
        DOREP(ASBasePawn, m_PawnToTerminate);
        DOREP(ASBasePawn, bCanBeGrabbed);
        DOREP(ASBasePawn, bSpyBulletOn);
        DOREP(ASBasePawn, iTeamSpying);
        DOREP_ARRAY(ASBasePawn, aGadgetType);
        DOREP(ASBasePawn, aBackPackOwner_A);
        DOREP(ASBasePawn, aNbChargesGad_Mate_A0);
        DOREP(ASBasePawn, aNbChargesGad_Mate_A1);
        DOREP(ASBasePawn, aNbChargesGad_Mate_A2);
        DOREP(ASBasePawn, aNbChargesGad_Mate_A3);
        DOREP(ASBasePawn, aIDGad_Mate_A0);
        DOREP(ASBasePawn, aIDGad_Mate_A1);
        DOREP(ASBasePawn, aIDGad_Mate_A2);
        DOREP(ASBasePawn, aIDGad_Mate_A3);
        DOREP(ASBasePawn, aBackPackOwner_B);
        DOREP(ASBasePawn, aNbChargesGad_Mate_B0);
        DOREP(ASBasePawn, aNbChargesGad_Mate_B1);
        DOREP(ASBasePawn, aNbChargesGad_Mate_B2);
        DOREP(ASBasePawn, aNbChargesGad_Mate_B3);
        DOREP(ASBasePawn, aIDGad_Mate_B0);
        DOREP(ASBasePawn, aIDGad_Mate_B1);
        DOREP(ASBasePawn, aIDGad_Mate_B2);
        DOREP(ASBasePawn, aIDGad_Mate_B3);
        DOREP(ASBasePawn, aNbChargesGad0);
        DOREP(ASBasePawn, aNbChargesGad1);
        DOREP(ASBasePawn, aNbChargesGad2);
        DOREP(ASBasePawn, aNbChargesGad3);
        if (bNetInitial) {
            DOREP(ASBasePawn, WeaponLoaded);
            DOREP(APawn, bIsCrouched);
            DOREP(ASBasePawn, m_PawnNoMoreGrabbed);
            DOREP(ASBasePawn, PipHFire);
            DOREP(ASBasePawn, BTW);
            DOREP(ASBasePawn, IK_Type);
            DOREP(ASBasePawn, bBeginSpecial12Anim);
            DOREP(AActor, Physics);
            if (RemoteRole == ROLE_SimulatedProxy) {
                DOREP_ARRAY(ASBasePawn, AllActions);
                DOREP(ASBasePawn, iNbActionForDistantClient);
                DOREP(ASBasePawn, fRepTimeOfLastActionChange);
                DOREP(ASBasePawn, ZoneConfigForClient);
            }
        }
        if (bNetOwner) {
            DOREP(ASBasePawn, MyWeapon);
            if (replicateGadgets) {
                DOREP(ASBasePawn, MyGadget);
                replicateGadgets = 0;
            }
        }
    }

    if (RemoteRole == ROLE_SimulatedProxy) {
        DOREP_OBJECT(AActor, Base);
        if (!bNetOwner) {
            FLOAT SpareRate = Max(0.f, 1.f - (FLOAT)Channel->Connection->UnAckBunches
                                               / Channel->Connection->Driver->maxAcceptableUnAckBunch);
            FLOAT UpdatePeriod = 0.3f - SpareRate * 0.21f;
            bool bSendPosition = OldPhysics != Physics || initSlowReplication;

            if (((ASBasePawn *)Recent)->fRepTimeOfLastActionChange < fRepTimeOfLastActionChange)
                bSendPosition = true;
            if (bSendPosition || (Physics != PHYS_RootMotion && Physics != PHYS_12)) {
                FLOAT Elapsed = Level->TimeSeconds - Channel->LastPositionTime;
                bSendPosition |= Level->TimeSeconds - Channel->LastPositionTime >= 0.7f
                    || initSlowReplication;
                if (!bSendPosition) {
                    if (((ASBasePawn *)Recent)->Velocity != Velocity && Velocity.IsZero()) {
                        bSendPosition = true;
                    } else if (Level->TimeSeconds - Channel->LastPositionTime >= UpdatePeriod) {
                        FVector OldVelocity = ((ASBasePawn *)Recent)->Velocity;
                        if (Physics == PHYS_Falling)
                            OldVelocity.Z -= Elapsed * 1500.f;
                        FLOAT SpeedSquared = Velocity.SizeSquared();
                        if ((OldVelocity - Velocity).SizeSquared() > SpeedSquared * 0.2f) {
                            bSendPosition = true;
                        } else {
                            FVector Predicted = ((ASBasePawn *)Recent)->Location
                                + ((ASBasePawn *)Recent)->Velocity * Elapsed;
                            if (Physics == PHYS_Falling)
                                Predicted.Z -= Elapsed * Elapsed * 750.f;
                            bSendPosition = (Location - Predicted).SizeSquared()
                                > (SpeedSquared > 1.f ? 30.f : 1.f);
                        }
                    }
                }

                if (Level->TimeSeconds - Channel->LastRotationTime >= UpdatePeriod
                    || initSlowReplication) {
                    DOREP(ASBasePawn, iDesiredYawPitch);
                    DOREP(ASBasePawn, iYawPitchFromView);
                    if (!bSendPosition) {
                        DOREP(AActor, Rotation);
                    }
                    Channel->LastRotationTime = Level->TimeSeconds;
                } else if (!bSendPosition && SpareRate > 0.5f) {
                    INT YawDifference = (((ASBasePawn *)Recent)->Rotation.Yaw - Rotation.Yaw)
                        & 0xffff;
                    if (YawDifference > 0x7fff)
                        YawDifference = 0x10000 - YawDifference;
                    if (YawDifference > 1800) {
                        DOREP(AActor, Rotation);
                    }
                }
                if (bSendPosition) {
                    Channel->LastPositionTime = Level->TimeSeconds;
                    initSlowReplication = 0;
                    bSendPosition = true;
                }

                bCompressedPosition = 1;
                if (bSendPosition) {
                    // FAKEMATCH: the original most likely assigns Rotation and Velocity
                    // directly; the two references make the compiler take both addresses first.
                    FRotator &NewRotation = Rotation;
                    FVector &NewVelocity = Velocity;
                    PawnPosition.Location = Location * 10.f;
                    PawnPosition.Rotation = NewRotation;
                    PawnPosition.Velocity = NewVelocity;
                    ASPlayerController *Receiver = (ASPlayerController *)Channel->Connection->Actor;
                    if (Level->TimeSeconds - fRepTimeOfLastActionChange < 0.4f) {
                        INT LowActions, HighActions;
                        CompressActions(LowActions, HighActions, AllActions[0], AllActions[1],
                                        AllActions[2], AllActions[3], AllActions[4],
                                        AllActions[5], iNbActionForDistantClient);
                        if (((ASBasePawn *)Recent)->fRepTimeOfLastActionChange
                            < fRepTimeOfLastActionChange)
                            Receiver->eventReliableSendPawnPositionAndActions(
                                this, PawnPosition, LowActions, HighActions,
                                fRepTimeOfLastActionChange, ZoneConfigForClient, m_AttackTarget,
                                m_AttackedBy, SpecialYaw);
                        else
                            Receiver->eventSendPawnPositionAndActions(
                                this, PawnPosition, LowActions, HighActions,
                                fRepTimeOfLastActionChange, ZoneConfigForClient, m_AttackTarget,
                                m_AttackedBy, SpecialYaw);
                        ((ASBasePawn *)Recent)->fRepTimeOfLastActionChange =
                            fRepTimeOfLastActionChange;
                    } else {
                        Receiver->eventSendPawnPosition(this, PawnPosition);
                    }
                    ((ASBasePawn *)Recent)->Location = Location;
                    ((ASBasePawn *)Recent)->Rotation = Rotation;
                    ((ASBasePawn *)Recent)->Velocity = Velocity;
                } else if (Level->TimeSeconds - fRepTimeOfLastActionChange < 0.15f) {
                    INT LowActions, HighActions;
                    CompressActions(LowActions, HighActions, AllActions[0], AllActions[1],
                                    AllActions[2], AllActions[3], AllActions[4], AllActions[5],
                                    iNbActionForDistantClient);
                    ASPlayerController *Receiver = (ASPlayerController *)Channel->Connection->Actor;
                    Receiver->eventSendPawnActions(this, LowActions, HighActions,
                                                   fRepTimeOfLastActionChange,
                                                   ZoneConfigForClient, m_AttackTarget,
                                                   m_AttackedBy, SpecialYaw);
                }
            }
            if (!bTearOff && Level->TimeSeconds - Channel->LastFullUpdateTime < 0.09f) {
                DOREP_OBJECT(APawn, PlayerReplicationInfo);
                return Ptr;
            }
        }
    }
    Channel->LastFullUpdateTime = Level->TimeSeconds;

    if (bTearOff && StaticClass()->ClassFlags & CLASS_NativeReplication
        && Role == ROLE_Authority && bNetDirty) {
        DOREP(APawn, TearOffMomentum);
    }
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(APawn, Health);
    }
    if (Role == ROLE_Authority && bNetDirty) {
        DOREP_OBJECT(APawn, PlayerReplicationInfo);
        DOREP(APawn, Health);
        if ((bNetOwner || ((ASBasePawn *)Recent)->Controller)
            && (!Controller || Map->CanSerializeObject(Controller))) {
            DOREP_OBJECT(APawn, Controller);
        }
        DOREP(APawn, HitDamageType);
        DOREP(APawn, TakeHitLocation);
        DOREP(APawn, AnimAction);
        DOREP(APawn, bSimulateGravity);
        if (!bTearOff) {
            DOREP(APawn, TearOffMomentum);
        }
    }
    return Ptr;
}

// The link reads the functions below as context. Other sources record them.

// Six 9-bit action values and a 3-bit value in two words. The structure and member names are
// invented; the widths come from the masks.
struct FCompressedActions {
    DWORD ActionA : 9;
    DWORD ActionB : 9;
    DWORD ActionC : 9;
    DWORD Extra : 3;
    DWORD ActionD : 9;
    DWORD ActionE : 9;
    DWORD ActionF : 9;
};

// ASBasePawn::CompressActions
__declspec(noinline) void ASBasePawn::CompressActions(INT &Low, INT &High, INT ActionA,
                                                      INT ActionB, INT ActionC, INT ActionD,
                                                      INT ActionE, INT ActionF, BYTE Extra)
{
    FCompressedActions Packed;

    Packed.ActionA = ActionA;
    Packed.ActionB = ActionB;
    Packed.ActionC = ActionC;
    Packed.ActionD = ActionD;
    Packed.ActionE = ActionE;
    Packed.ActionF = ActionF;
    Packed.Extra = Extra;
    Low = ((INT *)&Packed)[0];
    High = ((INT *)&Packed)[1];
}

struct ASPlayerController_eventSendPawnActions_Parms {
    ASBasePawn *WhichPawn;
    INT Val0;
    INT Val1;
    FLOAT fRepTimeOfLastActionChange;
    BYTE ZoneConfigForClient;
    AActor *Target;
    AActor *AttackedBy;
    INT iSpecialYaw;
};

// ASPlayerController::eventSendPawnActions
__declspec(noinline) void ASPlayerController::eventSendPawnActions(
    ASBasePawn *WhichPawn, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
    BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw)
{
    ASPlayerController_eventSendPawnActions_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnActions, 0), &Parms, 0);
}

struct ASPlayerController_eventSendPawnPosition_Parms {
    ASBasePawn *WhichPawn;
    FCompressedPosition CompPosition;
};

// ASPlayerController::eventSendPawnPosition
__declspec(noinline) void ASPlayerController::eventSendPawnPosition(
    ASBasePawn *WhichPawn, FCompressedPosition CompPosition)
{
    ASPlayerController_eventSendPawnPosition_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPosition, 0), &Parms, 0);
}

struct ASPlayerController_eventSendPawnPositionAndActions_Parms {
    ASBasePawn *WhichPawn;
    FCompressedPosition CompPosition;
    INT Val0;
    INT Val1;
    FLOAT fRepTimeOfLastActionChange;
    BYTE ZoneConfigForClient;
    AActor *Target;
    AActor *AttackedBy;
    INT iSpecialYaw;
};

// ASPlayerController::eventSendPawnPositionAndActions
__declspec(noinline) void ASPlayerController::eventSendPawnPositionAndActions(
    ASBasePawn *WhichPawn, FCompressedPosition CompPosition, INT Val0, INT Val1,
    FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
    AActor *AttackedBy, INT iSpecialYaw)
{
    ASPlayerController_eventSendPawnPositionAndActions_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPositionAndActions, 0), &Parms, 0);
}

struct ASPlayerController_eventReliableSendPawnPositionAndActions_Parms {
    ASBasePawn *WhichPawn;
    FCompressedPosition CompPosition;
    INT Val0;
    INT Val1;
    FLOAT fRepTimeOfLastActionChange;
    BYTE ZoneConfigForClient;
    AActor *Target;
    AActor *AttackedBy;
    INT iSpecialYaw;
};

// ASPlayerController::eventReliableSendPawnPositionAndActions
__declspec(noinline) void ASPlayerController::eventReliableSendPawnPositionAndActions(
    ASBasePawn *WhichPawn, FCompressedPosition CompPosition, INT Val0, INT Val1,
    FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
    AActor *AttackedBy, INT iSpecialYaw)
{
    ASPlayerController_eventReliableSendPawnPositionAndActions_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_ReliableSendPawnPositionAndActions, 0), &Parms, 0);
}
