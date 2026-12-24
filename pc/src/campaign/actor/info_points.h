// info_points.h -- the points of a level that characters go to
#ifndef CAMPAIGN_ACTOR_INFO_POINTS_H
#define CAMPAIGN_ACTOR_INFO_POINTS_H

#include "actor.h"
#include "../engine/event_names.h"

class APawn;
class AActor;
class AEInfoPoint;
class ANavigationPoint;
class UENavMesh;
class UMesh;
class UReachSpec;

// Engine.Keypoint: 0x2b4 bytes
class AKeypoint : public AActor {
public:

    DECLARE_LAZY_CLASS_IN(AKeypoint, L"Engine")

    virtual ~AKeypoint() { ConditionalDestroy(); }
};

// Engine.EInfoPoint.SearchFocus: 0x8 bytes
struct FSearchFocus {
    AEInfoPoint *FocusPoint;
    DWORD bShouldCrouch : 1;
};

// Engine.EInfoPoint: 0x2dc bytes
class AEInfoPoint : public AKeypoint {
public:
    DWORD bIsSearchPoint : 1;
    DWORD bIsFocusPoint : 1;
    DWORD bIsHidePoint : 1;
    DWORD bIsChokePoint : 1;
    DWORD bIsFlarePoint : 1;
    DWORD bIsCinematicPoint : 1;
    TArrayNoInit<FSearchFocus> SearchFocusList;
    DWORD bIsPatrolPoint : 1;
    FLOAT NextValidFocusTime;
    FLOAT NextValidSearchTime;
    UENavMesh *NMesh;
    INT iTriIdx;
    FLOAT WalkDist;

    DECLARE_LAZY_CLASS_IN(AEInfoPoint, L"Engine")

    virtual ~AEInfoPoint() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();  // 8: 0xaf440
    virtual void PostEditChange();  // 16: 0xaf250
    virtual void PostScriptDestroyed();  // 61: 0xaf630

    void RemoveReferences(AEInfoPoint *EInfoPointToRemove);
};

// Engine.NavigationPoint: 0x314 bytes
class ANavigationPoint : public AActor {
public:
    TArrayNoInit<UReachSpec *> PathList;
    FName ProscribedPaths[4];
    FName ForcedPaths[4];
    INT visitedWeight;
    INT bestPathWeight;
    ANavigationPoint *nextNavigationPoint;
    ANavigationPoint *nextOrdered;
    ANavigationPoint *prevOrdered;
    ANavigationPoint *previousPath;
    INT cost;
    INT ExtraCost;
    DWORD bEndPoint : 1;
    DWORD bSpecialCost : 1;
    DWORD taken : 1;
    DWORD bBlocked : 1;
    DWORD bPropagatesSound : 1;
    DWORD bOneWayPath : 1;
    DWORD bNeverUseStrafing : 1;
    DWORD startCrouched : 1;
    DWORD bAutoBuilt : 1;
    DWORD bSpecialMove : 1;
    DWORD bNoAutoConnect : 1;
    DWORD bNotBased : 1;
    DWORD bAutoPlaced : 1;
    DWORD bPathsChanged : 1;
    DWORD bLadderPoint : 1;
    DWORD bCoverPoint : 1;
    DWORD bDoorPoint : 1;
    DWORD bFindBaseOnBuild : 1;
    DWORD bIsLadderTop : 1;
    DWORD bSearchPoint : 1;
    DWORD bHidePoint : 1;
    DWORD bIgnoreAwarenessForAnim : 1;
    DWORD bDoNotUseAsHidePoint : 1;
    INT LadderID;
    FLOAT LastTimeCalculated;
    FLOAT LastTimeUsed;
    UMesh *StartMesh;

    // Events that the scripts define.
    UBOOL eventAccept(AActor *Incoming, AActor *Source)
    {
        struct {
            AActor *Incoming;
            AActor *Source;
            UBOOL ReturnValue;
        } Parms;
        Parms.Incoming = Incoming;
        Parms.Source = Source;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_Accept), &Parms);
        return Parms.ReturnValue;
    }
    INT eventSpecialCost(APawn *Seeker)
    {
        struct {
            APawn *Seeker;
            INT ReturnValue;
        } Parms;
        Parms.Seeker = Seeker;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_SpecialCost), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventSuggestMovePreparation(APawn *Other)
    {
        struct {
            APawn *Other;
            UBOOL ReturnValue;
        } Parms;
        Parms.Other = Other;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_SuggestMovePreparation), &Parms);
        return Parms.ReturnValue;
    }
    ANavigationPoint *eventGetNext(UBOOL bNoReverse)
    {
        struct {
            UBOOL bNoReverse;
            ANavigationPoint *ReturnValue;
        } Parms;
        Parms.bNoReverse = bNoReverse;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_GetNext), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(ANavigationPoint, L"Engine")

    virtual ~ANavigationPoint() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void Destroy();  // 9: 0x1896f0
    virtual void PostEditMove();  // 45: 0x1896d0
    virtual void Spawned();  // 51: 0x1896e0

    // New virtual functions, with their slots.
    virtual void VirtualSlot166(INT);  // 166: 0x189740
    virtual void VirtualSlot167(INT, INT);  // 167: 0x18a000
    virtual void VirtualSlot168(INT);  // 168: 0x95040
    virtual void VirtualSlot169();  // 169: 0x95050
    virtual void VirtualSlot170();  // 170: 0x189eb0
    virtual void VirtualSlot171();  // 171: 0x189880
};

// Engine.EPatrolInfo.SubPath: 0x28 bytes
struct FSubPath {
    INT Percent;
    INT Resolution;
    INT n;
    INT t;
    TArray<FVector> ControlPoints;
    TArray<FVector> SplinePoints;
};

// Engine.EPatrolInfo: 0xf8 bytes
class UEPatrolInfo : public UObject {
public:
    AEInfoPoint *Point;
    FLOAT SleepTime;
    INT AnimPercent;
    FLOAT RandomStopPercentage;
    AActor *WaitFocus;
    FName PatternName;
    FName JumpLabel;
    AActor *MoveFocus;
    DWORD bSelectRandomly : 1;
    FName Anim[5];
    INT Cycle[5];
    DWORD bNoStop : 1;
    BYTE MoveFlag;  // MoveFlags
    BYTE WaitFlag;  // MoveFlags
    FLOAT WalkSpeedRatio;
    FSubPath SubPaths[3];

    DECLARE_LAZY_CLASS_IN(UEPatrolInfo, L"Engine")
};

#endif // CAMPAIGN_ACTOR_INFO_POINTS_H
