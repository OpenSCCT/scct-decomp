// switch_follows.cpp -- sets a macro that sets the one the body depends on
#define SWITCH_NO_LENGTH
#include "switch_math.h"

// Names the class.
int FollowsClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int FollowsNumber(int Value)
{
    return Value * 3;
}
