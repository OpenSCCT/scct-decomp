// versus_sbase_sprinkler_tick.cpp -- tells the pawns under a sprinkler that they stand in its rain
#include "versus_sbase_defense_layout.h"

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

extern UBOOL GSprinklerRaining;    // set while pawns may have a rain volume (name invented)

// ASSprinkler::Tick
UBOOL ASSprinkler::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (WaterEmitter) {
        GSprinklerRaining = 1;
        for (INT i = 0; i < XLevel->Pawns.Num(); i++) {
            ASBasePawn *Pawn = (ASBasePawn *)XLevel->Pawns(i);
            if (!Pawn)
                continue;
            FLOAT DX = Pawn->Location.X - Location.X;
            FLOAT DY = Pawn->Location.Y - Location.Y;
            if (DX * DX + DY * DY < WetVolumeRadius * WetVolumeRadius
                && abs((INT)(Pawn->Location.Z - Location.Z - WetVolumeZOffset)) < WetVolumeHeight)
                Pawn->CurrentRainVolume = this;
            else if (Pawn->CurrentRainVolume == this)
                Pawn->CurrentRainVolume = 0;
        }
    } else if (GSprinklerRaining) {
        for (INT i = 0; i < XLevel->Pawns.Num(); i++) {
            ASBasePawn *Pawn = (ASBasePawn *)XLevel->Pawns(i);
            if (Pawn && Pawn->CurrentRainVolume == this)
                Pawn->CurrentRainVolume = 0;
        }
        GSprinklerRaining = 0;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_Tick(ASSprinkler *Sprinkler)
{
    return Sprinkler->ASSprinkler::Tick(0.0f, LEVELTICK_All);
}
