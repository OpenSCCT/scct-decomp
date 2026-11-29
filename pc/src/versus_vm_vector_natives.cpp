// versus_vm_vector_natives.cpp -- Core.Object vector and quaternion script natives
typedef int INT;
typedef unsigned char BYTE;
typedef float FLOAT;
typedef unsigned short TCHAR;

class UObject;
struct FFrame;

struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
};

struct FQuat {
    FLOAT X, Y, Z, W;
    FQuat() {}
    FQuat(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, INT Event) = 0;
};

class UObject {
public:
    void execCross_VectorVector(FFrame &Stack, void *const Result);
    void execQuatInvert(FFrame &Stack, void *const Result);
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
