// ai_manager_groups.cpp -- how AEAIManager deals with the group of characters that belong to one zone

#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../core/compiled_out_check.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../mesh/skeletal_mesh.h"
#include "../mission/echelon_level_info.h"
#include "../../math/app_math.h"
#include "../../navigation/nav_mesh.h"
#include "../objects/changed_actor_manager.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"

// AEAIManager::FindZone (0x2d9340) -- the zone of a navigation mesh that a place lies in, or -1.
INT AEAIManager::FindZone(UENavMesh *Nav, FVector Place)
{
    INT Zone = -1;
    if (Place != GDefaultVector) {
        INT Triangle = -1;
        FVector Point;
        Nav->FindTriangle(NAME_None, Place, Triangle, Point, -1, 1, 0, 0, 0x1001);
        if (Triangle < 0) {
            Nav->FindNearestTriangle(NAME_None, Place, Triangle, 0, 0, -1, 0, 1);
            if (Triangle >= 0)
                Zone = Nav->FindZoneOfTriangle(Triangle, -1);
            else
                Zone = -1;
        } else {
            Zone = Nav->FindZoneOfTriangle(Triangle, -1);
        }
    }
    return Zone;
}

// AEAIManager::KnowsNoInertNPC (0x2d9440) -- whether no enemy an AI knows is an inert NPC.
UBOOL AEAIManager::KnowsNoInertNPC(AEAIController *AI)
{
    UBOOL bNone = 1;
    INT i = 0;
    while (i < AI->EnemyInfo.Num()) {
        AEPawn *Known = AI->EnemyInfo(i).EPawn;
        if (Known->bIsNPCPawn && Known->bIsInert) {
            bNone = 0;
            break;
        }
        i++;
    }
    return bNone;
}

// AEAIManager::NoteGoalEnd (0x2d9490) -- an AI remembers how its goal ended.
void AEAIManager::NoteGoalEnd(AEAIController *AI, INT Status)
{
    UEGoal *Goal = AI->GoalList->eventGetCurrent();
    if (Goal) {
        AI->LastGoalType = Goal->eType;
        AI->LastGoalStatus = Status;
        AI->LastGoalID = Goal->GoalID;
        AI->LastTransKey = Goal->TransKey;
    }
}

// AEAIManager::FindNextVertex (0x2d9ba0) -- follows the border of a navigation mesh to the next vertex.
void AEAIManager::FindNextVertex(UENavMesh *Nav, INT Vertex, UBOOL bUnused, const TArray<INT> &Edges,
    const INT &Previous, INT &Next, UBOOL &bEnd, INT &Kind, const TArray<INT> &Borders)
{
    Next = -1;
    for (INT i = 0; i < Edges.Num(); i += 2) {
        if (Edges(i) == Vertex && Edges(i + 1) != Previous) {
            Next = Edges(i + 1);
            break;
        }
        if (Edges(i + 1) == Vertex && Edges(i) != Previous) {
            Next = Edges(i);
            break;
        }
    }
    bEnd = 1;
    if (Next != -1) {
        for (INT i = 0; i < Edges.Num(); i += 2) {
            if ((Edges(i) == Vertex || Edges(i + 1) == Vertex) && (Edges(i) == Previous || Edges(i + 1) == Previous)) {
                FVector Way;
                FVector Start = Nav->Vertices(Edges(i));
                FVector Side = Nav->Vertices(Edges(i + 1));
                Side = Side - Start;
                Side = Side ^ FVector(0.0f, 0.0f, -1.0f);
                Way = Nav->Vertices(Next) - Nav->Vertices(Vertex);
                for (INT j = 0; j < Borders.Num(); j += 3) {
                    if ((Borders(j) == Edges(i) || Borders(j) == Edges(i + 1))
                        && (Borders(j + 1) == Edges(i) || Borders(j + 1) == Edges(i + 1))) {
                        Kind = Borders(j + 2);
                        break;
                    }
                }
                if ((Side.SafeNormal() | Way.SafeNormal()) > -0.2f) {
                    bEnd = 0;
                    if (!(Kind & 2) || (Kind & 0x64))
                        Next = -1;
                }
                break;
            }
        }
    }
}

// AEAIManager::FindInfoSet (0x2d9e40) -- finds the fresh results about the cover that an actor gives on a navigation
// mesh.
UBOOL AEAIManager::FindInfoSet(AEAIController *AI, UENavMesh *Nav, AActor *CoverActor, UBOOL bSoldiers, FInfoSet *&Set)
{
    UBOOL bFound = 0;
    for (INT i = 0; i < CoverInfos.Num(); i++) {
        FCoverInfo &Info = CoverInfos(i);
        if (Info.ActorRef == CoverActor && bSoldiers == Info.bAreSoldiers && GFrameTime - Info.LastProcessFrame <= 1) {
            for (INT j = 0; j < Info.InfoSets.Num(); j++) {
                if (Info.InfoSets(j).Nav == Nav) {
                    Set = &Info.InfoSets(j);
                    bFound = 1;
                    break;
                }
            }
        }
    }
    return bFound;
}

// AEAIManager::FindFinalApproachNPC (0x2d9f50) -- finds the character that makes the final approach to an enemy.
AEPawn *AEAIManager::FindFinalApproachNPC(AEPawn *Enemy)
{
    for (INT i = 0; i < Level->EAIZones.Num(); i++) {
        AEAIZone *Zone = Level->EAIZones(i);
        for (INT j = 0; j < Zone->Members.Num(); j++) {
            AEAIController *Other = (AEAIController *)Zone->Members(j)->Controller;
            UBOOL bDisabled = 1;
            if (Other && Other->EPawn)
                bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
            if (Other && Other->Pattern && Other->EPawn && !bDisabled && Other->Pattern->bFinalApproach
                && Other->Enemy == Enemy)
                return (AEPawn *)Zone->Members(j);
        }
    }
    return 0;
}

// AEAIManager::GetUsedCover (0x2db900) -- lists the cover zones that the patterns of the AIs use.
void AEAIManager::GetUsedCover(TArray<INT> &Indexes)
{
    Indexes.Reset();
    for (AController *Controller = Level->ControllerList; Controller; Controller = Controller->nextController) {
        if (!Controller->bIsPlayer) {
            AEAIController *Other = (AEAIController *)Controller;
            if (Other->Pattern && Other->Pattern->CoverIdx >= 0)
                Indexes.AddItem(Other->Pattern->CoverIdx);
        }
    }
}

// AEAIManager::GetOtherLocations (0x2db960) -- lists the places of the other characters that can act.
void AEAIManager::GetOtherLocations(AEAIController *AI, TArray<FVector> &Locations)
{
    check(AI);
    Locations.Reset();
    for (AController *Controller = Level->ControllerList; Controller; Controller = Controller->nextController) {
        if (!Controller->bIsPlayer && Controller != AI) {
            AEAIController *Other = (AEAIController *)Controller;
            if (Other->Pattern && Other->EPawn && !Other->bNotResponsive
                && !(Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable()))
                Locations.AddItem(Other->EPawn->Location);
        }
    }
}

// AEAIManager::GetDestinations (0x2db9f0) -- lists the places that the other characters move to.
void AEAIManager::GetDestinations(AEAIController *AI, TArray<FVector> &Locations)
{
    check(AI);
    Locations.Reset();
    for (AController *Controller = Level->ControllerList; Controller; Controller = Controller->nextController) {
        if (!Controller->bIsPlayer && Controller != AI) {
            AEAIController *Other = (AEAIController *)Controller;
            if (Other->Pattern && Other->EPawn && !Other->bNotResponsive && Other->MovingDest != GDefaultVector
                && !(Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable()))
                Locations.AddItem(Other->MovingDest);
        }
    }
}

// AEAIManager::GetCoverLocations (0x2dba90) -- lists the places where the other characters take cover.
void AEAIManager::GetCoverLocations(AEAIController *AI, TArray<FVector> &Locations)
{
    check(AI);
    Locations.Reset();
    for (AController *Controller = Level->ControllerList; Controller; Controller = Controller->nextController) {
        if (!Controller->bIsPlayer && Controller != AI) {
            AEAIController *Other = (AEAIController *)Controller;
            if (Other->Pattern && Other->EPawn && Other->Pattern->CoverLocation != GDefaultVector
                && !Other->bNotResponsive && !(Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable()))
                Locations.AddItem(Other->Pattern->CoverLocation);
        }
    }
}

// AEAIManager::GetGroupMembers (0x2dd080) -- lists the other characters of a pawn's zone. With a only the inert
// ones count, otherwise those that can act. With b only soldiers count.
void AEAIManager::GetGroupMembers(AEPawn *EPawn, TArray<AEPawn *> &Members, UBOOL a, UBOOL b)
{
    if (!EPawn)
        return;
    AEAIZone *Zone = EPawn->CurrentEAIZone;
    if (!Zone)
        return;
    Members.Reset();
    TArray<AEPawn *> &ZoneMembers = *(TArray<AEPawn *> *)&Zone->Members;
    if (a) {
        for (INT i = 0; i < ZoneMembers.Num(); i++) {
            if (EPawn != ZoneMembers(i) && ZoneMembers(i)->bIsInert)
                Members.AddItem(ZoneMembers(i));
        }
    } else {
        for (INT i = 0; i < ZoneMembers.Num(); i++) {
            if (EPawn != ZoneMembers(i)) {
                AEAIController *Other = (AEAIController *)ZoneMembers(i)->Controller;
                if (Other && Other->EPawn && Other->Pattern && !Other->bNotResponsive && (!b || Other->Pattern->bIsSoldier)
                    && !(Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable()))
                    Members.AddItem(ZoneMembers(i));
            }
        }
    }
}

// AEAIManager::GetTeamMembers (0x2dd1b0) -- lists the members of a pawn's group by distance. Those in the pawn's
// own zone come first.
void AEAIManager::GetTeamMembers(AEPawn *EPawn, TArray<AEAIPawn *> &Members)
{
    TArray<AEPawn *> Group;
    TArray<AEAIPawn *> Sorted;
    TArray<FLOAT> Distances;

    Members.Reset();
    GetGroupMembers(EPawn, Group, 0, 0);
    for (INT i = 0; i < Group.Num(); i++) {
        check(i < Group.Num());
        AEAIPawn *Member = (AEAIPawn *)Group(i);
        if (EPawn != Member) {
            FLOAT Distance = (EPawn->Location - Member->Location).Size2D();
            UBOOL bInserted = 0;
            for (INT j = 0; j < Distances.Num(); j++) {
                check(j < Distances.Num());
                if (Distance < Distances(j)) {
                    Distances.Insert(j);
                    Distances(j) = Distance;
                    Sorted.Insert(j);
                    Sorted(j) = Member;
                    bInserted = 1;
                    break;
                }
            }
            if (!bInserted) {
                Sorted.AddItem(Member);
                Distances.AddItem(Distance);
            }
        }
    }

    AEAIController *AI = (AEAIController *)EPawn->Controller;
    INT Zone = AI->CurrentNavMesh->FindZoneOfTriangle(AI->CurrentNavIndex, -1);
    for (i = 0; i < Sorted.Num(); i++) {
        check(i < Sorted.Num());
        AEAIController *Other = Sorted(i)->AI;
        if (AI->CurrentSubNavMesh == Other->CurrentSubNavMesh && AI->CurrentNavMesh == Other->CurrentNavMesh &&
            Other->CurrentNavMesh->FindZoneOfTriangle(Other->CurrentNavIndex, -1) == Zone) {
            check(i < Sorted.Num());
            Members.AddItem(Sorted(i));
            Sorted.Remove(i);
            i--;
        }
    }
    for (i = 0; i < Sorted.Num(); i++)
        Members.AddItem(Sorted(i));
}

// AEAIManager::RemoveCoverUser (0x2dd540) -- a pattern no longer uses the cover that an actor gives.
void AEAIManager::RemoveCoverUser(AEPattern *Pattern, AActor *CoverActor)
{
    for (INT i = 0; i < CoverInfos.Num(); i++) {
        if (CoverInfos(i).ActorRef == CoverActor) {
            CoverInfos(i).Users.RemoveItem(Pattern);
            return;
        }
    }
}

// AEAIManager::ShareEnemy (0x2dd810) -- an AI tells its group about an enemy.
void AEAIManager::ShareEnemy(AEPawn *Enemy, AEAIController *AI, UBOOL a, UBOOL b, UBOOL c)
{
    TArray<AEPawn *> Members;
    INT Index = AI->FindEnemyIndex(Enemy);
    FEnemyInformation *Info;
    FLOAT Time;
    if (!a) {
        INT Slot = FindEnemySlot(Enemy);
        Enemies[Slot].DeductionBaseLocation = GDefaultVector;
        Enemies[Slot].DeductionSegments.Reset();
        Time = AI->EnemyInfo(Index).LastKnownEnemyTime;
        Info = &AI->EnemyInfo(Index);
    } else {
        Time = AI->EnemyInfo(Index).LastKnownEnemyTime;
        Info = &AI->EnemyInfo(Index);
    }
    SetNPCLastKnown(Enemy, Info->LastKnownEnemyLocation, Time, AI->EPawn->CurrentEAIZone);
    GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Other = (AEAIController *)Members(i)->Controller;
        UBOOL bDisabled = 1;
        if (Other && Other->EPawn)
            bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
        if (Other && Other->EPawn && !bDisabled && AI->EPawn->GroupID == Other->EPawn->GroupID) {
            if (a && !b) {
                INT OtherIndex = 0;
                for (INT j = 0; j < Other->EnemyInfo.Num(); j++) {
                    if (Other->EnemyInfo(j).EPawn == Enemy) {
                        OtherIndex = j;
                        break;
                    }
                }
                Other->SetLastKnownEnemyLocation(OtherIndex, GetNPCLastKnownLoc(Enemy));
            } else if (Other->UpdateEnemyPlace(Enemy, GetNPCLastKnownLoc(Enemy), Time) && !c) {
                for (INT j = 0; j < InternList.Num(); j++) {
                    if (InternList(j).Instigator == Other && InternList(j).EventType == AI_STOP_ATTACK)
                        InternList(j).EventType = AI_REMOVE_FROM_LIST;
                }
                if (Other->Pattern && !Other->Pattern->bInAttack && Enemy) {
                    Other->AIEvent.EventType = AI_BACKUP_ATTACK;
                    Other->AIEvent.EventTarget = Enemy;
                    Other->AIEvent.EventActor = AI;
                    AIEventCallBack(Other, Other->AIEvent);
                }
            }
        }
    }
}

// AEAIManager::SetCoverFireMode (0x2ddaf0) -- turns cover fire on or off for the team of an AI.
void AEAIManager::SetCoverFireMode(UBOOL bCoverFire, AEAIController *AI)
{
    TArray<AEPawn *> Members;
    GetGroupMembers(AI->EPawn, Members, 0, 0);
    if (!bCoverFire)
        AI->Pattern->bPrepareForCoverFire = 0;
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Other = (AEAIController *)Members(i)->Controller;
        UBOOL bDisabled = 1;
        if (Other && Other->EPawn)
            bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
        if (Other && Other->Pattern && Other->EPawn && !bDisabled && AI->EPawn->GroupID == Other->EPawn->GroupID) {
            Other->Pattern->bCoverFireNeeded = bCoverFire;
            if (!bCoverFire)
                Other->Pattern->bPrepareForCoverFire = 0;
        }
    }
}

// AEAIManager::PrepareTeamForCoverFire (0x2ddc30) -- tells an AI and its team to get ready for cover fire.
void AEAIManager::PrepareTeamForCoverFire(UBOOL bCoverFire, AEAIController *AI)
{
    TArray<AEPawn *> Members;
    GetGroupMembers(AI->EPawn, Members, 0, 0);
    AEPawn *Pawn = AI->EPawn;
    Members.AddItem(Pawn);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Other = (AEAIController *)Members(i)->Controller;
        UBOOL bDisabled = 1;
        if (Other && Other->EPawn)
            bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
        if (Other && Other->Pattern && Other->EPawn && !bDisabled && AI->EPawn->GroupID == Other->EPawn->GroupID) {
            Other->Pattern->bCoverFireNeeded = 0;
            Other->Pattern->bPrepareForCoverFire = bCoverFire;
        }
    }
}

// AEAIManager::IsTeamReadyForCoverFire (0x2ddd90) -- whether nobody of the team still walks to his place.
UBOOL AEAIManager::IsTeamReadyForCoverFire(AEAIController *AI)
{
    TArray<AEPawn *> Members;
    GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Other = (AEAIController *)Members(i)->Controller;
        UBOOL bDisabled = 1;
        if (Other && Other->EPawn)
            bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
        if (Other && Other->Pattern && Other->EPawn && !bDisabled && AI->EPawn->GroupID == Other->EPawn->GroupID) {
            FName FireState(L"s_PeekFire");
            if (Other->Pattern->IsInState(FireState) && !Other->Pattern->bReadyForCoverFire)
                return 0;
        }
    }
    return 1;
}

// AEAIManager::IsTeamInAttackMode (0x2de380) -- whether somebody of the team attacks an enemy that still lives.
UBOOL AEAIManager::IsTeamInAttackMode(AEAIController *AI)
{
    TArray<AEPawn *> Members;
    GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Other = (AEAIController *)Members(i)->Controller;
        UBOOL bDisabled = 1;
        if (Other && Other->EPawn)
            bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
        if (Other && Other->Pattern && Other->EPawn && !bDisabled && AI->EPawn->GroupID == Other->EPawn->GroupID) {
            if (Other->Enemy && Other->Enemy->Health <= 0)
                return 0;
            if (Other->Pattern->bInAttack)
                return 1;
        }
    }
    return 0;
}

// AEAIManager::IsMyTurn (0x2de4d0) -- whether an AI is the first on a list of those that wait for their turn. An AI
// that is not on the list yet is added.
UBOOL AEAIManager::IsMyTurn(AEAIController *AI, TArray<FsAICtrlAndGTicks> &List, UBOOL bUpdate)
{
    FsAICtrlAndGTicks Entry;
    if (List.Num() == 0) {
        Entry.pEAICtrl = AI;
        Entry.iGTicks = GFrameTime - 1;
        List.AddItem(Entry);
        return 1;
    }
    if (List(0).pEAICtrl == AI) {
        if (bUpdate)
            List(0).iGTicks = GFrameTime;
        return 1;
    }
    for (INT i = 1; i < List.Num(); i++) {
        if (List(i).pEAICtrl == AI) {
            List(i).iGTicks = GFrameTime;
            return 0;
        }
    }
    Entry.pEAICtrl = AI;
    Entry.iGTicks = GFrameTime;
    List.AddItem(Entry);
    return 0;
}

// AEAIManager::IsMyTurnOrAdd (0x2de590) -- the same, but with bAdd an AI only takes its place on the list.
UBOOL AEAIManager::IsMyTurnOrAdd(AEAIController *AI, TArray<FsAICtrlAndGTicks> &List, UBOOL bAdd)
{
    FsAICtrlAndGTicks Entry;
    INT i;
    if (bAdd) {
        for (i = 0; i < List.Num(); i++) {
            if (List(i).pEAICtrl == AI) {
                List(i).iGTicks = GFrameTime;
                return 0;
            }
        }
        Entry.pEAICtrl = AI;
        Entry.iGTicks = GFrameTime;
        List.AddItem(Entry);
        return 0;
    }
    if (List.Num() == 0) {
        Entry.pEAICtrl = AI;
        Entry.iGTicks = GFrameTime - 1;
        List.AddItem(Entry);
        return 1;
    }
    if (List(0).pEAICtrl == AI)
        return 1;
    for (i = 1; i < List.Num(); i++) {
        if (List(i).pEAICtrl == AI) {
            List(i).iGTicks = GFrameTime;
            return 0;
        }
    }
    Entry.pEAICtrl = AI;
    Entry.iGTicks = GFrameTime;
    List.AddItem(Entry);
    return 0;
}

// AEAIManager::ChooseFinalApproachNPCs (0x2de6d0) -- for each enemy the nearest character of the group that hunts it
// makes the final approach.
void AEAIManager::ChooseFinalApproachNPCs()
{
    FLOAT Best = -1.0f;
    TArray<FSDistCont> Sorted;
    check(GetLevel());
    for (INT i = 0; i < 2; i++) {
        if (Enemies[i].EnemyPawn) {
            Enemies[i].FinalApproachNPC = 0;
            AEPawn *Hunter = FindFinalApproachNPC(Enemies[i].EnemyPawn);
            if (Hunter) {
                TArray<AEPawn *> Members;
                INT GroupID = Hunter->GroupID;
                GetGroupMembers(Hunter, Members, 0, 0);
                Members.AddItem(Hunter);
                for (INT j = 0; j < Members.Num(); j++) {
                    AEAIController *Other = (AEAIController *)Members(j)->Controller;
                    UBOOL bDisabled = 1;
                    if (Other && Other->EPawn)
                        bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
                    if (Other && Other->Pattern && Other->EPawn && !bDisabled && GroupID == Other->EPawn->GroupID
                        && Other->Enemy == Enemies[i].EnemyPawn && Other->Pattern->VirtualSlot168()) {
                        FSDistCont Entry;
                        const FVector &Place = Other->EPawn->Location;
                        const FVector &Goal = Enemies[i].NPCLastKnownLocation;
                        FVector Delta(Place.X - Goal.X, Place.Y - Goal.Y, Place.Z - Goal.Z);
                        FLOAT Distance = Delta.Size();
                        Entry.C = Other;
                        Entry.fDist = Distance;
                        for (INT k = 0; k < Sorted.Num(); k++) {
                            if (Distance < Sorted(k).fDist)
                                break;
                        }
                        Sorted.Insert(k);
                        Sorted(k) = Entry;
                        if (Distance < Best || Best < 0.0f) {
                            Best = Distance;
                            Enemies[i].FinalApproachNPC = Other->EPawn;
                        }
                    }
                }
            }
        }
    }
}

// Whether a pawn is on the list of enemies of an AI. The name is invented.
static inline UBOOL IsEnemyOf(AEAIController *AI, AEPawn *EPawn)
{
    for (INT i = 0; i < AI->EnemyInfo.Num(); i++) {
        if (AI->EnemyInfo(i).EPawn == EPawn)
            return 1;
    }
    return 0;
}

// AEAIManager::FindPartner (0x2de950) -- finds somebody to search together with. Role receives 1 for the leader and
// 2 for the follower.
UBOOL AEAIManager::FindPartner(AEAIController *AI, FEAIEvent Event, INT *Role)
{
    TArray<AEAIPawn *> Members;
    static FName StateDefault(L"s_Default", FNAME_Intrinsic);

    check(AI);
    if (AI->Pattern && Event.StateName == AI->Pattern->Search && !AI->Pattern->Follower && !AI->Pattern->Leader) {
        INT Zone = AI->CurrentNavMesh->FindZoneOfTriangle(AI->CurrentNavIndex, -1);
        FVector EyeLocation, OtherLocation, Direction;
        AI->EPawn->GetEyeInfo(EyeLocation, Direction, 0);
        GetTeamMembers(AI->EPawn, Members);
        for (INT i = 0; i < Members.Num(); i++) {
            check(i < Members.Num());
            AEAIController *Other = Members(i)->AI;
            if (AI == Other)
                continue;
            UBOOL bDisabled = 1;
            if (Other && Other->EPawn)
                bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
            if (!Other || !Other->Pattern || !Other->EPawn || bDisabled || Other->Pattern->Leader || Other->Pattern->Follower
                || Other->Pattern->Helper || Other->Pattern->HelpRequester)
                continue;
            if (!AI->Pattern->bIsCivilian && Other->EPawn->GroupID != AI->EPawn->GroupID
                && AI->Pattern->CurrentNPCChokeZone != Other->Pattern->CurrentNPCChokeZone)
                continue;
            if (AI->CurrentSubNavMesh != Other->CurrentSubNavMesh || AI->CurrentNavMesh != Other->CurrentNavMesh
                || Other->Pattern->bIsCivilian || Other->Pattern->bIsDrone || IsEnemyOf(AI, Other->EPawn))
                continue;
            if (Other->Pattern->IsInState(Other->Pattern->Search)) {
                if (Other->Pattern->StateEvent.Zone == Event.Zone
                    && Zone == Other->CurrentNavMesh->FindZoneOfTriangle(Other->CurrentNavIndex, -1)) {
                    AI->Pattern->Leader = (AEAIPawn *)Other->EPawn;
                    Other->Pattern->Follower = (AEAIPawn *)AI->EPawn;
                    if (!Other->bFlashlight)
                        Other->Pattern->bShouldHandSignal = 1;
                    *Role = 1;
                    return 1;
                }
            } else if (Other->Pattern->IsInState(StateDefault)) {
                if (Zone == Other->CurrentNavMesh->FindZoneOfTriangle(Other->CurrentNavIndex, -1)) {
                    if (!AI->Pattern->bIsCivilian) {
                        FCheckResult Hit(1.0f, 0);
                        Other->EPawn->GetEyeInfo(OtherLocation, Direction, 0);
                        if (!XLevel->SingleLineCheck(Hit, AI->EPawn, EyeLocation, OtherLocation, 0x80000, GDefaultVector))
                            continue;
                    }
                    if (AI->Pattern->bIsCivilian) {
                        AI->Pattern->Leader = (AEAIPawn *)Other->EPawn;
                        Other->Pattern->Follower = (AEAIPawn *)AI->EPawn;
                        if (!Other->bFlashlight)
                            Other->Pattern->bShouldHandSignal = 1;
                        *Role = 1;
                        return 1;
                    }
                    AI->Pattern->Follower = (AEAIPawn *)Other->EPawn;
                    Other->Pattern->Leader = (AEAIPawn *)AI->EPawn;
                    if (!AI->bFlashlight)
                        AI->Pattern->bShouldHandSignal = 1;
                    *Role = 2;
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}

// AEAIManager::DoSomethingIfAnotherNPCIsOnTheSameEvent (0x2dee40) -- an AI follows the first of its group that it sees
// busy with the same event.
void AEAIManager::DoSomethingIfAnotherNPCIsOnTheSameEvent(AEAIController *AI)
{
    AEPattern *Pattern = AI->Pattern;
    if (!Pattern->bIsCivilian && !Pattern->bIsSoldier)
        return;
    TArray<AEPawn *> Members;
    FCheckResult Hit(1.0f, 0);
    GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Other = ((AEAIPawn *)Members(i))->AI;
        if (!Other)
            continue;
        if (Other->EPawn->Health <= 0)
            continue;
        AEPattern *OtherPattern = Other->Pattern;
        if (!OtherPattern)
            continue;
        if ((OtherPattern->bIsCivilian || OtherPattern->bIsSoldier) && !OtherPattern->Leader
            && !OtherPattern->Follower && !Pattern->Leader && !Pattern->Follower
            && OtherPattern->StateEvent.EventTarget
            && Pattern->StateEvent.EventTarget == OtherPattern->StateEvent.EventTarget
            && Pattern->CurrentNPCChokeZone == OtherPattern->CurrentNPCChokeZone
            && AI->CurrentNavMesh == Other->CurrentNavMesh && AI->CurrentSubNavMesh == Other->CurrentSubNavMesh) {
            FVector EyeLocation, OtherLocation, Direction, OtherDirection;
            AI->EPawn->GetEyeInfo(EyeLocation, Direction, 0);
            Other->EPawn->GetEyeInfo(OtherLocation, OtherDirection, 0);
            if (XLevel->SingleLineCheck(Hit, AI->EPawn, OtherLocation, EyeLocation, 0x3f, GDefaultVector, Other->EPawn)) {
                FName ReviveState(L"s_Revive");
                if (OtherPattern->IsInState(ReviveState)) {
                    Pattern->StateEvent.bFinished = 1;
                    OtherPattern->RetrieveStack((AEAIPawn *)AI->EPawn, 1);
                    OtherPattern->Follower = (AEAIPawn *)AI->EPawn;
                    FEAIEvent Event;
                    appMemzero(&Event, sizeof(Event));
                    Event.EventType = AI_GO_STATE_FOLLOWER;
                    Event.EventActor = Other->EPawn;
                    Event.bValue = 1;
                    Pattern->SendEventTo((AEAIPawn *)AI->EPawn, Event);
                }
            }
        }
    }
}

// AEAIManager::AddToGroupAcknowledgeLists (0x2df590) -- those of a pawn's group that stand in its zone or see it know
// about a changed actor.
void AEAIManager::AddToGroupAcknowledgeLists(AEPawn *EPawn, AActor *ChangedActor)
{
    TArray<AEPawn *> Members;
    GetGroupMembers(EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Other = (AEAIController *)Members(i)->Controller;
        if (Other && Other->EPawn && Other->EPawn->Region.ZoneNumber == EPawn->Region.ZoneNumber
            || Level->XLevel->Model->Zones[Other->EPawn->Region.ZoneNumber].Visibility.Test(EPawn->Region.ZoneNumber))
            ChangedActorManager->AddToAcknowledgeList(Other->EPawn, ChangedActor);
    }
}

// AEAIManager::MergeAttackingGroups (0x2e0150) -- an NPC takes the group of the characters of its zone that
// attack already.
void AEAIManager::MergeAttackingGroups(AEPawn *EPawn)
{
    INT GroupID = -1;
    AEAIZone *Zone = EPawn->CurrentEAIZone;
    if (EPawn->bIsNPCPawn && KnowsNoInertNPC((AEAIController *)EPawn->Controller)) {
        for (INT i = 0; i < Zone->Members.Num(); i++) {
            if (EPawn != Zone->Members(i)) {
                AEAIController *Other = (AEAIController *)Zone->Members(i)->Controller;
                if (Other && Other->EPawn && Other->Pattern && Other->Pattern->bInAttack
                    && !(Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable()))
                    GroupID = Other->EPawn->GroupID;
            }
        }
        if (GroupID >= 0) {
            TArray<AEPawn *> Members;
            GetGroupMembers(EPawn, Members, 0, 0);
            for (INT i = 0; i < Members.Num(); i++) {
                AEAIController *Other = (AEAIController *)Members(i)->Controller;
                if (Other->EPawn->GroupID == EPawn->GroupID)
                    Other->EPawn->GroupID = GroupID;
            }
            EPawn->GroupID = GroupID;
            AEAIController *AI = (AEAIController *)EPawn->Controller;
            AI->SetLastKnownEnemyLocation(AI->iEnemy, GetNPCLastKnownLoc(AI->Enemy));
            AI->SetLastKnownEnemyTime(AI->iEnemy, GetNPCLastKnownTimeUpdate(AI->Enemy));
            ShareEnemy(AI->EnemyInfo(AI->iEnemy).EPawn, AI, 1, 1, 0);
        }
    }
}

// AEAIManager::IsMyTurnForPath (0x2e26a0) -- the same as IsMyTurnOrAdd for one of the three lists of those that wait
// for a path. Only one of the lists is served at a time.
UBOOL AEAIManager::IsMyTurnForPath(AEAIController *AI, INT Kind)
{
    if (Kind == 0) {
        if (PathRequestCounter == 0)
            return IsMyTurnOrAdd(AI, AICtrlNavigationList, 0);
        else
            return IsMyTurnOrAdd(AI, AICtrlNavigationList, 1);
    } else if (Kind == 1) {
        if (PathRequestCounter == 1)
            return IsMyTurnOrAdd(AI, AICtrlStrategyList, 0);
        else
            return IsMyTurnOrAdd(AI, AICtrlStrategyList, 1);
    } else if (Kind == 2) {
        if (PathRequestCounter == 2)
            return IsMyTurnOrAdd(AI, AICtrlSearchList, 0);
        else
            return IsMyTurnOrAdd(AI, AICtrlSearchList, 1);
    } else {
        return 0;
    }
}

// AEAIManager::AddCoverUser (0x2e30f0) -- a pattern uses the cover that an actor gives on a navigation mesh.
void AEAIManager::AddCoverUser(AEPattern *Pattern, UENavMesh *Nav, FName SubNavMesh, AActor *CoverActor, FLOAT Radius,
    FLOAT FOV, UBOOL bOnlyCoverZones, UBOOL bSoldiers)
{
    if (!CoverActor || !Pattern)
        return;
    for (INT i = 0; i < CoverInfos.Num(); i++) {
        if (CoverInfos(i).ActorRef == CoverActor && (CoverInfos(i).bAreSoldiers && bSoldiers
            || !CoverInfos(i).bAreSoldiers && !bSoldiers)) {
            CoverInfos(i).Users.AddUniqueItem(Pattern);
            for (INT j = 0; j < CoverInfos(i).InfoSets.Num(); j++) {
                if (CoverInfos(i).InfoSets(j).Nav == Nav)
                    return;
            }
            FInfoSet Set;
            appMemzero(&Set, sizeof(Set));
            Set.Nav = Nav;
            Set.SubNavMesh = SubNavMesh;
            CoverInfos(i).InfoSets.AddZeroed();
            CoverInfos(i).InfoSets.Last() = Set;
            return;
        }
    }
    FInfoSet Set;
    appMemzero(&Set, sizeof(Set));
    Set.Nav = Nav;
    Set.SubNavMesh = SubNavMesh;
    if (Nav) {
        FCoverInfo Info;
        appMemzero(&Info, sizeof(Info));
        Info.ActorRef = CoverActor;
        Info.Radius = Radius;
        Info.FOV = FOV;
        Info.bOnlyCoverZones = bOnlyCoverZones;
        Info.LastProcessFrame = 0;
        Info.InfoSets.Reset();
        Info.Users.Reset();
        Info.Users.AddItem(Pattern);
        Info.bAreSoldiers = bSoldiers;
        Info.InfoSets.AddZeroed();
        Info.InfoSets.Last() = Set;
        CoverInfos.AddZeroed();
        CoverInfos.Last() = Info;
    }
}

// AEAIManager::ProcessCoverInfos (0x2e33b0) -- looks for the cover that one actor gives and forgets one that nobody
// uses.
void AEAIManager::ProcessCoverInfos()
{
    if (CoverInfos.Num() == 1)
        CoverInfoIdx = 0;
    if (CoverInfoIdx >= CoverInfos.Num())
        CoverInfoIdx = 0;
    for (INT i = CoverInfoIdx; i < CoverInfos.Num(); i++) {
        FCoverInfo *Info = &CoverInfos(i);
        if (Info && Info->Users.Num() > 0) {
            for (INT j = 0; j < Info->InfoSets.Num(); j++) {
                if (Info->bAreSoldiers)
                    FindCover(j, *Info, Info->InfoSets(j).Nav->SoldierBorders);
                else
                    FindCover(j, *Info, Info->InfoSets(j).Nav->Borders);
            }
            Info->LastProcessFrame = GFrameTime;
            if (i + 1 < CoverInfos.Num())
                CoverInfoIdx++;
            else
                CoverInfoIdx = 0;
            break;
        }
    }
    for (INT k = 0; k < CoverInfos.Num(); k++) {
        if (!CoverInfos(k).ActorRef) {
            CoverInfos.Remove(k);
            return;
        }
        if (CoverInfos(k).Users.Num() <= 0) {
            CoverInfos.Remove(k);
            return;
        }
    }
}
