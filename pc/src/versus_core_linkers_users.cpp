// versus_core_linkers_users.cpp -- an ordinary caller of the integer array's destructor
//
// Linked in as context without /GL: the executable also destroys this array from objects that were
// compiled that way, so the link keeps the ordinary member calling convention.
#include "versus_core_linkers.h"

void UseIntArray(TArray<INT> *Array) { Array->~TArray(); }
