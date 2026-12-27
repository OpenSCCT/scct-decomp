// player_controller_rumble_pad_time.cpp -- SBase.SPlayerController RumblePadTime native
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/output_device.h"
#include "../../object/object.h"
#include "splayer_controller.h"
#include "../../object/uclass.h"
#include "../../script/frame.h"


inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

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

#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASPlayerController::execRumblePadTime
// guess: the parameter is a float; the image shows only a zeroed four-byte value.
void ASPlayerController::execRumblePadTime(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(Time);
    P_FINISH;
    if (Player && ((UObject *)Player)->IsA(UViewport::StaticClass()))
        ((UViewport *)Player)->VirtualSlot27(-1, Time);
}
