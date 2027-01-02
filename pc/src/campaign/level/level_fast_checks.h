// level_fast_checks.h -- a method of ULevel with the signature that its table proves
#ifndef CAMPAIGN_LEVEL_LEVEL_FAST_CHECKS_H
#define CAMPAIGN_LEVEL_LEVEL_FAST_CHECKS_H

#include "level.h"

// VIEW: part of ULevel, to be joined with level.h. The name is that of the function of UModel.
class ULevelFastChecks : public ULevel {
public:
    BYTE FastLineCheck(const FVector &End, const FVector &Start, INT Option);   // slot 49
};

#endif // CAMPAIGN_LEVEL_LEVEL_FAST_CHECKS_H
