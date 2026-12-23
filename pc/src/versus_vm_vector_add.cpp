// versus_vm_vector_add.cpp -- Core.Object vector addition script native
#include "versus_build.h"
#include "versus_core_math.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"

// UObject::execAdd_VectorVector (Core.Object.Add_VectorVector). UObject's declaration does not
// list this native yet, so it is written as a free function taking the receiver in ECX.
void __fastcall execAdd_VectorVector(UObject *This, void *UnusedEdx, FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A + B;
}
