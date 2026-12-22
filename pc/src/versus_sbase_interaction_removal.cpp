// versus_sbase_interaction_removal.cpp -- takes an object off a player's list of interactions
#include "versus_sbase_mission_types.h"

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
