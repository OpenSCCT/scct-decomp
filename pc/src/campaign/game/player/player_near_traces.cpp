// player_near_traces.cpp -- what stands between two pawns, as AEPlayerController remembers it

#include "../../actor/level_infos.h"
#include "../../math/app_math.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_player_controller.h"

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h
class APlayerNearTraces : public AEPlayerController {
public:
    AActor *FindTraceHit(AActor *From, AActor *To);     // 0x2cf480
};

// APlayerNearTraces::FindTraceHit (0x2cf480) -- what stands between two pawns. Each pair is traced again after a
// random time below a second. The names are invented.
AActor *APlayerNearTraces::FindTraceHit(AActor *From, AActor *To)
{
    AActor *HitTarget = 0;
    INT i;
    for (i = 0; i < NearTraces.Num(); i++) {
        FNearestTrace &Trace = NearTraces(i);
        if (From == Trace.FromNPC && To == Trace.TargetNPC) {
            if (Trace.TimedAccum >= Trace.TimeUntilNextRay) {
                HitTarget = TraceBetweenPawns((APawn *)From, (APawn *)To, bIsPlayer ? 1 : 2);
                Trace.TimedAccum = 0.0f;
                Trace.HitTarget = HitTarget;
            } else {
                HitTarget = Trace.HitTarget;
            }
            break;
        }
    }
    if (i >= NearTraces.Num()) {
        FNearestTrace &Trace = NearTraces(NearTraces.AddZeroed());
        Trace.FromNPC = From;
        Trace.TargetNPC = To;
        Trace.TimedAccum = 0.0f;
        FLOAT Delay = appFrand() * 0.5f;
        Trace.TimeUntilNextRay = Delay + 0.5f;
        HitTarget = Trace.HitTarget = TraceBetweenPawns((APawn *)From, (APawn *)To, bIsPlayer ? 1 : 2);
    }
    return HitTarget;
}
