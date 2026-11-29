// versus_core_add_equal.cpp -- UObject += script natives for int and float (Core)
typedef unsigned char BYTE;
typedef int INT;
typedef float FLOAT;
#define RESULT_DECL void *const Result

class UObject;
class UProperty;
struct FFrame;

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

    void execAddEqual_IntInt(FFrame &Stack, RESULT_DECL);
    void execAddEqual_FloatFloat(FFrame &Stack, RESULT_DECL);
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

#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_INT_REF(Var) \
    INT Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    INT *Var = GPropAddr ? (INT *)GPropAddr : &Var##T
#define P_GET_FLOAT_REF(Var) \
    FLOAT Var##T = 0.0f; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FLOAT *Var = GPropAddr ? (FLOAT *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// UObject::execAddEqual_IntInt
void UObject::execAddEqual_IntInt(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(A);
    P_GET_INT(B);
    P_FINISH;
    *(INT *)Result = (*A += B);
}

// UObject::execAddEqual_FloatFloat
void UObject::execAddEqual_FloatFloat(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(A);
    P_GET_FLOAT(B);
    P_FINISH;
    *(FLOAT *)Result = (*A += B);
}

// Scaffolding for the link, not part of the unit.
// The natives are reached through GNatives, so their addresses escape; the
// globals they touch have their addresses taken elsewhere in the program.
void Escape(void *);
void Driver_44700(Native *Out)
{
    *Out = &UObject::execAddEqual_IntInt;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
void Driver_453c0(Native *Out)
{
    *Out = &UObject::execAddEqual_FloatFloat;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
