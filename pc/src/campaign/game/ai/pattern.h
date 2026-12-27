// pattern.h -- AEPattern, the behavior of a character
#ifndef CAMPAIGN_GAME_AI_PATTERN_H
#define CAMPAIGN_GAME_AI_PATTERN_H

#include "../../actor/pawns.h"
#include "../../actor/actor.h"
#include "../event_names.h"

class AActor;
class AController;
class AEAIController;
class AEAIPawn;
class AEInventoryItem;
class AEPawn;
class USound;

enum StressSteps {
    S_Casual,
    S_NormalA,
    S_NormalB,
    S_Repetition,
    S_HighStressA,
    S_HighStressB,
};

// The numbers under which the interpreter polls the latent functions of a pattern. The names are invented.
enum EPatternPoll {
    EPATTERN_PollSleep = 384,
    EPATTERN_PollWaitForSound = 1333,
    EPATTERN_PollWaitForGoal = 1414,
    EPATTERN_PollWaitForBark = 2234,
};

// Echelon.EPattern: 0x7ac bytes
class AEPattern : public AActor {
public:
    FName NAME_Idle;
    FName NAME_Pattern;
    FName NAME_Player;
    FName NAME_DefaultReact;
    FName NAME_PEDBegin;
    AController *Members[10];
    AEPawn *Pawns[10];
    AActor *SoundActors[8];
    TArrayNoInit<AEPawn *> SpeakersMember;
    INT CurrentCharacter;
    FName CurrentJumpLabel;
    BYTE CurrentGoalExpected;  // GoalType
    FName CurrentGoalID;
    FName CurrentTransKey;
    FEAIEvent TriggerEvent;
    DWORD bNoStop : 1;
    BYTE Stress_ReactionStep;  // StressSteps
    DWORD bAlreadyReceivedAIEvent : 1;
    AEAIController *AI;
    INT CoverIdx;
    INT FinalIsRight;
    FVector CoverLocation;
    DWORD bCoverFireNeeded : 1;
    DWORD bPrepareForCoverFire : 1;
    DWORD bReadyForCoverFire : 1;
    DWORD bInSearch : 1;
    DWORD bInAttack : 1;
    DWORD bPreSearchDone : 1;
    DWORD bPreAttackDone : 1;
    DWORD bInRevive : 1;
    DWORD bFinalApproach : 1;
    DWORD bReachingAlarmPanel : 1;
    DWORD bIsCivilian : 1;
    DWORD bIsSoldier : 1;
    DWORD bIsDrone : 1;
    DWORD bProne : 1;
    TArrayNoInit<FsAction> ActionObjects;
    BYTE FastCoverWaitFlag;  // MoveFlags
    INT CurrentNPCChokeZone;
    FName Revive;
    FName ReachHelp;
    FName ReachAlarmSwitch;
    FName Search;
    FName TakeCover;
    FName Stay;
    FName LightSwitched;
    FName LightSearch;
    FName DeadBodyHelper;
    FName InitLeading;
    FName StateAction;
    FName StateFollower;
    FName StateDoor;
    FName StateLadder;
    FName StateWaitHelp;
    FName StateProvideHelp;
    FName StateNPCGrabbed;
    FName Fire;
    FName CoverFire;
    FName PeekFire;
    FName Defend;
    FName CloseCombat;
    FName AlarmCall;
    FName NextStateName;
    FName NextJumpLabel;
    DWORD bNPCSeeEnemyDuringPeeking : 1;
    DWORD bDefault : 1;
    FLOAT Pattern_PerfTimer;
    FLOAT LastReactionTime;
    FLOAT LastShootTime;
    FLOAT LastSearchRequest;
    FLOAT LastTimeCoverFailed;
    FVector LastLocCoverFailed;
    FLOAT bLastOrganicEventTime;
    FName JumpLabelPrivate;
    DWORD PollResult : 1;
    DWORD bInterrupted : 1;
    DWORD bInit : 1;
    DWORD bDisableMessages : 1;
    DWORD bEventExclusivity : 1;
    DWORD bDisableEventTrigger : 1;
    DWORD bPolling : 1;
    DWORD bBlocking : 1;
    BYTE WaitBarkID;  // AIEventType
    DWORD bIsRunning : 1;
    DWORD bSpeechOK : 1;
    DWORD PlayBeep : 1;
    DWORD NeverInterrupt : 1;
    DWORD NeverPlayBeep : 1;
    DWORD FallbackInterrupted : 1;
    DWORD FallbackLocked : 1;
    FStringNoInit FallbackString;
    USound *FallbackSound;
    INT FallbackMember;
    BYTE FallbackEvent;
    USound *CurrentSpeech;
    INT SpeechPriority;
    DWORD LaserMicConv : 1;
    FName LaserSuccessLabel;
    FName LaserFailureLabel;
    FLOAT CurrentProgression;
    FLOAT SessionProgress;
    INT LaserSucessThreshold;
    FEAIEvent NewEvent;
    FEAIEvent StateEvent;
    FEAIEvent SaveEvent;
    FEAIEvent ResettedEvent;
    INT CurrentBehaviorID;
    DWORD bBehaviorAdded : 1;
    DWORD bShouldMakeReaction : 1;
    DWORD bShouldHandSignal : 1;
    TArrayNoInit<FEAIEvent> BehaviorList;
    AActor *CurrentChangedActor;
    BYTE CurrentEventType;  // AIEventType
    BYTE CurrConvType;  // eTransmissionType
    DWORD bLeaderReady : 1;
    DWORD bFollowerReady : 1;
    DWORD bIsInTeam : 1;
    DWORD bIsLeader : 1;
    DWORD bIsFollower : 1;
    DWORD bLocationFound : 1;
    DWORD bRetrieveStateEvent : 1;
    FLOAT FollowerGrabbedTimeStamp;
    FVector FollowerGrabbedLocation;
    FName ContinueLabel;
    TArrayNoInit<FName> BackupLabels;
    DWORD bTeamFromPattern : 1;
    AEAIPawn *Follower;
    AEAIPawn *Leader;
    AEAIPawn *Helper;
    AEAIPawn *HelpRequester;
    DWORD bHasFlareInHand : 1;
    AEInventoryItem *Flare;
    FLOAT TargetMovementRatio;

    virtual ~AEPattern() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x293df0

    // New virtual functions, with their slots.
    virtual UBOOL IsStressed();  // 166: 0x28e1a0
    virtual void VirtualSlot167();  // 167: 0x28c800
    virtual UBOOL VirtualSlot168();  // 168: 0x28cfa0
    virtual void ResetPattern();  // 169: 0x28de40
    virtual void StopPolling();  // 170: 0x28f950
    virtual BYTE GetOpenDoorType(INT iOutroZone);  // 171: 0x28df60
    virtual UBOOL CheckConeOfVision(FVector &Point, INT EnemyIndex);  // 172: 0x2c990
    virtual void VirtualSlot173();  // 173: 0x2c9a0
    virtual void VirtualSlot174();  // 174: 0x2c9b0
    virtual void CheckForDrawGun(UBOOL bArgument);  // 175: 0x2c9c0
    virtual void VirtualSlot176();  // 176: 0x2c9d0

    void execIsDestinationReachable(FFrame &Stack, void *const Result);
    void execIsEventOrganic(FFrame &Stack, void *const Result);
    void execChangeObjectiveBeaconStatus(FFrame &Stack, void *const Result);
    void execRemoveChangedActorPLUS(FFrame &Stack, void *const Result);
    void execSetEnemy(FFrame &Stack, void *const Result);
    void execAttachObjectToBone(FFrame &Stack, void *const Result);
    void execFollowerLeader(FFrame &Stack, void *const Result);
    void execSendAIEvent(FFrame &Stack, void *const Result);
    void execPopUpMessage(FFrame &Stack, void *const Result);
    void execSetDistanceFog(FFrame &Stack, void *const Result);
    void execAddNote(FFrame &Stack, void *const Result);
    void execCheckAlertLevel(FFrame &Stack, void *const Result);
    void execAttacksNeverKill(FFrame &Stack, void *const Result);
    void execIsBodyReachableForRevive(FFrame &Stack, void *const Result);
    void execChangeSamMesh(FFrame &Stack, void *const Result);
    void execFadeToBlack(FFrame &Stack, void *const Result);
    void execGoToBaseAlert(FFrame &Stack, void *const Result);
    void execIsSomeoneAbleToReachBody(FFrame &Stack, void *const Result);
    void execDisplaySleep(FFrame &Stack, void *const Result);
    void execAddBehavior(FFrame &Stack, void *const Result);
    void execChangeNavigationMesh(FFrame &Stack, void *const Result);
    void execTriggerDynamicEvent(FFrame &Stack, void *const Result);
    void execTeleport(FFrame &Stack, void *const Result);
    void execKillNPC(FFrame &Stack, void *const Result);
    void execAddAndGoToNextBehavior(FFrame &Stack, void *const Result);
    void execMultipleCheck(FFrame &Stack, void *const Result);
    void execEndMission(FFrame &Stack, void *const Result);
    void execShakeCamera(FFrame &Stack, void *const Result);
    void execCheckNPCState(FFrame &Stack, void *const Result);
    void execRemoveObjectiveFromMission(FFrame &Stack, void *const Result);
    void execGoToNextBehavior(FFrame &Stack, void *const Result);
    void execAddObjectiveToMission(FFrame &Stack, void *const Result);
    void execUpdateBehavior(FFrame &Stack, void *const Result);
    void execSendPatternEvent(FFrame &Stack, void *const Result);
    void execSendUnrealEvent(FFrame &Stack, void *const Result);
    void execCleanUpAndGoToNextBehavior(FFrame &Stack, void *const Result);
    void execJumpRandom(FFrame &Stack, void *const Result);
    void execGotoPatternLabel(FFrame &Stack, void *const Result);
    void execGotoPatternState(FFrame &Stack, void *const Result);
    void execRetrieveStack(FFrame &Stack, void *const Result);
    void execEventJump(FFrame &Stack, void *const Result);
    void execJump(FFrame &Stack, void *const Result);
    void execCheckVariables(FFrame &Stack, void *const Result);
    void execIsRelatedEvent(FFrame &Stack, void *const Result);
    void execCheckFlags(FFrame &Stack, void *const Result);
    void execChangeVariableValue(FFrame &Stack, void *const Result);
    void execAddCurrentBehaviorToTop(FFrame &Stack, void *const Result);
    void execSetFlags(FFrame &Stack, void *const Result);
    void execSwitchBehaviorIfNecessary(FFrame &Stack, void *const Result);
    void execDisableMessages(FFrame &Stack, void *const Result);
    void execSendAIMessage(FFrame &Stack, void *const Result);
    void execResetGoals(FFrame &Stack, void *const Result);
    void execGoal_Set(FFrame &Stack, void *const Result);
    void execWaitForSound(FFrame &Stack, void *const Result);
    void execLatentPlaySound(FFrame &Stack, void *const Result);
    void execBeginConversation(FFrame &Stack, void *const Result);
    void execWaitForBark(FFrame &Stack, void *const Result);
    void execWaitForGoal(FFrame &Stack, void *const Result);
    void execTalk(FFrame &Stack, void *const Result);
    void execSpeech(FFrame &Stack, void *const Result);
    void execGoal_Default(FFrame &Stack, void *const Result);
    void execGOAL_MoveTo(FFrame &Stack, void *const Result);
    void execGOAL_Wait(FFrame &Stack, void *const Result);
    void execGOAL_Anim(FFrame &Stack, void *const Result);
    void execReaction(FFrame &Stack, void *const Result);
    void execUpdateGoal(FFrame &Stack, void *const Result);
    void execGOAL_Shoot(FFrame &Stack, void *const Result);
    void execGOAL_Throw(FFrame &Stack, void *const Result);
    void execGOAL_UseMachinery(FFrame &Stack, void *const Result);
    void execSetStaticBlend(FFrame &Stack, void *const Result);
    void execProcessAI(FFrame &Stack, void *const Result);
    void execStopSpeech(FFrame &Stack, void *const Result);
    void execEnd(FFrame &Stack, void *const Result);
    void execStopDisplayingSleep(FFrame &Stack, void *const Result);
    void execCheckForDrawGun(FFrame &Stack, void *const Result);
    void execSetStress(FFrame &Stack, void *const Result);
    void execSendPreSearchPatternEvent(FFrame &Stack, void *const Result);
    void execSendPostSearchPatternEvent(FFrame &Stack, void *const Result);
    void execSendPreAttackPatternEvent(FFrame &Stack, void *const Result);
    void execSendPostAttackPatternEvent(FFrame &Stack, void *const Result);
    void execSendOtherGroupMemberInPostSearch(FFrame &Stack, void *const Result);
    void execResetBehaviors(FFrame &Stack, void *const Result);
    void execGetTopBehaviorID(FFrame &Stack, void *const Result);
    void execRemoveTopBehavior(FFrame &Stack, void *const Result);
    void execNPCInert(FFrame &Stack, void *const Result);
    void execResetLatent(FFrame &Stack, void *const Result);
    void execIsCurrentGoalDefault(FFrame &Stack, void *const Result);
    void execIsCurrentGoalFromScriptedPattern(FFrame &Stack, void *const Result);
    void execIsStressed(FFrame &Stack, void *const Result);
    // The latent functions behind the numbers of EPatternPoll. The names are invented.
    void execPollWaitToSpeak(FFrame &Stack, void *const Result);
    void execPollWaitForSound(FFrame &Stack, void *const Result);
    void execPollWaitForBark(FFrame &Stack, void *const Result);
    void execPollFallback(FFrame &Stack, void *const Result);

    // Functions of the class without an address: the natives of the same names hold them in place.
    UBOOL IsCurrentGoalDefault();
    void SendAIMessage(AActor *npc, FEAIEvent AIEvent);
    INT GetTopBehaviorID();
    void ResetBehaviors();

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x28c810; names without a script native of the same name are invented
    void MultipleCheck(INT CT1, INT CT2, INT CT3, INT CT4, INT MS1, INT MS2, INT MS3, INT MS4, INT
        FS1, INT FS2, INT FS3, INT FS4, INT FV1, INT FV2, INT FV3, INT FV4, FName JumpLabel);
    // 0x28cf10
    void GotoPatternState(FName State, FName JumpLabel, UBOOL bSafe, UBOOL bUnknown);
    // 0x28cec0
    void ShakePlayerCamera(INT Option1, FLOAT Option2, FLOAT Option3);
    // 0x28cef0
    void AllowSpeech();
    // 0x28cfb0
    void RemoveTransitionGoals(INT MemberIndex, FName TransKey);
    // 0x28fc10
    void EndMission(UBOOL bMissionComplete, INT iFailureType);
    // 0x291510
    void PlaySpeech(AEPawn *Speaker, USound *Speech, INT Slot);
    // 0x28cfe0
    void ResetLastGoal(INT MemberIndex);
    // 0x28d040
    void Start();
    // 0x28e050
    void RemoveChangedActorPLUS(FEAIEvent aEAIEvent, UBOOL bRemoveFromChangedActors);
    // 0x28e0f0
    UBOOL IsRelatedEvent(const FEAIEvent &CurrentEvent, const FEAIEvent &IncomingEvent);
    // 0x28e1f0
    INT GetStressLevel();
    // 0x28e7b0
    UBOOL IsBodyReachableForRevive(AActor *body, FVector &GoToLocation);
    // 0x28fd20
    void CheckNPCState(INT MemberIndex, FName JumpLabel, eNPCState NPCState);
    // 0x2913d0
    void ResetGoals(INT CharacterIndex, UBOOL bKeepReactions, FName GoalID, UBOOL
        bKeepLowerPriority, INT MinPriority);
    // 0x2915c0
    UBOOL InterruptConversation();
    // 0x292c20
    UBOOL HasBehaviorFor(AActor *Target);
    // 0x293070
    void RaiseStress();
    // 0x293be0; the name is invented
    void StartConversation(BYTE Type, INT Priority);
    // 0x293370
    void Teleport(INT MemberIndex, FName TeleportToActorTag, UBOOL bDisableIt, UBOOL bGhostIt, FName
        EAIZoneActorTag);
    // 0x296070
    void EventJump(FName JumpLabel);
    // 0x296ae0
    void SendPatternEvent(FName PatternID, FName JumpLabel, AController *Player);
    // 0x2970b0
    void InsertBehavior(FEAIEvent AIEvent, UBOOL bInsertAfterCurrent);
    // 0x297150
    void InsertSearchBehavior(FEAIEvent AIEvent, UBOOL bInsertAfterCurrent);
    // 0x297450
    void InsertReviveBehavior(FEAIEvent AIEvent, UBOOL bInsertAfterCurrent);
    // 0x298e30
    void InsertHelpBehavior(FEAIEvent AIEvent, UBOOL bInsertAfterCurrent);
    // 0x2976f0
    void AddCurrentBehaviorToTop(FName StateName, FName Label, FEAIEvent AIEvent, INT OwnerID);
    // 0x298040
    void Speak(FString Text, USound *SoundData, INT CharacterIndex, BYTE Event, FLOAT progression,
        UBOOL bUnknown);
    // 0x299180
    void AddBehavior(FName StateName, FName Label, FEAIEvent AIEvent, INT OwnerID, UBOOL
        bInsertAfterCurrent);
    // 0x299640
    void AddAndGoToNextBehavior(FName StateName, FName Label, FEAIEvent AIEvent, INT OwnerID);
    // 0x28df30
    void SendEventTo(AEAIPawn *Target, FEAIEvent Event);
    // 0x296ed0
    void RemoveOldBehaviors(UBOOL bRemoveFinished, UBOOL bRemoveChangedActor);
    // 0x297e80
    UBOOL ReportLostSpeaker(AEPawn *Speaker);
    // 0x2989a0
    void RetrieveStack(AEAIPawn *destPawn, UBOOL bIgnoreCurrentEvent);
    // 0x2996e0
    void GoToNextBehavior(UBOOL bArgument);
    // 0x29a020
    void SendPostSearchPatternEvent();

    // Events that the scripts define.
    void eventClose(UBOOL bInterrupted)
    {
        struct {
            UBOOL bInterrupted;
        } Parms;
        Parms.bInterrupted = bInterrupted;
        ProcessEvent(FindFunctionChecked(ECHELON_Close), &Parms);
    }
    FString eventGetAIEventString(BYTE sEventType)
    {
        struct {
            BYTE sEventType;
            FString ReturnValue;
        } Parms;
        Parms.sEventType = sEventType;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetAIEventString), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventIsSuspicious()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsSuspicious), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventIsHandlingEvent(FEAIEvent AIEvent)
    {
        struct {
            FEAIEvent AIEvent;
            UBOOL ReturnValue;
        } Parms;
        Parms.AIEvent = AIEvent;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsHandlingEvent), &Parms);
        return Parms.ReturnValue;
    }
    void eventNotifyFlareLightOut()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_NotifyFlareLightOut), 0);
    }
    UBOOL eventHasFlare()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_HasFlare), &Parms);
        return Parms.ReturnValue;
    }
    void eventNotifyEnterDoorRadius(BYTE doorStatus)
    {
        struct {
            BYTE doorStatus;
        } Parms;
        Parms.doorStatus = doorStatus;
        ProcessEvent(FindFunctionChecked(ECHELON_NotifyEnterDoorRadius), &Parms);
    }
    void eventPollingTick(FLOAT DeltaSeconds)
    {
        struct {
            FLOAT DeltaSeconds;
        } Parms;
        Parms.DeltaSeconds = DeltaSeconds;
        ProcessEvent(FindFunctionChecked(ECHELON_PollingTick), &Parms);
    }
    void eventOtherTick(FLOAT DeltaSeconds)
    {
        struct {
            FLOAT DeltaSeconds;
        } Parms;
        Parms.DeltaSeconds = DeltaSeconds;
        ProcessEvent(FindFunctionChecked(ECHELON_OtherTick), &Parms);
    }
    UBOOL eventInternEventShouldInterrupt(FEAIEvent E)
    {
        struct {
            FEAIEvent E;
            UBOOL ReturnValue;
        } Parms;
        Parms.E = E;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_InternEventShouldInterrupt), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventReflexCallBack(FEAIEvent Event)
    {
        struct {
            FEAIEvent Event;
            UBOOL ReturnValue;
        } Parms;
        Parms.Event = Event;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_ReflexCallBack), &Parms);
        return Parms.ReturnValue;
    }
    void eventEventCallBack(FEAIEvent Event, AActor *TriggerActor)
    {
        struct {
            FEAIEvent Event;
            AActor *TriggerActor;
        } Parms;
        Parms.Event = Event;
        Parms.TriggerActor = TriggerActor;
        ProcessEvent(FindFunctionChecked(ECHELON_EventCallBack), &Parms);
    }
    void eventAdjustDefaultPatternState(BYTE _GoalT)
    {
        struct {
            BYTE _GoalT;
        } Parms;
        Parms._GoalT = _GoalT;
        ProcessEvent(FindFunctionChecked(ECHELON_AdjustDefaultPatternState), &Parms);
    }
    void eventDoorOpenTypeIs(BYTE openType, AActor *Door, FVector vDoorMiddle)
    {
        struct {
            BYTE openType;
            AActor *Door;
            FVector vDoorMiddle;
        } Parms;
        Parms.openType = openType;
        Parms.Door = Door;
        Parms.vDoorMiddle = vDoorMiddle;
        ProcessEvent(FindFunctionChecked(ECHELON_DoorOpenTypeIs), &Parms);
    }
    UBOOL eventCanPerformSwitchTransition()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_CanPerformSwitchTransition), &Parms);
        return Parms.ReturnValue;
    }
    void eventPostSwitchTransition()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PostSwitchTransition), 0);
    }
    void eventStopPattern()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_StopPattern), 0);
    }
    FString eventGetVariableValueStrings()
    {
        struct {
            FString ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetVariableValueStrings), &Parms);
        return Parms.ReturnValue;
    }
    void eventSendThrownOject(AActor *Obj)
    {
        struct {
            AActor *Obj;
        } Parms;
        Parms.Obj = Obj;
        ProcessEvent(FindFunctionChecked(ECHELON_SendThrownOject), &Parms);
    }

    // Methods that retail has only inside its script natives, whose names they carry.
    void SendOtherGroupMemberInPostSearch();;
    void Talk(USound *SoundData, INT CharacterIndex, FLOAT Delay, UBOOL blatent, FLOAT progression, UBOOL DontCheck);;

    DECLARE_LAZY_CLASS_IN(AEPattern, L"Echelon")
};

#endif // CAMPAIGN_GAME_AI_PATTERN_H
