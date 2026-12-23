// switch_statement.cpp -- changes a statement of an inline body
#define SWITCH_SUM_OTHER
#include "switch_math.h"

// Names the class.
int StatementClass(const FSwitchVector &A)
{
    return A.IsZero();
}

// Names neither the class nor a function of the header.
int StatementNumber(int Value)
{
    return Value * 3;
}
