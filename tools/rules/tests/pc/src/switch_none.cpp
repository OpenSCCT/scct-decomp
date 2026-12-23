// switch_none.cpp -- sets nothing, so nothing is charged
#include "switch_math.h"

// Names the class.
int NoneClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int NoneNumber(int Value)
{
    return Value * 3;
}
