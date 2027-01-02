// ai_controller_restore_path.cpp -- AEAIController goes back to the path that it had before
#include "../../core/array_clear.h"
#include "ai_controller.h"

// AEAIController::execRestorePath (0x2aeac0) -- script native.
void AEAIController::execRestorePath(FFrame &Stack, void *const Result)
{
    P_FINISH;

    GoalNavIndex = BackupGoalNavIndex;
    ClearArray(ForcedPath);
    ForcedPath = BackupPath;
    ClearArray(BackupPath);
    bNeedNewPath = 0;
}
