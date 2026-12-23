// integer_and_text_array_users.cpp -- ordinary callers of two array destructors
#include "member_array_types.h"

void DestroyIntegers(TArray<INT> *Array) { Array->~TArray(); }
void DestroyStrings(TArray<FString> *Array) { Array->~TArray(); }
