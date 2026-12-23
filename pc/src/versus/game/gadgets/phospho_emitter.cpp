// phospho_emitter.cpp -- the phosphorus cloud marks the pawns inside it
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "items_helpers.h"

struct ASBasePawn_eventBeginPhosphoSkin_Parms {
    FLOAT Duration;
};

// BeginPhosphoSkin
inline void ASBasePawn::eventBeginPhosphoSkin(FLOAT Duration)
{
    ASBasePawn_eventBeginPhosphoSkin_Parms Parms;
    Parms.Duration = Duration;
    ProcessEvent(FindFunctionChecked(NAME_BeginPhosphoSkin, 0), &Parms, 0);
}

// ASPhosphoEmitter::AffectPawns: the pawns the cloud reaches leave marked footsteps and glow.
void ASPhosphoEmitter::AffectPawns()
{
    FVector Start = Location;
    Start.Z += 10.0f;
    for (INT i = 0; i < XLevel->Actors.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)XLevel->Actors(i);
        if (Pawn && IsKindOf(Pawn, ASBasePawn::StaticClass())) {
            if ((Pawn->Location - Start).SizeSquared() < RadiusEffect * RadiusEffect) {
                FCheckResult Hit;
                XLevel->SingleLineCheck(Hit, this, Pawn->Location, Start, 0x286, GMath_Zero);
                if (!Hit.Actor || Hit.Actor == Pawn) {
                    Pawn->FootDirtyness = 1.0f;
                    Pawn->DecreaseFootDirtyness = DecreaseFootDirtyness;
                    Pawn->StepColor = FootStepsColor;
                    if (Pawn->PhosphoSkinTime < SkinDuration + GetLevel()->TimeSeconds)
                        Pawn->eventBeginPhosphoSkin(SkinDuration);
                    else
                        Pawn->PhosphoSkinTime = SkinDuration + GetLevel()->TimeSeconds;
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_PhosphoEmitter(ASPhosphoEmitter *Emitter)
{
    Emitter->AffectPawns();
    Emitter->AffectPawns();
}
