// switch_body.cpp -- replaces a body that a macro holds
#define SWITCH_MIRROR_BODY ;
#include "switch_math.h"

// Names the class.
int BodyClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int BodyNumber(int Value)
{
    return Value * 3;
}
