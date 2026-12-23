// Versus UObject vector/rotator script natives, RVA 0x46100-0x46450.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_output_device.h"
#include "versus_core_math.h"


class UObject;
struct FFrame;

class FString {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    ~FString();
    FString &operator=(const FString &Other);
    static FString Printf(const TCHAR *Fmt, ...);
};

class UObject {
public:
    void execRotatorToString(FFrame &Stack, void *const Result);
    void execSubtract_PreVector(FFrame &Stack, void *const Result);
    void execMultiply_VectorFloat(FFrame &Stack, void *const Result);
    void execMultiply_FloatVector(FFrame &Stack, void *const Result);
    void execMultiply_VectorVector(FFrame &Stack, void *const Result);
    void execDivide_VectorFloat(FFrame &Stack, void *const Result);
};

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

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

void UObject::execRotatorToString(FFrame &Stack, void *const Result)
{
    P_GET_ROTATOR(R);
    *(FString *)Result = FString::Printf((const TCHAR *)L"%i,%i,%i", R.Pitch & 65535, R.Yaw & 65535, R.Roll & 65535);
}

void UObject::execSubtract_PreVector(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(A);
    P_FINISH;
    *(FVector *)Result = -A;
}

void UObject::execMultiply_VectorFloat(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = A * B;
}

void UObject::execMultiply_FloatVector(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A * B;
}

void UObject::execMultiply_VectorVector(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(A);
    P_GET_VECTOR(B);
    P_FINISH;
    *(FVector *)Result = A * B;
}

void UObject::execDivide_VectorFloat(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = A / B;
}
