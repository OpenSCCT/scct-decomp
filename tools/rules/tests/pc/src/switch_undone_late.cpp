// switch_undone_late.cpp -- undoes the switch when the header has been read
#define SWITCH_IS_ZERO_CALLED
#include "switch_math.h"
#undef SWITCH_IS_ZERO_CALLED

// Names the class.
int UndoneLateClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int UndoneLateNumber(int Value)
{
    return Value * 3;
}
