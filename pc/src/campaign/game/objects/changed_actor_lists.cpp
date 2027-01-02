// changed_actor_lists.cpp -- AEChangedActorManager: who looks for changed things, and who knows of which one
// The names of the methods are those of the script class and its natives.

#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../core/app_memory.h"
#include "changed_actor_manager.h"

// AEChangedActorManager::UpdateProcessVars (0x2e7e60) -- what a user wants to be tested, as flags: 1 for the player,
// 2 for the pawns, 4 and 8 for the two kinds of use of a changed actor.
INT AEChangedActorManager::UpdateProcessVars(eScannedActorType ScanType) const
{
    INT Flags = 0;
    switch (ScanType) {
    case SCAN_PlayerAndChangedPawns:
        Flags = 5;
        break;
    case SCAN_ChangedActors:
        Flags = 12;
        break;
    case SCAN_ChangedActorsAndPlayers:
        Flags = 9;
        break;
    case SCAN_ChangedActorsAndPawns:
        Flags = 15;
        break;
    }
    return Flags;
}

// AEChangedActorManager::IsInChangedActorList -- tells whether an actor is in the level's list of changed actors.
inline UBOOL AEChangedActorManager::IsInChangedActorList(AActor *poToCheck)
{
    if (poToCheck) {
        for (AActor *Changed = Level->ChangedActorsList; Changed; Changed = Changed->nextChangedActor) {
            if (poToCheck == Changed)
                return 1;
        }
    }
    return 0;
}

// AEChangedActorManager::FindNextProcessActor (0x2e80d0) -- goes to the next changed actor, or to the next pawn that is
// at work and has not changed itself.
UBOOL AEChangedActorManager::FindNextProcessActor(AActor **ppActor, UBOOL bProcessingChangedActor)
{
    if (bProcessingChangedActor) {
        if (!(iScanFlags & 12))
            return 0;
        if (!*ppActor)
            *ppActor = Level->ChangedActorsList;
        else if ((*ppActor)->nextChangedActor)
            *ppActor = (*ppActor)->nextChangedActor;
        else
            *ppActor = 0;
    } else {
        if (!(iScanFlags & 3))
            return 0;
        AController *Next = 0;
        if (!*ppActor)
            Next = Level->ControllerList;
        else if (((APawn *)*ppActor)->Controller)
            Next = ((APawn *)*ppActor)->Controller->nextController;
        *ppActor = 0;
        while (Next) {
            UBOOL bDisabled = 1;
            if (Next && Next->Pawn)
                bDisabled = Next->Pawn->bDisableAI && Next->Pawn->IsReallyDisable();
            if (!IsInChangedActorList(Next->Pawn) && !bDisabled) {
                *ppActor = Next->Pawn;
                break;
            }
            Next = Next->nextController;
        }
    }
    if (*ppActor)
        return 1;
    return 0;
}

// AEChangedActorManager::AddToAcknowledgeList (0x2e8630) -- a user knows of a changed actor and of all that belongs to
// it.
void AEChangedActorManager::AddToAcknowledgeList(AActor *CurrentUser, AActor *ChangedActor)
{
    TArray<AActor *> &Known = CurrentUser->AknowledgedChangedActors;
    Known.AddUniqueItem(ChangedActor);
    TArray<AActor *> Linked;
    ChangedActor->LinkedChangedActor(Linked, 0);
    for (INT i = 0; i < Linked.Num(); i++)
        Known.AddItem(Linked(i));
}

// AEChangedActorManager::RemoveFromAcknowledgeList (0x2e8700) -- a user forgets a changed actor and all that belongs to
// it.
void AEChangedActorManager::RemoveFromAcknowledgeList(AActor *CurrentUser, AActor *ChangedActor)
{
    if (CurrentUser) {
        TArray<AActor *> &Known = CurrentUser->AknowledgedChangedActors;
        Known.RemoveItem(ChangedActor);
        TArray<AActor *> Linked;
        ChangedActor->LinkedChangedActor(Linked, 0);
        for (INT i = 0; i < Linked.Num(); i++)
            Known.RemoveItem(Linked(i));
    }
}

// AEChangedActorManager::RemoveFromAllUsersAcknowledgeList (0x2e87a0) -- all users but one forget a changed actor.
void AEChangedActorManager::RemoveFromAllUsersAcknowledgeList(AActor *exChangedActor, AActor *ExcepThisUser)
{
    for (INT i = 0; i < UserList.Num(); i++) {
        FUserInfo *Info = &UserList(i);
        if (Info && Info->User && exChangedActor && Info->User != ExcepThisUser)
            RemoveFromAcknowledgeList(Info->User, exChangedActor);
    }
}

// AEChangedActorManager::SyncAcknowledgedList (0x2e8800) -- two guards tell each other what they know.
void AEChangedActorManager::SyncAcknowledgedList(AActor *NPC_One, AActor *NPC_Two)
{
    if (NPC_One && NPC_Two) {
        INT i;
        for (i = 0; i < NPC_One->AknowledgedChangedActors.Num(); i++)
        {
            AActor *Known = NPC_One->AknowledgedChangedActors(i);
            NPC_Two->AknowledgedChangedActors.AddUniqueItem(Known);
        }
        for (i = 0; i < NPC_Two->AknowledgedChangedActors.Num(); i++)
        {
            AActor *Known = NPC_Two->AknowledgedChangedActors(i);
            NPC_One->AknowledgedChangedActors.AddUniqueItem(Known);
        }
    }
}

// VIEW: FUserInfo with the constructor that Subscribe shows, to be joined with changed_actor_manager.h.
struct FNewUserInfo {
    AActor *User;
    INT iScanType;
    DWORD bTestLuminosity : 1;
    TArrayNoInit<AActor *> ValidTo;

    FNewUserInfo() { appMemset(this, 0, sizeof(*this)); }
};

// AEChangedActorManager::Subscribe (0x2e9410) -- an actor wants to hear of the things that change.
void AEChangedActorManager::Subscribe(AActor *pActor, eScannedActorType ScanType, UBOOL bTestLuminosity)
{
    FNewUserInfo Info;
    Info.User = pActor;
    Info.iScanType = UpdateProcessVars(ScanType);
    Info.bTestLuminosity = bTestLuminosity;
    UnSubscribe(pActor);
    UserList.AddZeroed();
    *(FNewUserInfo *)&UserList.Last() = Info;
    iScanFlags |= UpdateProcessVars(ScanType);
}
