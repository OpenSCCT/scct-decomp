// engine_events.cpp -- how C++ calls the script events of the Engine, GUI and IpDrv classes
//
// Each function copies its arguments into the parameter block of a script function, looks the
// function up by its name and runs it.
#include "../actor/actor.h"
#include "../actor/controller.h"
#include "../actor/placed_actors.h"
#include "../gui/gui_core.h"
#include "../gui/gui_controls.h"
#include "../ipdrv/internet_links.h"

// AActor::eventRenderTexture
void AActor::eventRenderTexture(UScriptedTexture *Tex)
{
    struct FParms {
        UScriptedTexture *Tex;
    } Parms;
    Parms.Tex = Tex;
    ProcessEvent(FindFunctionChecked(NAME_RenderTexture, 0), &Parms, 0);
}

// AController::eventMonitoredPawnAlert
void AController::eventMonitoredPawnAlert()
{
    ProcessEvent(FindFunctionChecked(NAME_MonitoredPawnAlert, 0), 0, 0);
}

// ALineOfSightTrigger::eventPlayerSeesMe
void ALineOfSightTrigger::eventPlayerSeesMe(APlayerController *P)
{
    struct FParms {
        APlayerController *P;
    } Parms;
    Parms.P = P;
    ProcessEvent(FindFunctionChecked(NAME_PlayerSeesMe, 0), &Parms, 0);
}

// UGUIScrollBarBase::eventAlignThumb
void UGUIScrollBarBase::eventAlignThumb()
{
    ProcessEvent(FindFunctionChecked(NAME_AlignThumb, 0), 0, 0);
}

// UGUIController::eventMoveFocused
void UGUIController::eventMoveFocused(UGUIComponent *Ctrl, INT bmLeft, INT bmTop, INT bmWidth,
    INT bmHeight, FLOAT ClipX, FLOAT ClipY)
{
    struct FParms {
        UGUIComponent *Ctrl;
        INT bmLeft;
        INT bmTop;
        INT bmWidth;
        INT bmHeight;
        FLOAT ClipX;
        FLOAT ClipY;
    } Parms;
    Parms.Ctrl = Ctrl;
    Parms.bmLeft = bmLeft;
    Parms.bmTop = bmTop;
    Parms.bmWidth = bmWidth;
    Parms.bmHeight = bmHeight;
    Parms.ClipX = ClipX;
    Parms.ClipY = ClipY;
    ProcessEvent(FindFunctionChecked(NAME_MoveFocused, 0), &Parms, 0);
}

// AInternetLink::eventResolved
void AInternetLink::eventResolved(FIpAddr Addr)
{
    struct FParms {
        FIpAddr Addr;
    } Parms;
    Parms.Addr = Addr;
    ProcessEvent(FindFunctionChecked(NAME_Resolved, 0), &Parms, 0);
}

// ATcpLink::eventClosed
void ATcpLink::eventClosed()
{
    ProcessEvent(FindFunctionChecked(NAME_Closed, 0), 0, 0);
}

// ATcpLink::eventAccepted
void ATcpLink::eventAccepted()
{
    ProcessEvent(FindFunctionChecked(NAME_Accepted, 0), 0, 0);
}

// AActor::eventTakeDamage
void AActor::eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
    FVector Momentum, BYTE DamageType, INT PillTag)
{
    struct FParms {
        INT Damage;
        APawn *EventInstigator;
        FVector HitLocation;
        FVector Momentum;
        BYTE DamageType;
        INT PillTag;
    } Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_TakeDamage, 0), &Parms, 0);
}

// AController::eventPawnTakeDamage
void AController::eventPawnTakeDamage(INT Damage, APawn *instigatedBy, FVector HitLocation,
    FVector Momentum, BYTE DamageType, INT PillTag, INT PercentDamageRefillable)
{
    struct FParms {
        INT Damage;
        APawn *instigatedBy;
        FVector HitLocation;
        FVector Momentum;
        BYTE DamageType;
        INT PillTag;
        INT PercentDamageRefillable;
    } Parms;
    Parms.Damage = Damage;
    Parms.instigatedBy = instigatedBy;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}

// AActor::eventUntriggerEvent
void AActor::eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    struct FParms {
        FName EventName;
        AActor *Other;
        APawn *EventInstigator;
    } Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}

// AActor::eventTriggerEvent
void AActor::eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    struct FParms {
        FName EventName;
        AActor *Other;
        APawn *EventInstigator;
    } Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}

// AActor::eventChangeState
void AActor::eventChangeState(FName nomdustate, FName nomduLabel,
    UBOOL bDontSaveCurrentState)
{
    struct FParms {
        FName nomdustate;
        FName nomduLabel;
        UBOOL bDontSaveCurrentState;
    } Parms;
    Parms.nomdustate = nomdustate;
    Parms.nomduLabel = nomduLabel;
    Parms.bDontSaveCurrentState = bDontSaveCurrentState;
    ProcessEvent(FindFunctionChecked(NAME_ChangeState, 0), &Parms, 0);
}

// ASImpactManager::eventAddImpact
void ASImpactManager::eventAddImpact(UClass *Type, FVector Loc, FRotator Rot)
{
    struct FParms {
        UClass *Type;
        FVector Loc;
        FRotator Rot;
    } Parms;
    Parms.Type = Type;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    ProcessEvent(FindFunctionChecked(NAME_AddImpact, 0), &Parms, 0);
}

// APlayerController::eventServerChangeVoiceChatter
void APlayerController::eventServerChangeVoiceChatter(APlayerController *Player, UBOOL Add)
{
    struct FParms {
        APlayerController *Player;
        UBOOL Add;
    } Parms;
    Parms.Player = Player;
    Parms.Add = Add;
    ProcessEvent(FindFunctionChecked(NAME_ServerChangeVoiceChatter, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the units: this caller stands for those of the program,
// so that the link gives each event its register convention.
INT CallEngineEvents(UObject *Object, INT Event, UScriptedTexture *ScriptedTexture1,
    APlayerController *PlayerController1, UGUIComponent *GUIComponent1, INT Int1, INT Int2,
    INT Int3, INT Int4, FLOAT Float1, FLOAT Float2, FIpAddr Address1, APawn *Pawn1,
    FVector Vector1, FVector Vector2, BYTE Byte1, FName Name1, FName Name2, AActor *Actor1,
    UBOOL bFlag1, UClass *Class1, FRotator Rotator1)
{
    switch (Event) {
    case 0:
        static_cast<AActor *>(Object)->eventRenderTexture(ScriptedTexture1);
        break;
    case 1:
        static_cast<AController *>(Object)->eventMonitoredPawnAlert();
        break;
    case 2:
        static_cast<ALineOfSightTrigger *>(Object)->eventPlayerSeesMe(PlayerController1);
        break;
    case 3:
        static_cast<UGUIScrollBarBase *>(Object)->eventAlignThumb();
        break;
    case 4:
        static_cast<UGUIController *>(Object)->eventMoveFocused(GUIComponent1, Int1, Int2,
            Int3, Int4, Float1, Float2);
        break;
    case 5:
        static_cast<AInternetLink *>(Object)->eventResolved(Address1);
        break;
    case 6:
        static_cast<ATcpLink *>(Object)->eventClosed();
        break;
    case 7:
        static_cast<ATcpLink *>(Object)->eventAccepted();
        break;
    case 8:
        static_cast<AActor *>(Object)->eventTakeDamage(Int1, Pawn1, Vector1, Vector2,
            Byte1, Int2);
        break;
    case 9:
        static_cast<AController *>(Object)->eventPawnTakeDamage(Int1, Pawn1, Vector1,
            Vector2, Byte1, Int2, Int3);
        break;
    case 10:
        static_cast<AActor *>(Object)->eventUntriggerEvent(Name1, Actor1, Pawn1);
        break;
    case 11:
        static_cast<AActor *>(Object)->eventTriggerEvent(Name1, Actor1, Pawn1);
        break;
    case 12:
        static_cast<AActor *>(Object)->eventChangeState(Name1, Name2, bFlag1);
        break;
    case 13:
        static_cast<ASImpactManager *>(Object)->eventAddImpact(Class1, Vector1, Rotator1);
        break;
    case 14:
        static_cast<APlayerController *>(
            Object)->eventServerChangeVoiceChatter(PlayerController1, bFlag1);
        break;
    }
    return 0;
}
