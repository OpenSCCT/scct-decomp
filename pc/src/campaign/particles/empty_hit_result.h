// empty_hit_result.h -- a hit result that starts out empty
#ifndef CAMPAIGN_PARTICLES_EMPTY_HIT_RESULT_H
#define CAMPAIGN_PARTICLES_EMPTY_HIT_RESULT_H

#include "../level/check_result.h"

// VIEW: part of FCheckResult, to be joined with ../level/check_result.h. Retail has two
// constructors, this one at 0x44740 and one with a time and a next result at 0x2ec80.
// FAKEMATCH: FCheckResult itself with the constructor that takes nothing. The name is invented.
struct FEmptyCheckResult : public FCheckResult {
    FEmptyCheckResult();                                    // 0x44740
};

#endif // CAMPAIGN_PARTICLES_EMPTY_HIT_RESULT_H
