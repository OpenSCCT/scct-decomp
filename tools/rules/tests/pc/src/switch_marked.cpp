// switch_marked.cpp -- a marked #define is about the whole source, whatever its name says

// FAKEMATCH: the original has no such constant
#define MARKED_BIAS 3

// Uses the constant.
int UsesBias(int Value)
{
    return Value + MARKED_BIAS;
}

// Does not name it.
int UsesNoBias(int Value)
{
    return Value * 2;
}
