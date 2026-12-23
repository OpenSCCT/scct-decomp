// switch_undone.cpp -- undoes the switch before the header is read: no effect
#define SWITCH_IS_ZERO_CALLED
#undef SWITCH_IS_ZERO_CALLED
#include "switch_math.h"

// Names the class.
int UndoneClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int UndoneNumber(int Value)
{
    return Value * 3;
}
