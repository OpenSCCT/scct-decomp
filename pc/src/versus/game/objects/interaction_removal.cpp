// interaction_removal.cpp -- takes an object off a player's list of interactions

#include "../mission/mission_types.h"
#include "interaction_event_parms.h"

struct ASInteractionManager_eventEv_RemoveInteractionObjOnClient_Parms {
    ASInteractObject *Object;
};

inline void ASInteractionManager::eventEv_RemoveInteractionObjOnClient(ASInteractObject *Object)
{
    ASInteractionManager_eventEv_RemoveInteractionObjOnClient_Parms Parms;
    Parms.Object = Object;
    ProcessEvent(FindFunctionChecked(NAME_Ev_RemoveInteractionObjOnClient, 0), &Parms, 0);
}

// ASInteractionManager::execRemoveInteractionObj: a full list has room again, so the objects the
// pawn still touches are offered to it.
void ASInteractionManager::execRemoveInteractionObj(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASInteractObject, Object);
    P_FINISH;

    RemoveObject(Object);
    eventEv_RemoveInteractionObjOnClient(Object);
    if (Role == ROLE_Authority && NbObjects == 14) {
        APawn *Pawn = ((AController *)Owner)->Pawn;
        for (INT i = 0; i < Pawn->Touching.Num(); i++) {
            ASInteractObject *Touched = (ASInteractObject *)Pawn->Touching(i);
            if (Touched && IsKindOf(Touched, ASInteractObject::StaticClass()) && Touched != Object) {
                if ((Touched->UsableBy == 2 && Pawn->IsA(ASPAWNDEFENSE::StaticClass()))
                    || (Touched->UsableBy == 3 && Pawn->IsA(ASPawnAttaque::StaticClass()))
                    || Touched->UsableBy == 1) {
                    AddInteractionObj(Touched);
                    if (NbObjects == 15)
                        break;
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_RemoveInteractionObj()
{
    RegisterNative((Native)&ASInteractionManager::execRemoveInteractionObj);
}

// The link reads the functions below as context. Other sources record them.

class UViewport : public UObject {
public:
    static UClass PrivateStaticClass;
};

struct ASInteractionManager_eventEv_AddObjetOnClient_Parms {
    ASInteractObject *Obj;
    INT i;
};

inline void eventSetFocus(ASInteractObject *Object, UBOOL Focus)
{
    ASInteractObject_eventSetFocus_Parms Parms;
    Parms.Activate = Focus;
    Object->ProcessEvent(Object->FindFunctionChecked(NAME_SetFocus, 0), &Parms, 0);
}

inline void eventEv_AddObjetOnClient(ASInteractionManager *Manager, ASInteractObject *Obj, INT i)
{
    ASInteractionManager_eventEv_AddObjetOnClient_Parms Parms;
    Parms.Obj = Obj;
    Parms.i = i;
    Manager->ProcessEvent(Manager->FindFunctionChecked(NAME_Ev_AddObjetOnClient, 0), &Parms, 0);
}

// ASInteractionManager::SelectNextItem
__declspec(noinline) UBOOL SelectNextItem(ASInteractionManager *Manager)
{
    INT Tries = 0;
    if (Manager->SelectedInteractions >= 0 && Manager->Interactions[Manager->SelectedInteractions]) {
        eventSetFocus(Manager->Interactions[Manager->SelectedInteractions], 0);
        Manager->Interactions[Manager->SelectedInteractions]->bHasFocus = 0;
    }
    while (Tries < Manager->NbObjects) {
        Tries++;
        if (Manager->SelectedInteractions < Manager->NbObjects - 1)
            Manager->SelectedInteractions++;
        else
            Manager->SelectedInteractions = 0;
        ASInteractObject *Object = Manager->Interactions[Manager->SelectedInteractions];
        if (Object && Object->CanUse((ASPlayerController *)Manager->Owner)) {
            eventSetFocus(Manager->Interactions[Manager->SelectedInteractions], 1);
            Manager->Interactions[Manager->SelectedInteractions]->bHasFocus = 1;
            return 1;
        }
    }
    return 1;
}

// ASInteractionManager::SelectFirstViewAbleItem
__declspec(noinline) UBOOL SelectFirstViewAbleItem(ASInteractionManager *Manager)
{
    Manager->SelectedInteractions = 0;
    Manager->SelectedSubInteractions = 0;
    if (!Manager->Interactions[0]
        || !Manager->Interactions[0]->CanUse((ASPlayerController *)Manager->Owner))
        SelectNextItem(Manager);
    if (!Manager->Interactions[Manager->SelectedInteractions]->bHasFocus) {
        Manager->Interactions[Manager->SelectedInteractions]->bHasFocus = 1;
        eventSetFocus(Manager->Interactions[Manager->SelectedInteractions], 1);
    }
    return 1;
}

// ASInteractionManager::AddObjectAtIndex
__declspec(noinline) void AddObjectAtIndex(ASInteractionManager *Manager, ASInteractObject *Object,
                                           INT i)
{
    if (i == 14)
        return;
    for (INT j = Manager->NbObjects == 15 ? 12 : Manager->NbObjects - 1; j >= i; j--)
        Manager->Interactions[j + 1] = Manager->Interactions[j];
    Manager->NbObjects = Min(Max(Manager->NbObjects + 1, 0), 15);
    Manager->Interactions[i] = Object;
}

// ASInteractionManager::RemoveObject
__declspec(noinline) void ASInteractionManager::RemoveObject(ASInteractObject *Object)
{
    for (INT i = 0; i < NbObjects; i++) {
        if (Interactions[i] == Object) {
            INT j;
            for (j = i; j < NbObjects - 1; j++)
                Interactions[j] = Interactions[j + 1];
            Interactions[j] = 0;
            if (SelectedInteractions >= i) {
                SelectedInteractions--;
                if (SelectedInteractions < 0)
                    SelectedInteractions = 0;
            }
            NbObjects--;
            return;
        }
    }
}

// ASInteractionManager::AddInteractionObj
__declspec(noinline) void ASInteractionManager::AddInteractionObj(ASInteractObject *Object)
{
    UViewport *Viewport = Cast<UViewport>((UObject *)((APlayerController *)Owner)->Player);
    UBOOL bLocal = Role == ROLE_AutonomousProxy || Viewport || Level->NetMode == 0;
    for (INT i = 0; i < NbObjects; i++) {
        if (i >= 10 || Interactions[i] == Object)
            return;
        if (Object->iPriority < Interactions[i]->iPriority) {
            AddObjectAtIndex(this, Object, i);
            if (!bLocal)
                eventEv_AddObjetOnClient(this, Object, i);
            SelectFirstViewAbleItem(this);
            return;
        }
    }
}

// UObject::IsA
UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// Its address is taken, as in the program, so that it keeps the ordinary convention.
typedef UBOOL (UObject::*ClassTest)(UClass *SomeBase) const;
void RegisterTest(ClassTest Test);
void Driver_IsA()
{
    RegisterTest(&UObject::IsA);
}
