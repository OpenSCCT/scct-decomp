// asm_copy_user.cpp -- a function that uses the copy of a helper
#include "asm_copy.h"

// Blocked: the list names another file.
int UseCopy(char *Data, int Num)
{
    int Bytes = Num * 4;
    AsmFill(Data, Bytes);
    return Bytes;
}
