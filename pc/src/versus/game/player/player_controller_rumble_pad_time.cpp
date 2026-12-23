// player_controller_rumble_pad_time.cpp -- SBase.SPlayerController RumblePadTime native
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/output_device.h"
#include "../../object/object.h"


class UClass;
struct FFrame;

class UClass : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
UClass *SuperField;
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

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

class UViewport : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
virtual void VirtualSlot27(INT A0, FLOAT A1); // vtable offset +0x6c
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SPlayerController as far as this native reads it.
class ASPlayerController : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
void execRumblePadTime(FFrame &Stack, void *const Result);

    BYTE unk_28[0x47c];
    UObject *Player;
};

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASPlayerController::execRumblePadTime
// guess: the parameter is a float; the image shows only a zeroed four-byte value.
void ASPlayerController::execRumblePadTime(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(Time);
    P_FINISH;
    if (Player && Player->IsA(UViewport::StaticClass()))
        ((UViewport *)Player)->VirtualSlot27(-1, Time);
}
