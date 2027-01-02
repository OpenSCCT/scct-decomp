// goggle_start.cpp -- AEGoggle::PostBeginPlay
// The name is that of the virtual function of AActor.

#include "../../object/checked_cast.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "goggle.h"

// AEGoggle::PostBeginPlay (0x2fe760) -- ties the goggle to the character of its player and starts with no camera chosen.
void AEGoggle::PostBeginPlay()
{
    AActor::PostBeginPlay();
    EPC = Cast<AEPlayerController>(Owner);
    SetBase(EPC->EPawn);
    CurrentMode = 5;
    currentCamera = -1;
}
