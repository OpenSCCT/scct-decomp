// versus_canvas_natives.h -- the script side of Engine.Canvas as its natives use it
#ifndef VERSUS_CANVAS_NATIVES_H
#define VERSUS_CANVAS_NATIVES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_core_output_device.h"
#include "versus_core_property_globals.h"
#include "versus_core_math.h"

#define RESULT_DECL void *const Result

class UObject;
class UProperty;
class UFont;
class UMaterial;
class UCanvas;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;

    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FString(const TCHAR *In);
    ~FString();
    FString Left(INT Count) const;
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void NetDirty(UProperty *Property);

    static UObject *StaticLoadObject(class UClass *Class, UObject *Outer, FName Package,
        FName Group, FName Name, const TCHAR *Filename, DWORD LoadFlags,
        class UPackageMap *Sandbox);

    BYTE unk_4[0x28 - 0x4];
};

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;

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

#include "versus_engine_canvas.h"

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL_OPTX(var, def) UBOOL var = def; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT(var) FLOAT var = 0.f; Stack.Step(Stack.Object, &var);
#define P_GET_OBJECT(cls, var) cls *var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT_REF(var) FLOAT var##T = 0.f; Stack.StepRef(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FLOAT *var = GPropAddr ? reinterpret_cast<FLOAT *>(GPropAddr) : &var##T;
#define P_FINISH Stack.Code++;

#endif
