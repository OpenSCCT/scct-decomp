// versus_canvas_exec_strlen.cpp -- UCanvas::execStrLen, the Engine.Canvas.StrLen script native
//
// Versus RVA 0x100da0. The Engine native registration table binds this address as
// Engine.Canvas.StrLen. The unit is link-time optimised (VC7.0 /GL, /LTCG): UCanvas::WrappedPrint
// (RVA 0x100590, unit versus-canvas-wrapped-print) takes `this` on the stack and Text in EAX.
// The member names of UCanvas are those of versus_canvas.h, which does not declare this native.
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
#define RESULT_DECL void *const Result

class UObject;
class UProperty;
class UFont;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];
extern BYTE *GPropAddr;
extern UObject *GPropObject;
extern UProperty *GProperty;

extern const TCHAR EmptyString[];                     // L"" (VA 0x10c10928)

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? Data : EmptyString; }
};

class UObject {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual void NetDirty(UProperty *Property);                                 // +0x54
    BYTE ObjectPad[0x28 - 4];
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
    // Steps an out parameter: GPropAddr is cleared once the opcode is fetched.
    __forceinline void StepRef(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        GPropAddr = 0;
        (Context->*GNatives[B])(*this, Result);
    }
};

class UCanvas : public UObject {
public:
    UFont *Font;                // +0x28
    FLOAT OrgX, OrgY;           // +0x2c
    FLOAT ClipX, ClipY;         // +0x34
    FLOAT CurX, CurY;           // +0x3c

    void WrappedPrint(DWORD Draw, INT &XL, INT &YL, UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
        DWORD Centered, TCHAR *Text);                                           // RVA 0x100590
    void execStrLen(FFrame &Stack, RESULT_DECL);

    // Measuring form of WrappedPrint, expanded inline in execStrLen: retail stores each scale
    // in a temporary before it is pushed. The name is invented.
    void WrappedStrLen(UFont *InFont, INT &XL, INT &YL, FLOAT ScaleX, FLOAT ScaleY,
        const TCHAR *Text)
    {
        WrappedPrint(0, XL, YL, InFont, ScaleX, ScaleY, 0, (TCHAR *)Text);
    }
};

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT_REF(var) FLOAT var##T = 0.f; Stack.StepRef(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FLOAT *var = GPropAddr ? (FLOAT *)GPropAddr : &var##T;
#define P_FINISH Stack.Code++;

// UCanvas::execStrLen
// Measures InText with the canvas font, scaled from a 640x480 layout to the clip size, and
// leaves the pen where it was.
void UCanvas::execStrLen(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(InText);
    P_GET_FLOAT_REF(XL);
    P_GET_FLOAT_REF(YL);
    P_FINISH;

    INT XLi, YLi;
    INT OldCurX = (INT)CurX;
    INT OldCurY = (INT)CurY;
    CurX = 0.f;
    CurY = 0.f;
    WrappedStrLen(Font, XLi, YLi, ClipX * (1.f / 640.f), ClipY * (1.f / 480.f), *InText);
    *XL = (FLOAT)XLi;
    *YL = (FLOAT)YLi;
    CurY = (FLOAT)OldCurY;
    CurX = (FLOAT)OldCurX;
}

// Scaffolding for the LTCG link, not part of the unit: the driver stores the native the way the
// registration table does and has the addresses of the globals taken.
void Escape(void *);
void Driver_100da0(Native *Out)
{
    *Out = (Native)&UCanvas::execStrLen;
    Escape(&GPropAddr);
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
}
