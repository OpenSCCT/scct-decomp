// level_fast_checks.cpp -- ULevel: quick questions to the geometry of the level
#include "level_fast_checks.h"
#include "model.h"

// ULevel::FastLineCheck: whether the geometry of the level lets a line pass. The name is that of the function of UModel.
BYTE ULevelFastChecks::FastLineCheck(const FVector &End, const FVector &Start, INT Option)
{
    return Model->FastLineCheck(End, Start);
}
