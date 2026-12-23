// switch_marked_header.cpp -- uses a header with a marked #define
#include "switch_marked.h"

// Uses the constant.
int UsesHeaderBias(int Value)
{
    return Value + HEADER_BIAS;
}

// Does not name it.
int UsesNoHeaderBias(int Value)
{
    return Value * 2;
}
