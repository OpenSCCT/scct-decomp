// versus_ladder_info_array.cpp -- TArray<FGsLadderInfo>::Remove, out of line for the ladder natives
#include "versus_build.h"
#include "versus_live_service_text.h"

// Object.GsLadderInfo: one row of a ladder; the name comes first.
struct FGsLadderInfo {
    FString Name;
    BYTE    unk_c[0x60];
};

// Scaffolding for the link, not part of the unit.
void Driver_LadderInfos(TArray<FGsLadderInfo> *A, TArray<FGsLadderInfo> *B, INT Index)
{
    A->~TArray();
    B->Remove(Index, 1);
    B->Remove(Index + 1, 2);
    B->Remove(Index, Index);
}
