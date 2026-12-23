// switch_dropped.cpp -- drops what another header set: the source decides, by #undef
#include "switch_set.h"
#undef SWITCH_IS_ZERO_CALLED
#include "switch_math.h"

// Names the class.
int DroppedClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int DroppedNumber(int Value)
{
    return Value * 3;
}
