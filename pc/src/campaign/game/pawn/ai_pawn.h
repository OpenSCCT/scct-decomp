// ai_pawn.h -- AEAIPawn, a computer character
#ifndef CAMPAIGN_GAME_PAWN_AI_PAWN_H
#define CAMPAIGN_GAME_PAWN_AI_PAWN_H

#include "echelon_pawn.h"
#include "../ai/transition_controller.h"
#include "../event_names.h"

class UWeather;
class UTexture;
class UClass;
class ANavMeshActor;
class AEPawn;
class AActor;
class AEAIController;
class AEAIPawn;
class AEAccessory;
class USound;
class UStaticMesh;

// How a pawn asks for a transition and how it starts one. The parameters are those of TestForStartWalk and
// PushStartWalkTransition.
typedef UBOOL (*TransitionTestMethod)(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture);
typedef void (*PushTransitionMethod)(AEAIPawn *EPawn, const FVector &vWantedDirection,
    const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag, UBOOL &bCurrentTransitionCanBeInterupted,
    FLOAT fTargetMovementRatio, FLOAT f2DDistanceToDest);

// Echelon.EAIPawn: 0x1698 bytes
class AEAIPawn : public AEPawn {
public:
    DWORD m_bDontStopForThisDestination : 1;
    DWORD m_bAutomaticallyAvoidSam : 1;
    DWORD m_bBlockTurnOnSpot : 1;
    DWORD bInitMesh : 1;
    DWORD bEyeInfoComputed : 1;
    DWORD IsElite : 1;
    AEAIController *AI;
    USound *GearSoundWalk;
    USound *GearSoundRun;
    FRotator LastFlashlightBoneRotation;
    FLOAT fCurrentAngle;
    AEAIPawn *m_pLastSwicthPawn;
    FLOAT m_fLastSwitchTimer;
    AEAccessory *m_Helmet;
    UStaticMesh *m_HelmetMesh;
    FName m_HelmetTagName;
    INT m_iOpenDoorType;
    FVector m_EyeLocation;
    FVector m_EyeDirection;
    FCoords m_EyeCoords;

    virtual ~AEAIPawn() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();  // 8: 0x31dc30
    virtual INT IsBlockedBy(const AActor *Other, DWORD TraceFlags) const;  // 42: 0x3185a0
    virtual void Spawned();  // 51: 0x31a160
    virtual void PostScriptDestroyed();  // 61: 0x318e80
    virtual void NotifyBump(AActor *Other, INT Pill);  // 64: 0x31ba20
    virtual void RemoveSubNavMeshReferences(ANavMeshActor *NavMeshActor,
        FName SubNavMeshID);  // 98: 0x318ef0
    virtual UBOOL CheckVisibilityCone(FVector &Point);  // 123: 0x31bfe0
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex,
        const FZoneBits *_zonebits = 0);  // 142: 0x318c30
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &smeshes,
        const FZoneBits *_zonebits = 0);  // 143: 0x31dff0
    virtual void TouchRain(UWeather *poWeather = 0);  // 150: 0x31a040
    virtual void UnTouchRain(UWeather *poWeather = 0);  // 151: 0x3185e0
    virtual void SetBasicPatternClass(UClass *BasePatternClass);  // 169: 0x318450
    virtual UClass *GetBasicPatternClass();  // 170: 0x318460
    virtual void SwitchInventory(INT Index1, INT Index2);  // 171: 0x318ec0
    virtual void AddInventory(UClass *EInventoryItemClass);  // 172: 0x31df50
    virtual void DelInventory(INT Index);  // 173: 0x31dd00
    virtual TArray<UClass *> GetInventory();  // 174: 0x31df70
    virtual UBOOL IsReallyDisable();  // 175: 0x318480
    virtual void SetStress(UBOOL bCheckIfDisable = 1);  // 176: 0x318be0
    virtual void SendPostAttackPatternEvent();  // 177: 0x318c70
    virtual void VirtualSlot178();  // 178: 0x318470
    virtual void DisableAIToggled(UBOOL bDisable);  // 184: 0x31a050
    virtual void DrawDebugInfo(FRenderInterface *RI);  // 186: 0x3195a0
    virtual void PutHelmet();  // 189: 0x31dda0
    virtual void ChooseDeath(INT PillTag, const FVector &Momentum, EDamageType DamageType);  // 190: 0x319830
    virtual FLOAT GetMoveSpeed(INT MoveFlag);  // 192: 0x318aa0
    virtual void GetEyeInfo(FVector &EyeLocation, FVector &EyeDirection,
        FCoords *pEyeCoords = 0);  // 193: 0x319010
    virtual UBOOL CheckNearVision(FVector &Point, INT EnemyIndex);  // 194: 0x31bec0
    virtual void CollectPoints(TArray<FVector> &Points);  // 197: 0x31d2d0
    virtual void VirtualSlot200(INT);  // 200: 0x31d310
    virtual void VirtualSlot201(INT);  // 201: 0x318c90
    virtual void VirtualSlot202();  // 202: 0x318cb0
    virtual void VirtualSlot204();  // 204: 0x318620
    virtual void RemoveMesh();  // 205: 0x318bb0
    virtual void RestoreMesh();  // 206: 0x31c320

    // The names are invented.
    void GetWalkAnim(INT MoveFlag, AEAIPawn *Other, FLOAT &Rate, FName &Anim);          // 0x31a960
    FLOAT GetStartFrame(const FName &Anim, FLOAT Speed1, FLOAT Speed2, FLOAT Speed3, FLOAT &Rate);  // 0x31b8f0

    // New virtual functions, with their slots.
    virtual UBOOL CheckConeOfVision(FVector &Point, INT EnemyIndex = 0);  // 208: 0x3185f0
    virtual TransitionTestMethod GetTransitionTestMethod(eTransitionCategory eCategory);  // 209: 0x31dad0
    virtual PushTransitionMethod GetPushTransitionMethod(eTransitionCategory eCategory);  // 210: 0x31cc10
    virtual UBOOL CanSwitchBrain(AEAIPawn *pOther);  // 211: 0x318640

    void GetBoneNames(TArray<FVector> &Points);
    void AimFlashlight(FVector &Focus);
    void ResetFlashlightBone();
    static UBOOL TestForStartWalk(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
        const FVector &vOldDestination, const FVector &vCurrentDestination,
        const FVector &vCurrentDirection, const FVector &vWantedDirection, FVector vDistToGoal,
        UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture);
    static UBOOL TestForStartRun(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
        const FVector &vOldDestination, const FVector &vCurrentDestination,
        const FVector &vCurrentDirection, const FVector &vWantedDirection, FVector vDistToGoal,
        UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture);
    static UBOOL TestFor180DegreeTurn(AEAIPawn *EPawn, eTestOrigin eOrigin,
        MoveFlags eCurrentMoveFlag, const FVector &vOldDestination,
        const FVector &vCurrentDestination, const FVector &vCurrentDirection,
        const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal,
        UBOOL bGoingToFurniture);
    static UBOOL TestForTurnOnSpot(AEAIPawn *EPawn, eTestOrigin eOrigin,
        MoveFlags eCurrentMoveFlag, const FVector &vOldDestination,
        const FVector &vCurrentDestination, const FVector &vCurrentDirection,
        const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal,
        UBOOL bGoingToFurniture);
    static UBOOL TestForWalkStop(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
        const FVector &vOldDestination, const FVector &vCurrentDestination,
        const FVector &vCurrentDirection, const FVector &vWantedDirection, FVector vDistToGoal,
        UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture);
    static UBOOL TestForRunStop(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
        const FVector &vOldDestination, const FVector &vCurrentDestination,
        const FVector &vCurrentDirection, const FVector &vWantedDirection, FVector vDistToGoal,
        UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture);
    static UBOOL TestForSwitchPos(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
        const FVector &vOldDestination, const FVector &vCurrentDestination,
        const FVector &vCurrentDirection, const FVector &vWantedDirection, FVector vDistToGoal,
        UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture);
    static void PushSwitchPosTransition(AEAIPawn *EPawn, AEAIPawn *pOther,
        MoveFlags eCurrentMoveFlag);
    static void PushStartWalkTransition(AEAIPawn *EPawn, const FVector &vWantedDirection,
        const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag,
        UBOOL &bCurrentTransitionCanBeInterupted, FLOAT fTargetMovementRatio,
        FLOAT f2DDistanceToDest);
    static void PushStartRunTransition(AEAIPawn *EPawn, const FVector &vWantedDirection,
        const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag,
        UBOOL &bCurrentTransitionCanBeInterupted, FLOAT fFloat1, FLOAT fFloat2);
    static void Push180DegreeTurnTransition(AEAIPawn *EPawn, const FVector &vWantedDirection,
        const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag,
        UBOOL &bCurrentTransitionCanBeInterupted, FLOAT fFloat1, FLOAT fFloat2);
    static void PushTurnOnSpotTransition(AEAIPawn *EPawn, const FVector &vWantedDirection,
        const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag,
        UBOOL &bCurrentTransitionCanBeInterupted, FLOAT fFloat1, FLOAT fFloat2);
    static UBOOL TestDestination(AEAIPawn *EPawn, eCommandAnimType eAnimType, FLOAT fAngle,
        FLOAT f2DDistanceToDest, FVector &out_TestLocation);
    static void PushStartWalkCommands(AEAIPawn *EPawn, UBOOL bTurningRight,
        const FVector &vNormalizedDir, const FVector &vCurrentDirection,
        MoveFlags eCurrentMoveFlag, FLOAT fTargetMovementRatio, const FVector &vDestination);
    static void PushTurnOnSpotCommands(AEAIPawn *EPawn, const FVector &vWantedDirection,
        const FVector &vCurrentDirection, MoveFlags eCurrentMoveFlag);
    static UBOOL CanPerformSwitchTransition(AEAIPawn *EPawn);
    UBOOL TestWalkStopFeet(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed,
        FLOAT fDistance, FLOAT &fStopTime, UBOOL bRight);
    FLOAT ComputeAnimPercent(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed,
        FLOAT fStopDistance, FLOAT &fStopTime);
    UBOOL TestWalkFinalFrame(FLOAT fPercentAtGoal, UBOOL bRight, FLOAT fSlowdownDistance);
    UBOOL TestRunStopFeet(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed,
        FLOAT fDistance, FLOAT &fStopTime, UBOOL bRight);
    UBOOL TestRunFinalFrame(FLOAT fPercentAtGoal, UBOOL bRight, FLOAT fSlowdownDistance);
    void GetTurnAnims(eCommandAnimType eAnimType, FLOAT fAngle, AEPawn *EPawn, FName &out_Anim1,
        FName &out_Anim2);
    void GetSwitchAnim(MoveFlags eCurrentMoveFlag, AEAIPawn *pOther, FLOAT &out_fRate,
        FName &out_Anim);

    void execBumpedByDoor(FFrame &Stack, void *const Result);
    void execFindDistanceToFirstDoorOnPath(FFrame &Stack, void *const Result);
    void execSetupHelmet(FFrame &Stack, void *const Result);
    void execCheckForBreathing(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x31a1c0
    UBOOL CanPerform180DegreeTurn();

    // Events that the scripts define.
    BYTE eventUpdateMoveFlagState(BYTE NewMoveFlags, UBOOL _bForceAware)
    {
        struct {
            BYTE NewMoveFlags;
            UBOOL _bForceAware;
            BYTE ReturnValue;
        } Parms;
        Parms.NewMoveFlags = NewMoveFlags;
        Parms._bForceAware = _bForceAware;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_UpdateMoveFlagState), &Parms);
        return Parms.ReturnValue;
    }
    void eventSpecialTick(FLOAT DeltaTime)
    {
        struct {
            FLOAT DeltaTime;
        } Parms;
        Parms.DeltaTime = DeltaTime;
        ProcessEvent(FindFunctionChecked(ECHELON_SpecialTick), &Parms);
    }
    void eventSetSpecialSet(FAnimSet NewSet, UBOOL bIsSetA)
    {
        struct {
            FAnimSet NewSet;
            UBOOL bIsSetA;
        } Parms;
        Parms.NewSet = NewSet;
        Parms.bIsSetA = bIsSetA;
        ProcessEvent(FindFunctionChecked(ECHELON_SetSpecialSet), &Parms);
    }
    void eventUpdatePeekingAnimationSet(INT bIsRight, UBOOL bCrouch, UBOOL bBTW)
    {
        struct {
            INT bIsRight;
            UBOOL bCrouch;
            UBOOL bBTW;
        } Parms;
        Parms.bIsRight = bIsRight;
        Parms.bCrouch = bCrouch;
        Parms.bBTW = bBTW;
        ProcessEvent(FindFunctionChecked(ECHELON_UpdatePeekingAnimationSet), &Parms);
    }
    void eventNotifySwitchBrain(AEAIPawn *P)
    {
        struct {
            AEAIPawn *P;
        } Parms;
        Parms.P = P;
        ProcessEvent(FindFunctionChecked(ECHELON_NotifySwitchBrain), &Parms);
    }
    void eventGetRandomWaitAnim(FName &ReturnName)
    {
        struct {
            FName ReturnName;
        } Parms;
        Parms.ReturnName = ReturnName;
        ProcessEvent(FindFunctionChecked(ECHELON_GetRandomWaitAnim), &Parms);
        ReturnName = Parms.ReturnName;
    }
    void eventCheckForTransition(BYTE NewMoveFlags)
    {
        struct {
            BYTE NewMoveFlags;
        } Parms;
        Parms.NewMoveFlags = NewMoveFlags;
        ProcessEvent(FindFunctionChecked(ECHELON_CheckForTransition), &Parms);
    }
    void eventSetDammageAnims(UBOOL bShortAnim)
    {
        struct {
            UBOOL bShortAnim;
        } Parms;
        Parms.bShortAnim = bShortAnim;
        ProcessEvent(FindFunctionChecked(ECHELON_SetDammageAnims), &Parms);
    }
    void eventSetupSkelMesh()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_SetupSkelMesh), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEAIPawn, L"Echelon")
};

#endif // CAMPAIGN_GAME_PAWN_AI_PAWN_H
