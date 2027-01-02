// ABaseCivilian: what a civilian or soldier asks about the other members of its group.

#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../objects/base_door.h"
#include "../objects/gameplay_object.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "civilian_views.h"
#include "goal.h"
#include "nav_mesh_views.h"
#include "pattern.h"
#include "search_manager.h"

// ABaseCivilian::ShouldSwitchChromatic (0x3a7e0): the method behind the script function of this name.
UBOOL ABaseCivilian::ShouldSwitchChromatic(const FVector &searchPoint, AEGameplayObject *&ChromaticObj)
{
    if (FindChromaticObj(searchPoint, ChromaticObj)) {
        if (IsBehindChromaticObj(ChromaticObj))
            ChromaticObj = (AEGameplayObject *)ChromaticObj->Owner;
        return 1;
    }
    return 0;
}

// ABaseCivilian::execLocationIsOccupied (0x3adf0): script native 3492, named by the script package.
void ABaseCivilian::execLocationIsOccupied(FFrame &Stack, void *const Result)
{

    P_GET_VECTOR(Loc);
    P_FINISH;

    TArray<AEPawn *> Members;
    UBOOL bOccupied = 0;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);

    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Controller = (AEAIController *)Members(i)->Controller;
        if (Members(i)->Velocity == GDefaultVector) {
            if ((Loc - Members(i)->Location).Size2D() < 75.0f ) {
                bOccupied = 1;
                break;
            }
            if (Controller && Controller->Pattern && (Loc - Controller->Pattern->CoverLocation).Size() < 75.0f) {
                bOccupied = 1;
                break;
            }
        }
    }
    *(DWORD *)Result = bOccupied;
}

// ABaseCivilian::TeamAlreadySearchingLoc (0x3afc0): the method behind the script function of this name.
UBOOL ABaseCivilian::TeamAlreadySearchingLoc(const FVector &Loc)
{
    UBOOL bSearching = 0;
    TArray<AEPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member && Member->Pattern && Member->Pattern->bInSearch &&
            (Loc - Member->Pattern->StateEvent.EventLocationB).Size() < 200.0f) {
            bSearching = 1;
            break;
        }
    }
    return bSearching;
}

// ABaseCivilian::ShareTeamStress (0x3b200): takes over the highest stress of the group. The name is invented.
void ABaseCivilianView::ShareTeamStress()
{
    TArray<AEPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        UBOOL bDisabled = Member->EPawn->bDisableAI && Member->EPawn->IsReallyDisable();
        if (Member->Pattern && CurrentNPCChokeZone == Member->Pattern->CurrentNPCChokeZone &&
            !Member->EPawn->bCannotStress && !bDisabled) {
            Stress_ReactionStep = Max(Stress_ReactionStep, Member->Pattern->Stress_ReactionStep);
            if (Member->Pattern->bAlreadyReceivedAIEvent)
                bAlreadyReceivedAIEvent = Member->Pattern->bAlreadyReceivedAIEvent;
        }
    }
    if (IsStressed())
        StopScriptedPatterns(AI);
}

// ABaseCivilian::execCheckIfTeamIsResponsive (0x3d290): script native 2282, named by the script package.
void ABaseCivilian::execCheckIfTeamIsResponsive(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEPawn, TargetNPC);
    P_FINISH;

    TArray<AEPawn *> Members;
    AI->AIManager->GetGroupMembers(TargetNPC, Members, 0, 0);
    Members.AddItem((AEAIPawn *)TargetNPC);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member && Member->EPawn && Member->EPawn->GroupID == TargetNPC->GroupID && !Member->bNotResponsive) {
            *(DWORD *)Result = 1; goto Done;
        }
    }
    *(DWORD *)Result = 0;
Done:
    ;
}

// ABaseCivilian::execCheckIfInSameTeamChokeZone (0x3d3e0): script native 2283, named by the script package.
void ABaseCivilian::execCheckIfInSameTeamChokeZone(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEPawn, Target);
    P_GET_VECTOR_OPTX(Point, GDefaultVector);
    P_FINISH;

    UBOOL bSame = 0;
    INT Triangle;
    FVector Found;
    UENavMesh *NavMesh = AI->CurrentNavMesh;
    if (Point != GDefaultVector && !Target) {
        Triangle = -1;
        NavMesh->FindTriangle(AI->CurrentSubNavMesh, Point, Triangle, Found, -1, 1, 0, 0, 0x1001);
        if (Triangle < 0)
            NavMesh->FindNearestTriangle(AI->CurrentSubNavMesh, Point, Triangle, 0, 0x1001, -1, 0, 0);
        if (Triangle >= 0 && NavMesh->AreNeighbors(Triangle, AI->CurrentNavIndex)) {
            bSame = 1;
        }
    } else {
        TArray<AEPawn *> Members;
        if (!Target) {
            *(DWORD *)Result = 0;
            return;
        }
        AI->AIManager->GetGroupMembers(Target, Members, 0, 0);
        Members.AddItem((AEAIPawn *)Target);
        for (INT i = 0; i < Members.Num(); i++) {
            AEAIController *Member = (AEAIController *)Members(i)->Controller;
            if (Member && Member->EPawn && Member->EPawn->GroupID == Target->GroupID &&
                ((ABaseCivilianView *)this)->SameNPCPortalZone(Member->EPawn)) {
                bSame = 1;
                break;
            }
        }
    }
    if (bSame) {
        *(DWORD *)Result = 1;
        return;
    }
    *(DWORD *)Result = 0;
}

// ABaseCivilian::AmIAloneInTeam (0x3fff0): whether no other group member is left. The name is invented.
UBOOL ABaseCivilianView::AmIAloneInTeam()
{
    TArray<AEPawn *> Members;
    INT Count = 0;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (AI->EPawn->GroupID == Member->EPawn->GroupID)
            Count++;
    }
    if (Count > 0)
        return 0;
    return 1;
}

// ABaseCivilian::FindArmedNPCToHelpAtLocation (0x40120): the method behind the script function of this name.
UBOOL ABaseCivilian::FindArmedNPCToHelpAtLocation(AActor *&npc, const FVector &vTargetLocation)
{
    TArray<AEPawn *> Members;
    AEAIController *Best = 0;
    INT BestScore = 0;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member->EPawn->WeaponStance > 0) {
            FName Unconscious(L"s_Unconscious", FNAME_Add);
            if (!Member->IsInState(Unconscious)) {
                FName Dead(L"s_Dead", FNAME_Add);
                if (!Member->IsInState(Dead)) {
            UENavMesh *NavMesh = AI->CurrentNavMesh;
            INT Triangle = -1;
            INT TargetTriangle = -1;
            FVector Point;
            NavMesh->FindTriangle(AI->CurrentSubNavMesh, Member->EPawn->Location, Triangle, Point, -1, 1, 0,
                0, 0x1001);
            if (Triangle >= 0) {
                Member->CurrentNavMesh->FindTriangle(Member->CurrentSubNavMesh, vTargetLocation, TargetTriangle, Point,
                    -1, 1, 0, 0, 0x1001);
                if (Triangle >= 0 && TargetTriangle >= 0) {
                    FLOAT Distance = (Member->EPawn->Location - AI->EPawn->Location).Size();
                    if (Distance < 1500.0f) {
                        INT Score = 0;
                        if (AI->EPawn->GroupID == Member->EPawn->GroupID)
                            Score = 32;
                        if (((ABaseCivilianView *)this)->SameNPCPortalZone(Member->EPawn))
                            Score += 16;
                        if (Member->WasJustRendered())
                            Score += 8;
                        if (Distance < 500.0f)
                            Score += 4;
                        else if (Distance < 1000.0f)
                            Score += 2;
                        else
                            Score += 1;
                        if (Score > BestScore) {
                            BestScore = Score;
                            Best = Member;
                        }
                    }
                }
            }
            }
            }
        }
    }
    if (Best) {
        if (&npc) {
            npc = Best->EPawn;
            Best->bNeededByOtherNPC = 1;
        }
        return 1;
    }
    return 0;
}

// ABaseCivilian::execShouldIKick (0x40b80): script native 3483, named by the script package.
void ABaseCivilian::execShouldIKick(FFrame &Stack, void *const Result)
{
    P_GET_INT(iOutroZone);
    P_FINISH;

    UBOOL bKick = 1;
    TArray<AEPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member->Pattern && Member->Pattern->CurrentNPCChokeZone == iOutroZone &&
            (Member->EPawn->Location - AI->EPawn->Location).Size() < 500.0f) {
            bKick = 0;
            break;
        }
    }
    *(DWORD *)Result = bKick;
}

// ABaseCivilian::GetNearestTeamMemberDist (0x40cf0): distance from Loc to the nearest member. The name is invented.
FLOAT ABaseCivilianView::GetNearestTeamMemberDist(FVector Loc, UBOOL bOnlyInAttack)
{
    TArray<AEPawn *> Members;
    FLOAT Nearest = -1.0f;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEPawn *Member = Members(i);
        AEAIController *Controller = (AEAIController *)Member->Controller;
        if (Controller && Controller->Pattern && (!bOnlyInAttack || Controller->Pattern->bInAttack) &&
            Member->GroupID == AI->EPawn->GroupID) {
            FLOAT Distance = (Loc - Member->Location).Size();
            if (Distance < Nearest || Nearest < 0.0f)
                Nearest = Distance;
        }
    }
    return Nearest;
}

// ABaseCivilian::execExitDoorRadius (0x42b90): script native 1585, named by the script package.
void ABaseCivilian::execExitDoorRadius(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR_REF(Dest);
    P_GET_INT_REF(GoBack);
    P_FINISH;

    UBOOL bFound = 0;
    TArrayNoInit<FVector> &Places = DebugExitDoor; Places.ArrayNum = 0;

    AActor *Door;
    FVector Middle;

    if (InDoorRadius(AI->EPawn->Location, Door, Middle, 1)) 
        bFound = FindExitDoorPoint(Door, Middle, *Dest, *GoBack);
    *(DWORD *)Result = bFound;
}
