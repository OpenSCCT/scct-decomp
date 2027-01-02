// out_of_line_views.h -- functions of the pawn's classes that retail calls and that the shared headers have in line
#ifndef CAMPAIGN_GAME_PAWN_OUT_OF_LINE_VIEWS_H
#define CAMPAIGN_GAME_PAWN_OUT_OF_LINE_VIEWS_H

#include "../../math/core_math.h"

class APawn;
class UClass;
class UObject;
class USound;

// VIEW: part of object/class.h, which would also bring the inline body of IsA. Retail calls IsA in some files.
template<class T> T *Cast(UObject *Src);

// VIEW: events of AEPawn and APawn, to be joined with echelon_pawn.h.
class AEPawnEvents {
public:
    UBOOL eventCanSplash();                                                     // 0x27db80
    FVector eventGetSplashPos();                                                // 0x282000
    void eventGenerateAINoise(USound *Snd, BYTE Action, BYTE Surface, FLOAT Speed);              // 0x27dac0
    void eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation, FVector HitNormal, FVector Momentum,
                         BYTE DamageType, INT PillTag);                         // 0x27b2a0
};

// VIEW: part of AEFlashLight, to be joined with objects/flash_light.h.
class AEFlashLightClass {
public:
    static UClass *StaticClass();                                               // 0x2060
};

#endif // CAMPAIGN_GAME_PAWN_OUT_OF_LINE_VIEWS_H
