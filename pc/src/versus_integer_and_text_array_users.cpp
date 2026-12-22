// versus_integer_and_text_array_users.cpp -- ordinary callers of two array destructors
//
// Compiled without /GL. Retail destroys arrays of integers and of strings from ordinary code too,
// which leaves the object in ecx for those destructors.
#include "versus_member_array_types.h"

void DestroyIntegers(TArray<INT> *Array) { Array->~TArray(); }
void DestroyStrings(TArray<FString> *Array) { Array->~TArray(); }
