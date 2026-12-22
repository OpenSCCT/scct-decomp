// versus_sbase_interaction_manager.cpp -- the objects a player can interact with: the list, the
// selected one and the mine the player aims at
#define VERSUS_ROTATOR_VECTOR_CALLED
#include "versus_sbase_defense_layout.h"

// Reads a number passed by reference: the variable the expression addressed, or a temporary when it
// addressed none. A replicated owner is told that the variable may change.
#define P_GET_FLOAT_REF(Var) \
    FLOAT Var##T = 0.0f; \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) \
        GPropObject->NetDirty(GProperty); \
    FLOAT *Var = GPropAddr ? (FLOAT *)GPropAddr : &Var##T

struct ASInteractObject_eventSetFocus_Parms {
    UBOOL Activate;
};

struct ASInteractionManager_eventEv_AddObjetOnClient_Parms {
    ASInteractObject *Obj;
    INT i;
};

inline void ASInteractObject::eventSetFocus(UBOOL Activate)
{
    ASInteractObject_eventSetFocus_Parms Parms;
    Parms.Activate = Activate;
    ProcessEvent(FindFunctionChecked(NAME_SetFocus, 0), &Parms, 0);
}

inline void ASInteractionManager::eventEv_AddObjetOnClient(ASInteractObject *Obj, INT i)
{
    ASInteractionManager_eventEv_AddObjetOnClient_Parms Parms;
    Parms.Obj = Obj;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_Ev_AddObjetOnClient, 0), &Parms, 0);
}

// ASInteractionManager::HasUsableInteractions: whether there is more than one object to choose from
bool ASInteractionManager::HasUsableInteractions()
{
    INT Count = 0;
    for (INT i = 0; i < NbObjects; i++) {
        if (Interactions[i] && Interactions[i]->CanUse((ASPlayerController *)Owner)) {
            Count++;
            if (Count > 1)
                break;
        }
    }
    return Count > 1;
}

// ASInteractionManager::execHasUsableInteractions
void ASInteractionManager::execHasUsableInteractions(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = HasUsableInteractions();
}

// ASInteractionManager::execSelectFirstViewAbleItem
void ASInteractionManager::execSelectFirstViewAbleItem(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = SelectFirstViewAbleItem();
}

// ASInteractionManager::SelectFirstViewAbleItem
UBOOL ASInteractionManager::SelectFirstViewAbleItem()
{
    SelectedInteractions = 0;
    SelectedSubInteractions = 0;
    if (!Interactions[SelectedInteractions]
        || !Interactions[SelectedInteractions]->CanUse((ASPlayerController *)Owner))
        SelectNextItem();
    if (!Interactions[SelectedInteractions]->bHasFocus) {
        Interactions[SelectedInteractions]->bHasFocus = 1;
        Interactions[SelectedInteractions]->eventSetFocus(1);
    }
    return 1;
}

// ASInteractionManager::execSelectNextItem
void ASInteractionManager::execSelectNextItem(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = SelectNextItem();
}

// ASInteractionManager::SelectNextItem
UBOOL ASInteractionManager::SelectNextItem()
{
    INT Tries = 0;
    if (SelectedInteractions >= 0 && Interactions[SelectedInteractions]) {
        Interactions[SelectedInteractions]->eventSetFocus(0);
        Interactions[SelectedInteractions]->bHasFocus = 0;
    }
    while (Tries < NbObjects) {
        Tries++;
        if (SelectedInteractions < NbObjects - 1)
            SelectedInteractions++;
        else
            SelectedInteractions = 0;
        if (Interactions[SelectedInteractions]
            && Interactions[SelectedInteractions]->CanUse((ASPlayerController *)Owner)) {
            Interactions[SelectedInteractions]->eventSetFocus(1);
            Interactions[SelectedInteractions]->bHasFocus = 1;
            return 1;
        }
    }
    return 1;
}

// ASInteractionManager::execSelectPreviousItem
void ASInteractionManager::execSelectPreviousItem(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    INT Tries = 0;
    if (SelectedInteractions >= 0 && Interactions[SelectedInteractions]) {
        Interactions[SelectedInteractions]->eventSetFocus(0);
        Interactions[SelectedInteractions]->bHasFocus = 0;
    }
    while (Tries < NbObjects) {
        Tries++;
        if (SelectedInteractions > 0)
            SelectedInteractions--;
        else
            SelectedInteractions = NbObjects - 1;
        if (Interactions[SelectedInteractions]
            && Interactions[SelectedInteractions]->CanUse((ASPlayerController *)Owner)) {
            Interactions[SelectedInteractions]->eventSetFocus(1);
            Interactions[SelectedInteractions]->bHasFocus = 1;
            break;
        }
    }
    *(UBOOL *)Result = 1;
}

// ASInteractionManager::execCalc: how directly the player's view points at an object, and how far
// away the object is on the ground
void ASInteractionManager::execCalc(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASInteractObject, Obj);
    P_GET_FLOAT_REF(Dot);
    P_GET_FLOAT_REF(Distance);
    P_FINISH;

    APlayerController *Player = (APlayerController *)Owner;
    FVector Direction, ViewLocation;
    ViewLocation = Player->Pawn->Location;
    ViewLocation.Z = Obj->Location.Z;
    Direction = Obj->Location - ViewLocation;
    *Distance = Direction.Size();
    Direction = Direction.SafeNormal();
    const FRotator &ViewRotation = Player->Pawn->Rotation;
    FVector ViewDirection = (GMath.UnitCoords / ViewRotation).XAxis;
    *Dot = ViewDirection | Direction;
}

// ASInteractionManager::execAddObjectAtIndex
void ASInteractionManager::execAddObjectAtIndex(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASInteractObject, Obj);
    P_GET_INT(i);
    P_FINISH;

    AddObjectAtIndex(Obj, i);
}

// ASInteractionManager::AddObjectAtIndex: the objects from i on move up by one
void ASInteractionManager::AddObjectAtIndex(ASInteractObject *Object, INT i)
{
    if (i == 14)
        return;
    for (INT j = NbObjects == 15 ? 12 : NbObjects - 1; j >= i; j--)
        Interactions[j + 1] = Interactions[j];
    NbObjects = Clamp(NbObjects + 1, 0, 15);
    Interactions[i] = Object;
}

// ASInteractionManager::execAddInteractionObj
void ASInteractionManager::execAddInteractionObj(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASInteractObject, Obj);
    P_FINISH;

    AddInteractionObj(Obj);
}

// ASInteractionManager::AddInteractionObj: puts an object into the list by its priority
void ASInteractionManager::AddInteractionObj(ASInteractObject *Object)
{
    APlayerController *Player = (APlayerController *)Owner;
    UViewport *Viewport = Cast<UViewport>((UObject *)Player->Player);
    UBOOL bLocal = Role == ROLE_AutonomousProxy || Viewport || Level->NetMode == NM_Standalone;
    for (INT i = 0; i < NbObjects; i++) {
        if (i >= 10 || Object == Interactions[i])
            return;
        if (Object->iPriority < Interactions[i]->iPriority) {
            AddObjectAtIndex(Object, i);
            if (!bLocal)
                eventEv_AddObjetOnClient(Object, i);
            SelectFirstViewAbleItem();
            return;
        }
    }
}

// ASInteractionManager::execRemoveObject
void ASInteractionManager::execRemoveObject(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASInteractObject, Obj);
    P_FINISH;

    RemoveObject(Obj);
}

// ASInteractionManager::RemoveObject: the objects behind it move down by one
void ASInteractionManager::RemoveObject(ASInteractObject *Object)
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

// ASInteractionManager::Tick
UBOOL ASInteractionManager::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (Owner) {
        UViewport *Viewport = Cast<UViewport>((UObject *)((APlayerController *)Owner)->Player);
        if (Role == ROLE_AutonomousProxy || Viewport || Level->NetMode == NM_Standalone)
            MarkAimedMine();
    }
    return 1;
}

// ASInteractionManager::MarkAimedMine: of the proximity mines in the list only the one nearest to
// the player's line of sight can be used
void ASInteractionManager::MarkAimedMine()
{
    INT Best = -1;
    if (!Owner || !((APlayerController *)Owner)->Pawn)
        return;
    ASBasePawn *Pawn = (ASBasePawn *)((APlayerController *)Owner)->Pawn;
    FVector Eye = Pawn->Location + Pawn->EyeHeight * *GMath_UnitZ + Pawn->WalkBob;
    FVector ViewDirection = (GMath.UnitCoords / Owner->Rotation).XAxis;
    if (Pawn->SPawnType != SPAWNDEFENSE)
        ViewDirection = ((APlayerController *)Owner)->Pawn->Rotation.Vector();
    for (INT i = 0; i < NbObjects; i++) {
        if (Interactions[i] && IsKindOf(Interactions[i], ASMineProxInteraction::StaticClass())) {
            if (Best == -1)
                Best = i;
            Interactions[i]->bUsable = 1;
            if (Interactions[i]->CanUse((ASPlayerController *)Owner)
                && (ViewDirection | (Interactions[i]->Location - Eye).SafeNormalInPlace())
                    > (ViewDirection | (Interactions[Best]->Location - Eye).SafeNormalInPlace()))
                Best = i;
            Interactions[i]->bUsable = 0;
        }
    }
    if (Best >= 0 && Best < NbObjects)
        Interactions[Best]->bUsable = 1;
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
typedef bool (ASInteractionManager::*UsableTest)();
void RegisterTest(UsableTest Test);     // the heads-up display calls it from outside
UBOOL Driver_InteractionManager(ASInteractionManager *Manager)
{
    RegisterNative((Native)&ASInteractionManager::execHasUsableInteractions);
    RegisterNative((Native)&ASInteractionManager::execSelectFirstViewAbleItem);
    RegisterNative((Native)&ASInteractionManager::execSelectNextItem);
    RegisterNative((Native)&ASInteractionManager::execSelectPreviousItem);
    RegisterNative((Native)&ASInteractionManager::execCalc);
    RegisterNative((Native)&ASInteractionManager::execAddObjectAtIndex);
    RegisterNative((Native)&ASInteractionManager::execAddInteractionObj);
    RegisterNative((Native)&ASInteractionManager::execRemoveObject);
    RegisterTest(&ASInteractionManager::HasUsableInteractions);
    return Manager->ASInteractionManager::Tick(0.0f, LEVELTICK_All);
}
