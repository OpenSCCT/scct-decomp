// versus_core_vector_scale.cpp -- UObject vector *= float script native (Core)
typedef unsigned char BYTE;
typedef int INT;
typedef float FLOAT;
#define RESULT_DECL void *const Result

class UObject;
class UProperty;
struct FFrame;

struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
};

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];
extern BYTE *GPropAddr;
extern UObject *GPropObject;
extern UProperty *GProperty;

class UObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03(); virtual void VirtualSlot04(); virtual void VirtualSlot05();
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void NetDirty(UProperty *Property);     // +0x54

    void execMultiplyEqual_VectorFloat(FFrame &Stack, RESULT_DECL);
};

struct FFrame {
    void *VfTable;
    void *Node;                 // +0x04
    UObject *Object;            // +0x08
    BYTE *Code;                 // +0x0c

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR_REF(Var) \
    FVector Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FVector *Var = GPropAddr ? (FVector *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// UObject::execMultiplyEqual_VectorFloat
void UObject::execMultiplyEqual_VectorFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FVector *)Result = (*A *= B);
}

// Scaffolding for the link, not part of the unit.
// The natives are reached through GNatives, so their addresses escape.
void Escape(void *);
void Driver_46910(Native *Out)
{
    *Out = &UObject::execMultiplyEqual_VectorFloat;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
