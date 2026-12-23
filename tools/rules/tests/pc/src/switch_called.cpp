// switch_called.cpp -- takes one inline body out of the header
#define SWITCH_IS_ZERO_CALLED
#include "switch_math.h"

// Names the class.
int CalledClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int CalledNumber(int Value)
{
    return Value * 3;
}
