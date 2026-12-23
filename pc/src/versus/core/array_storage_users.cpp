// array_storage_users.cpp -- ordinary callers of the array destructors, as context
//
// Compiled without /GL. The executable calls these destructors from ordinary objects too, which
// leaves the array in ecx where the exception clean-up of the /GL functions passes it.
#include "containers.h"

struct FVector;
class FName;

void DestroyStorage(FArray *Array) { Array->~FArray(); }
void DestroyVectors(TArray<FVector> *Array) { Array->~TArray(); }
void DestroyNames(TArray<FName> *Array) { Array->~TArray(); }
void DestroyStrings(TArray<FString> *Array) { Array->~TArray(); }
