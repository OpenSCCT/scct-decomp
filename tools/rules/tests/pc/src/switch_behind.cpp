// switch_behind.cpp -- sets the switch behind the header: no effect
#include "switch_math.h"
#define SWITCH_IS_ZERO_CALLED

// Names the class.
int BehindClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int BehindNumber(int Value)
{
    return Value * 3;
}
