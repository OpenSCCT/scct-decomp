// flare_methods.cpp -- AEFlare: a flare that can be thrown
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../particles/particle_emitter.h"
#include "../pawn/echelon_pawn.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../player/echelon_player_controller.h"
#include "flare.h"

// AEFlare::ValidToActor: the virtual function in slot 180. Whether somebody sees the flare: in the
// hand of the player or where it lies, while it burns or stands in light.
EValidToActorReturn AEFlare::ValidToActor(AActor *actor, INT currentStep, INT *NextStep)
{
    if (Level->bMultiplayerMap)
        return EVAR_False;
    if (actor->CheckVisibilityCone(Location)
            && (IsInState(L"s_Selected")
                && actor->SeePoint(Location, ((AEchelonGameInfo *)Level->Game)->pPlayer->Pawn)
                || !IsInState(L"s_Selected") && actor->SeePoint(Location, this))
            && (FlareEffect && (FlareEffect->Emitters.Num() > 0
                && FlareEffect->Emitters(0)->RespawnDeadParticles
                    || FlareEffect->Emitters.Num() > 1
                        && FlareEffect->Emitters(1)->RespawnDeadParticles)
                || GetPointLuminosity(Location) > 0))
        return EVAR_True;
    return EVAR_False;
}
