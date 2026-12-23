// switch_half.cpp -- takes away a function without a class, and a header with one
#define SWITCH_HALF_CALLED
#define SWITCH_NO_TWICE
#include "switch_math.h"

int Twice(int Value);

// Names the first function.
int UsesHalf(int Value)
{
    return Half(Value) + 1;
}

// Names the second one.
int UsesTwice(int Value)
{
    return Twice(Value) + 1;
}

// Names the class alone, whose functions stay as they are.
int UsesNoHalf(const FSwitchVector &A)
{
    return A.IsZero();
}
