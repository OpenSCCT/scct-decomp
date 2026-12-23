// sbase_pawn_received_actions.cpp -- actions an SBasePawn receives over the network
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_moves.h"

// ASBasePawn::ExecuteReceivedActions: executes a list of actions and records them as the pawn's
// current ones.
void ASBasePawn::ExecuteReceivedActions(INT *Actions, INT NumActions)
{
    for (INT i = 0; i < NumActions; i++) {
        ExecuteAction(Actions[i]);
        AllActions[i] = Actions[i];
    }
    sAction = Actions[NumActions - 1];
    iNbActionForDistantClient = NumActions;
    iNbAction = NumActions;
}

// ASBasePawn::execNativeExecuteReceivedActionForServer: script native that unpacks two packed
// words into up to six actions and executes them.
void ASBasePawn::execNativeExecuteReceivedActionForServer(FFrame &Stack, void *const Result)
{
    P_GET_INT(Low);
    P_GET_INT(High);
    P_FINISH;

    INT Actions[6];
    BYTE NumActions;
    UnCompressActions(Low, High, Actions[0], Actions[1], Actions[2], Actions[3], Actions[4],
                      Actions[5], NumActions);
    ExecuteReceivedActions(Actions, NumActions);
}

// Scaffolding for the link, not part of the unit.
void Driver_ExecuteReceivedActions(ASBasePawn *A, INT *Actions, INT Count)
{
    A->ExecuteReceivedActions(Actions, Count);
    A->ExecuteReceivedActions(Actions, 2);
}
