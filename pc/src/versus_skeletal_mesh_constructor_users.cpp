// versus_skeletal_mesh_constructor_users.cpp -- an ordinary caller of a vector array's destructor
//
// Compiled without /GL. Retail destroys these arrays from ordinary code too, which leaves the
// object in ecx for that destructor.
#include "versus_primitive_construction.h"

void DestroyVectors(TArray<FVector> *Vectors) { Vectors->~TArray(); }
