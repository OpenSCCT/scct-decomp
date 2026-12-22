// versus_sticky_cam_emitter.cpp -- the gas a sticky camera lets out and the pawns it reaches
#include "versus_sbase_launchers_layout.h"

enum { TRACE_Gas = 0x286 };        // the flags of the trace, name invented

UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName);

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    return Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction) ? (UFunction *)Found
                                                                             : 0;
}

// FAKEMATCH: the original is UObject::FindFunctionChecked (0x16830), which the link expands
// only where the event is sent from the inner loop
__forceinline UFunction *FindFunctionHere(UObject *Object, FName InName, INT Global)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(Object->FindInStateOrClass(InName, Global));
}

struct ASPlayerController_eventGoInSmoke_Parms {
    FLOAT _fTimeCough;
    FLOAT _fTimeStandUp;
    FLOAT _fTimeMoveHud;
    FLOAT _brouillagevue;
};

// ASPlayerController::eventGoInSmoke, inline as every script event
inline void ASPlayerController::eventGoInSmoke(FLOAT _fTimeCough, FLOAT _fTimeStandUp,
                                               FLOAT _fTimeMoveHud, FLOAT _brouillagevue)
{
    ASPlayerController_eventGoInSmoke_Parms Parms;
    Parms._fTimeCough = _fTimeCough;
    Parms._fTimeStandUp = _fTimeStandUp;
    Parms._fTimeMoveHud = _fTimeMoveHud;
    Parms._brouillagevue = _brouillagevue;
    ProcessEvent(FindFunctionChecked(NAME_GoInSmoke, 0), &Parms, 0);
}

// FAKEMATCH: the original is ASPlayerController::eventGoInSmoke, see FindFunctionHere
__forceinline void SendGoInSmoke(ASPlayerController *Player, FLOAT _fTimeCough, FLOAT _fTimeStandUp,
                          FLOAT _fTimeMoveHud, FLOAT _brouillagevue)
{
    ASPlayerController_eventGoInSmoke_Parms Parms;
    Parms._fTimeCough = _fTimeCough;
    Parms._fTimeStandUp = _fTimeStandUp;
    Parms._fTimeMoveHud = _fTimeMoveHud;
    Parms._brouillagevue = _brouillagevue;
    Player->ProcessEvent(FindFunctionHere(Player, NAME_GoInSmoke, 0), &Parms, 0);
}

// ASStickyCamEmitter, the slot after AEmitter's own: finds the middle of the gas. Name invented.
void ASStickyCamEmitter::VirtualSlot53()
{
    FCoords View = GMath.UnitCoords / Rotation;
    RefLocation = Location + View.XAxis * 192.0f;
}

// ASStickyCamEmitter::Tick
UBOOL ASStickyCamEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEmitter::Tick(DeltaTime, TickType))
        return 0;
    AffectPawns();
    return 1;
}

// Tells the players in the gas and those that enter it. Name invented.
void ASStickyCamEmitter::AffectPawns()
{
    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        APawn *Other = (APawn *)GetLevel()->DynamicActors(i);
        if (!Other)
            continue;

        UBOOL bAlreadyIn = 0;
        for (INT j = 0; j < iNbPawnsGazes; j++) {
            if (PawnsGazes[j] == Other) {
                if (Other->Controller)
                    SendGoInSmoke((ASPlayerController *)Other->Controller, TimeBaseToCought,
                                  TimeBaseToFaint, TimeBaseToJamming, ForceBaseToJamming);
                bAlreadyIn = 1;
                break;
            }
        }
        if (bAlreadyIn)
            continue;

        ASPlayerController *Player = (ASPlayerController *)Other->Controller;
        if (Player && Player->SBPawn && !Player->SBPawn->bStickyShocking
            && !Player->SBPawn->bLyingOnGround && !Player->SBPawn->bGasMask
            && Level->TimeSeconds - Player->fLastTimeWakeUp > 2.0
            && (Other->Location - RefLocation).SizeSquared() < 16384.0f) {
            FCheckResult Hit;
            GetLevel()->SingleLineCheck(Hit, this, Other->Location, Location, TRACE_Gas,
                                        GMath_Zero);
            if (!Hit.Actor || Hit.Actor == Other) {
                ((ASPlayerController *)Other->Controller)->eventGoInSmoke(
                    TimeBaseToCought, TimeBaseToFaint, TimeBaseToJamming, ForceBaseToJamming);
                PawnsGazes[iNbPawnsGazes] = Other;
                iNbPawnsGazes++;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StickyCamEmitter()
{
    Escape(&GMath);
    ASStickyCamEmitter *Emitter = new ASStickyCamEmitter;
    Escape(Emitter);
}
