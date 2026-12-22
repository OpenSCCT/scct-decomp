// versus_member_array_users.cpp -- ordinary callers of four array destructors
//
// The executable also destroys these arrays from objects that were compiled without /GL, so
// the link keeps the ordinary member calling convention for their destructors.
#include "versus_member_array_types.h"

void UseVectorArray(TArray<FVector> *Array) { Array->~TArray(); }
void UseNameArray(TArray<FName> *Array) { Array->~TArray(); }
void UseWordArray(TArray<_WORD> *Array) { Array->~TArray(); }
void UseByteArray(TArray<BYTE> *Array) { Array->~TArray(); }
