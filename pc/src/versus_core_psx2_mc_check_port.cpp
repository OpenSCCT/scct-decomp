// versus_core_psx2_mc_check_port.cpp -- UObject PSX2McCheckPort script native (Core)
// A PlayStation 2 memory-card native: on PC it reads its two out parameters and returns 0.
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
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

    void execPSX2McCheckPort(FFrame &Stack, RESULT_DECL);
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

#define P_GET_INT_REF(Var) \
    INT Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    INT *Var = GPropAddr ? (INT *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// UObject::execPSX2McCheckPort
void UObject::execPSX2McCheckPort(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(A);
    P_GET_INT_REF(B);
    P_FINISH;
    *(UBOOL *)Result = 0;
}

// Scaffolding for the link, not part of the unit.
// The native is reached through GNatives, so its address escapes; GPropObject and
// GProperty have their addresses taken elsewhere in the program.
void Escape(void *);
void Driver_4ebf0(Native *Out)
{
    *Out = &UObject::execPSX2McCheckPort;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
