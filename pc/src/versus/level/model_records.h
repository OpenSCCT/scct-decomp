// model_records.h -- small records of the arrays that a level model saves (Versus)
#ifndef VERSUS_LEVEL_MODEL_RECORDS_H
#define VERSUS_LEVEL_MODEL_RECORDS_H

#include "../core/integer_types.h"

// The names follow the addresses of the functions that save them; the original names are not known.

struct FUnnamedBulk_c3280 {
    INT Value;
};

// Two numbers saved as compact indices (0x10a1b0).
struct FUnnamedPair_10a1b0 {
    _WORD A;
    SWORD B;
};

#endif
