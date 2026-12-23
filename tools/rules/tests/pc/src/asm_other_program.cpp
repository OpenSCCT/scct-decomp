// asm_other_program.cpp -- a function of a second program, for which the list has no evidence
#include "asm_helpers.h"

// Blocked for the helper that only the first program proves.
int OtherFill(char *Data, int Num)
{
    AsmFill(Data, Num);
    return Num + 1;
}

// Allowed: the row of this helper has a site in this program as well.
int OtherClock(int Num)
{
    return Num + (int)AsmClock();
}
