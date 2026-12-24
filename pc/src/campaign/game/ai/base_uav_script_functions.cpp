// base_uav_script_functions.cpp -- the functions of ABaseUAV that scripts call
// Their names, numbers and parameters come from the retail script packages.

#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "base_uav.h"


// ABaseUAV::execDroneFindAttackPoint (0x5a190) -- script native 3050.
void ABaseUAV::execDroneFindAttackPoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR_REF(EnemyLocation);
    P_FINISH;

    *EnemyLocation = AI->EnemyInfo(AI->iEnemy).bEnemyBonesSeen || AI->EnemyInfo(AI->iEnemy).bLineTrace ?
        AI->EnemyInfo(AI->iEnemy).EPawn->Location : AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation;
}
