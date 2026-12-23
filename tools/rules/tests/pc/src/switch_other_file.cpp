// switch_other_file.cpp -- gets the switch from another header
#include "switch_set.h"
#include "switch_math.h"

// Names the class.
int OtherFileClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int OtherFileNumber(int Value)
{
    return Value * 3;
}
