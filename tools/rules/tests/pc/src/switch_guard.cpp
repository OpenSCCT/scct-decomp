// switch_guard.cpp -- sets the guard of a header, which empties it for this source
#define SWITCH_TWICE_H
#include "switch_math.h"

int Twice(int Value);

// Names the function the header would hold.
int GuardTwice(int Value)
{
    return Twice(Value) + 2;
}

// Names nothing of it.
int GuardClass(const FSwitchVector &A)
{
    return A.IsZero();
}
