// switch_copy.cpp -- declares the constructor the compiler would write
#define SWITCH_COPY_CALLED
#include "switch_math.h"

// Names the class.
int CopyClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int CopyNumber(int Value)
{
    return Value * 3;
}
