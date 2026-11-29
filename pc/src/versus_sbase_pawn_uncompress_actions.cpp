// versus_sbase_pawn_uncompress_actions.cpp -- ASBasePawn::UnCompressActions and its script
// native SBasePawn.UnCompressActions (SBase)
//
// Versus RVA 0x1c2070 and 0x1c2290. The unit is link-time optimised (VC7.0 /GL, /LTCG): the
// unpacker takes `this` on the stack and the two words in ecx and eax.
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
#define RESULT_DECL void *const Result

class UObject;
class UProperty;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];
// the property the last variable expression addressed
extern BYTE *GPropAddr;
extern UObject *GPropObject;
extern UProperty *GProperty;

class UObject {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual void NetDirty(UProperty *Property);                                 // +0x54
};

// Six 9-bit action values and a 3-bit value in two words. The structure and member names are
// invented; the widths come from the masks.
struct FCompressedActions {
    DWORD ActionA : 9;
    DWORD ActionB : 9;
    DWORD ActionC : 9;
    DWORD Extra : 3;
    DWORD ActionD : 9;
    DWORD ActionE : 9;
    DWORD ActionF : 9;
};

class ASBasePawn : public UObject {
public:
    void UnCompressActions(INT Low, INT High, INT &ActionA, INT &ActionB, INT &ActionC,
                           INT &ActionD, INT &ActionE, INT &ActionF, BYTE &Extra);
    void execUnCompressActions(FFrame &Stack, RESULT_DECL);
};

struct FFrame {
    void *VfTable;
    void *Node;                 // +0x04
    UObject *Object;            // +0x08
    BYTE *Code;                 // +0x0c

    __forceinline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
// An out parameter: Var points at the script variable, or at a local when the expression
// was not a variable.
#define P_GET_INT_REF(Var) \
    INT Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    INT *Var = GPropAddr ? (INT *)GPropAddr : &Var##T
#define P_GET_BYTE_REF(Var) \
    BYTE Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    BYTE *Var = GPropAddr ? (BYTE *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

// ASBasePawn::UnCompressActions (RVA 0x1c2070): unpacks six 9-bit values and one 3-bit value
// from two words.
// FAKEMATCH: the original keeps this function out of line with no pragma; what does so there
// (another caller, or its place in another object file) is not recovered.
#pragma auto_inline(off)
void ASBasePawn::UnCompressActions(INT Low, INT High, INT &ActionA, INT &ActionB, INT &ActionC,
                                   INT &ActionD, INT &ActionE, INT &ActionF, BYTE &Extra)
{
    FCompressedActions Packed;

    ((INT *)&Packed)[0] = Low;
    ((INT *)&Packed)[1] = High;
    ActionA = Packed.ActionA;
    ActionB = Packed.ActionB;
    ActionC = Packed.ActionC;
    ActionD = Packed.ActionD;
    ActionE = Packed.ActionE;
    ActionF = Packed.ActionF;
    Extra = Packed.Extra;
}
#pragma auto_inline(on)

// ASBasePawn::execUnCompressActions (RVA 0x1c2290)
void ASBasePawn::execUnCompressActions(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Low);
    P_GET_INT(High);
    P_GET_INT_REF(ActionA);
    P_GET_INT_REF(ActionB);
    P_GET_INT_REF(ActionC);
    P_GET_INT_REF(ActionD);
    P_GET_INT_REF(ActionE);
    P_GET_INT_REF(ActionF);
    P_GET_BYTE_REF(Extra);
    P_FINISH;

    UnCompressActions(Low, High, *ActionA, *ActionB, *ActionC, *ActionD, *ActionE, *ActionF,
                      *Extra);
}

// Scaffolding for the link, not part of the unit: retail reaches the native through the
// native table, and GPropObject, GProperty and GNatives have their address taken elsewhere.
void Escape(void *);
extern "C" void Driver_1c2290(Native *Out)
{
    *Out = (Native)&ASBasePawn::execUnCompressActions;
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
