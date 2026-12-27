// ai_manager.h -- AEAIManager, what the characters of a level share
#ifndef CAMPAIGN_GAME_AI_AI_MANAGER_H
#define CAMPAIGN_GAME_AI_AI_MANAGER_H

#include "../../actor/actor.h"

class AActor;
class AEAIController;
class AEAIZone;
class AEAIPawn;
class AEChangedActorManager;
class AELight;
class AEPattern;
class AEPawn;
class ANavMeshActor;
class UEBarkManager;
class UEHollywoodManager;
class UENavMesh;
class UESRAManager;

// Echelon.EAIManager.sAICtrlAndGTicks: 0x8 bytes
struct FsAICtrlAndGTicks {
    AEAIController *pEAICtrl;
    INT iGTicks;
};

// Echelon.EAIManager.VisPoint: 0x14 bytes
struct FVisPoint {
    INT iIndex;
    FVector SourceLoc;
    FLOAT LastTime;
};

// Echelon.EAIManager.VisSet: 0x24 bytes
struct FVisSet {
    UENavMesh *Nav;
    TArray<FVisPoint> Points;
    INT iCurrentTriangle;
    FVector RefLoc;
    DWORD bPair : 1;
};

// Echelon.EAIManager.Enemy: 0x58 bytes
struct FEnemy {
    AEPawn *EnemyPawn;
    FVector NPCLastKnownLocation;
    FLOAT NPCLastKnownTimeUpdate;
    AEPawn *FinalApproachNPC;
    FVector FinalOrigin;
    TArray<INT> DeductionSegments;
    FVector DeductionBaseLocation;
    AEAIZone *LastSeenZone;
    INT iChoke;
    INT iCurrentNavMesh;
    INT iCurrentAIZone;
    TArray<FVisSet> VisSets;
};

// Echelon.EAIManager.sAllContours: 0xc bytes
struct FsAllContours {
    TArray<INT> ContourIndexes;
};

// Echelon.EAIManager.CoverZone: 0xa0 bytes
struct FCoverZone {
    INT IdxA1;
    INT IdxA2;
    INT CNormA;
    INT IdxB1;
    INT IdxB2;
    FVector StartA;
    FVector StartB;
    INT CNormB;
    FVector DirA;
    FVector DirB;
    FVector NormA;
    FVector NormB;
    FVector Near;
    FVector RealNormA;
    FVector RealNormB;
    INT bNormalA;
    INT bNormalB;
    INT infoB;
    INT infoA;
    TArray<INT> AllVertexIdx;
};

// Echelon.EAIManager.InfoSet: 0x14 bytes
struct FInfoSet {
    UENavMesh *Nav;
    FName SubNavMesh;
    TArray<FCoverZone> CoverZones;
};

// Echelon.EAIManager.CoverInfo: 0x44 bytes
struct FCoverInfo {
    AActor *ActorRef;
    FLOAT Radius;
    FLOAT FOV;
    INT LastProcessFrame;
    DWORD bOnlyCoverZones : 1;
    DWORD bAreSoldiers : 1;
    TArray<FInfoSet> InfoSets;
    TArray<FVector> CoverPoints;
    TArray<AEPattern *> Users;
    TArray<INT> CoverTriangles;
};

// Echelon.EAIManager.SDistCont: 0x8 bytes
struct FSDistCont {
    AEAIController *C;
    FLOAT fDist;
};

// Echelon.EAIManager.TriSet: 0x8 bytes
struct FTriSet {
    INT iIndex;
    FLOAT fDist;
};

// Echelon.EAIManager: 0x458 bytes
class AEAIManager : public AActor {
public:
    TArrayNoInit<FCoverInfo> CoverInfos;
    INT CoverInfoIdx;
    AActor *CurrentCoverActor;
    INT iCurrentEnemy;
    TArrayNoInit<ANavMeshActor *> NavMeshes;
    TArrayNoInit<FEAIEvent> EventList;
    TArrayNoInit<FEAIEvent> InternList;
    TArrayNoInit<AELight *> ShadowDetectLights;
    UEBarkManager *BarkManager;
    AEChangedActorManager *ChangedActorManager;
    UESRAManager *SRAManager;
    UEHollywoodManager *HollywoodManager;
    AEPawn *GrenadeThrower;
    FLOAT LastTimeFragGrenadeThrown;
    DWORD bFindCoverPathLocked : 1;
    AEPawn *FindCornerLocked;
    AEPawn *FindCoverLocked;
    FEnemy Enemies[2];
    AEPawn *CombatSlots[2];
    TArrayNoInit<BYTE> BroadCastEvents;  // AIEventType
    INT NPCReactingToGrenade;
    INT ExplosionReactIdx;
    TArrayNoInit<FsAllContours> AllContours;
    TArrayNoInit<FsAICtrlAndGTicks> AICtrlNavigationList;
    TArrayNoInit<FsAICtrlAndGTicks> AICtrlStrategyList;
    TArrayNoInit<FsAICtrlAndGTicks> AICtrlSearchList;
    TArrayNoInit<FsAICtrlAndGTicks> AICtrlPatternTickList;
    TArrayNoInit<FsAICtrlAndGTicks> AICtrlVisionList;
    TArrayNoInit<FsAICtrlAndGTicks> AICtrlAwarenessList;
    TArrayNoInit<FsAICtrlAndGTicks> AICtrlFindCornerList;
    INT PathRequestCounter;
    INT m_iCurrentGoalIDNumber;
    INT BehaviorID;

    virtual ~AEAIManager() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void VirtualSlot29();  // 29: 0x2e4b30
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x2e25d0
    virtual void VirtualSlot131(INT);  // 131: 0x2e35b0

    void execAIEventCallBack(FFrame &Stack, void *const Result);
    void execSubscribeToChangedActorManager(FFrame &Stack, void *const Result);
    void execUnSubscribeToChangedActorManager(FFrame &Stack, void *const Result);
    void execRemoveFromAllUsersAcknowledgeList(FFrame &Stack, void *const Result);
    void execSubscribeToSRAManager(FFrame &Stack, void *const Result);
    void execUnSubscribeToSRAManager(FFrame &Stack, void *const Result);
    void execSubscribeActorToHWManager(FFrame &Stack, void *const Result);
    void execSubscribeObjectToHWManager(FFrame &Stack, void *const Result);
    void execUnSubscribeActorToHWManager(FFrame &Stack, void *const Result);
    void execUnSubscribeObjectToHWManager(FFrame &Stack, void *const Result);
    void execSetEnemy(FFrame &Stack, void *const Result);
    void execGetFinalApproachNPC(FFrame &Stack, void *const Result);
    void execGetNPCLastKnownLoc(FFrame &Stack, void *const Result);
    // 0x2d8970
    FLOAT GetNPCLastKnownTimeUpdate(APawn *EnemyPawn);
    void execGetNPCLastKnownTimeUpdate(FFrame &Stack, void *const Result);
    void execGetNPCLastZone(FFrame &Stack, void *const Result);
    void execDoSomethingIfAnotherNPCIsOnTheSameEvent(FFrame &Stack, void *const Result);

    INT GetNextGoalID();  // 0x2d8a20; the name is invented

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x2d87e0
    AEPawn *GetFinalApproachNPC(APawn *Enemy);
    // 0x2d8890
    FVector GetNPCLastKnownLoc(APawn *Enemy);
    // 0x2dd080
    void GetGroupMembers(AEPawn *EPawn, TArray<AEPawn *> &Members, UBOOL a, UBOOL b);
    // 0x2dd1b0
    void GetTeamMembers(AEPawn *EPawn, TArray<AEAIPawn *> &Members);
    // 0x2dd540; the name is invented
    void RemoveCoverUser(AEPattern *Pattern, AActor *CoverActor);
    // 0x2dd590
    void AIEventCallBack(AEAIController *Instigator, const FEAIEvent &Event);
    // 0x2ddaf0
    void SetCoverFireMode(UBOOL bCoverFire, AEAIController *AI);
    // 0x2ddc30
    void PrepareTeamForCoverFire(UBOOL bCoverFire, AEAIController *AI);
    // 0x2ddd90
    UBOOL IsTeamReadyForCoverFire(AEAIController *AI);
    // 0x2ddee0
    UBOOL AmIBestNPCToAdvance(AEAIController *AI);
    // 0x2de380
    UBOOL IsTeamInAttackMode(AEAIController *AI);
    // 0x2de4d0; the name is invented
    UBOOL IsMyTurn(AEAIController *AI, TArray<FsAICtrlAndGTicks> &List, UBOOL bUpdate);
    // 0x2de590; the name is invented
    UBOOL IsMyTurnOrAdd(AEAIController *AI, TArray<FsAICtrlAndGTicks> &List, UBOOL bAdd);
    // 0x2de950
    UBOOL FindPartner(AEAIController *AI, FEAIEvent Event, INT *Role);
    // 0x2df590
    void AddToGroupAcknowledgeLists(AEPawn *EPawn, AActor *ChangedActor);
    // 0x2d9440; the name is invented
    UBOOL KnowsNoInertNPC(AEAIController *AI);
    // 0x2d9f10; the name is invented
    UBOOL IsBroadCastEvent(INT EventType);
    // 0x2d9f50; the name is invented
    AEPawn *FindFinalApproachNPC(AEPawn *Enemy);
    // 0x2de6d0; the name is invented
    void ChooseFinalApproachNPCs();
    // 0x2dee40
    void DoSomethingIfAnotherNPCIsOnTheSameEvent(AEAIController *AI);
    // 0x2d9490; the name is invented
    void NoteGoalEnd(AEAIController *AI, INT Status);
    // 0x2d89c0; the name is invented
    void SetNPCLastKnown(AEPawn *Enemy, FVector Place, FLOAT Time, AEAIZone *Zone);
    INT FindEnemySlot(AEPawn *EnemyPawn)  // put in line; the name is invented
    {
        for (INT i = 0; i < 2; i++) {
            if (Enemies[i].EnemyPawn == EnemyPawn)
                return i;
        }
        return 0;
    }
    // 0x2d9340; the name is invented
    INT FindZone(UENavMesh *Nav, FVector Place);
    // 0x2d9830; the name is invented
    void SetZoneNormals(FCoverZone &Zone, UENavMesh *Nav, UBOOL bUseNormals);
    // 0x2d9ba0; the name is invented
    void FindNextVertex(UENavMesh *Nav, INT Vertex, UBOOL bUnused, const TArray<INT> &Edges, const INT &Previous,
        INT &Next, UBOOL &bEnd, INT &Kind, const TArray<INT> &Borders);
    // 0x2db7b0; the name is invented
    void GetVisibleTriangles(UENavMesh *Nav, FName SubNavMesh, AEPawn *Enemy, FVector Place, FLOAT Radius,
        INT Unused, TArray<INT> &Triangles);
    // 0x2db900; the name is invented
    void GetUsedCover(TArray<INT> &Indexes);
    // 0x2e03b0; the name is invented
    void FindCover(INT SetIndex, FCoverInfo &Info, const TArray<INT> &Borders);
    // 0x2e33b0; the name is invented
    void ProcessCoverInfos();
    // 0x2d9e40; the name is invented
    UBOOL FindInfoSet(AEAIController *AI, UENavMesh *Nav, AActor *CoverActor, UBOOL bSoldiers, FInfoSet *&Set);
    // 0x2db960; the name is invented
    void GetOtherLocations(AEAIController *AI, TArray<FVector> &Locations);
    // 0x2db9f0; the name is invented
    void GetDestinations(AEAIController *AI, TArray<FVector> &Locations);
    // 0x2e26a0; the name is invented
    UBOOL IsMyTurnForPath(AEAIController *AI, INT Kind);
    // 0x2e30f0; the name is invented
    void AddCoverUser(AEPattern *Pattern, UENavMesh *Nav, FName SubNavMesh, AActor *CoverActor, FLOAT Radius,
        FLOAT FOV, UBOOL bOnlyCoverZones, UBOOL bSoldiers);
    // 0x2dba90; the name is invented
    void GetCoverLocations(AEAIController *AI, TArray<FVector> &Locations);
    // 0x2dd810; the name is invented
    void ShareEnemy(AEPawn *Enemy, AEAIController *AI, UBOOL a, UBOOL b, UBOOL c);
    // 0x2e0150
    void MergeAttackingGroups(AEPawn *EPawn);

    DECLARE_LAZY_CLASS_IN(AEAIManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_AI_AI_MANAGER_H
