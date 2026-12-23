// vector_array_users.cpp -- an ordinary caller of the vector array's destructor
#include "../core/containers.h"

struct FVector;

void DestroyVectorArray(TArray<FVector> *Array) { Array->~TArray(); }
