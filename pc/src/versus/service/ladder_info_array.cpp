// ladder_info_array.cpp -- TArray<FGsLadderInfo>::Remove, out of line for the ladder natives
#include "../build.h"
#include "live_service_text.h"

#include "ladder_info.h"

// Scaffolding for the link, not part of the unit.
void Driver_LadderInfos(TArray<FGsLadderInfo> *A, TArray<FGsLadderInfo> *B, INT Index)
{
    A->~TArray();
    B->Remove(Index, 1);
    B->Remove(Index + 1, 2);
    B->Remove(Index, Index);
}
