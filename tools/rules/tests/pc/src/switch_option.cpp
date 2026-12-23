// switch_option.cpp -- compiled once with the switch on the command line and once without
#include "switch_math.h"

// Names the class.
int OptionClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int OptionNumber(int Value)
{
    return Value * 3;
}
