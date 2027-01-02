// level_rumble.cpp -- AEchelonLevelInfo: the rumble of something big far away
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../core/compiled_out_check.h"
#include "../../engine/game_info_class.h"
#include "echelon_level_info.h"

// AEchelonLevelInfo::DistantRumble: shakes the players near a place. The C++ block of the script class declares it.
void AEchelonLevelInfo::DistantRumble(const FVector Loc, FLOAT MaxDist, FLOAT VibrateStrength, FLOAT ShakeStrength)
{
    if (Game) {
        for (INT i = 0; i < Game->pPlayerList.Num(); i++) {
            APlayerController *Player = (APlayerController *)Game->pPlayerList(i);
            check(Player);
            if (Player && Player->Pawn && Player->Pawn->Health > 0) {
                FVector Delta = Loc - Player->Pawn->Location;
                Delta.Z *= 3.0f;
                FLOAT Dist = Delta.Size();
                if (Dist < MaxDist) {
                    FLOAT Factor = 1.0f - Clamp(Dist / MaxDist, 0.0f, 1.0f);
                    FLOAT Vibrate = Factor * VibrateStrength;
                    if (Vibrate > 0.0f)
                        Player->eventRumbleVibrate(0.1f, Clamp(Vibrate, 0.15f, 1.0f), 0.0f);
                    FLOAT Shake = Factor * ShakeStrength;
                    if (Shake > 0.0f)
                        Player->eventRumbleShake(0.1f, Clamp(Shake, 0.15f, 1.0f), 0.0f);
                }
            }
        }
    }
}
