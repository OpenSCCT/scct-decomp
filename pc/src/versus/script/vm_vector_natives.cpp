// vm_vector_natives.cpp -- Core.Object vector and quaternion script natives
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/object.h"


struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_STRUCT(Type, Var) Type Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// UObject::execCross_VectorVector
void UObject::execCross_VectorVector(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A ^ B;
}

// UObject::execQuatInvert
void UObject::execQuatInvert(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FQuat, A);
    P_FINISH;
    *(FQuat *)Result = FQuat(-A.X, -A.Y, -A.Z, A.W);
}
