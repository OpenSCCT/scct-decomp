// array_storage_users.cpp -- ordinary callers of the array destructors, as context
#include "containers.h"

struct FVector;
class FName;

void DestroyStorage(FArray *Array) { Array->~FArray(); }
void DestroyVectors(TArray<FVector> *Array) { Array->~TArray(); }
void DestroyNames(TArray<FName> *Array) { Array->~TArray(); }
void DestroyStrings(TArray<FString> *Array) { Array->~TArray(); }
