// Work item 0000: Versus RVA 0x122ee0 (APlayerController::execClientHearSound).
// Compiled with VC7.0 /GL and linked with /LTCG: AActor::IsOwnedBy (0x92790,
// published in actor/actor_events_get_entry.cpp) uses LTCG's custom register convention
// (this in EAX, TestOwner in ECX) and is proved read-only across the call.
#include "../build.h"
#include "../../unreal_types.h"
#include "../sound/sound_radius.h"
#include "../math/core_math.h"

#define NULL 0

class __single_inheritance UObject;
class AActor;
class APlayerController;
class USound;
class UViewport;
class ULevel;
class UEngine;
class UAudioSubsystem;

struct FFrame
{
    void *VfTable;
    void *Node;
    UObject *Object;
    BYTE *Code;
    inline void Step(UObject *Context, void *const Result);
};

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];   // 0x10c819d8

inline void FFrame::Step(UObject *Context, void *const Result)
{
    INT B = *Code++;
    (Context->*GNatives[B])(*this, Result);
}

#define P_GET_OBJECT(cls, var) cls *var = NULL; Stack.Step(Stack.Object, &var);
#define P_GET_ACTOR(var)       P_GET_OBJECT(AActor, var)
#define P_GET_INT(var)         INT var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_INT_OPTX(var, def) INT var = def; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL(var)       DWORD var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_VECTOR(var)      FVector var; Stack.Step(Stack.Object, &var);
#define P_FINISH               Stack.Code++;

enum ESoundFlags
{
    SF_No3D = 0x10
};


class UAudioSubsystem
{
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
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, INT Flags,
                            INT Unk1, INT Unk2, INT Bone);                   // +0x70
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual UViewport *GetViewport();                                        // +0xc4
};

class UViewport
{
public:
    BYTE unk_0[0x30];
    APlayerController *Actor;                                                // +0x30
};

class UEngine
{
public:
    BYTE unk_0[0x34];
    UAudioSubsystem *Audio;                                                  // +0x34
};

class ULevel
{
public:
    BYTE unk_0[0xf0];
    UEngine *Engine;                                                         // +0xf0
};

class UObject
{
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
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();

    BYTE unk_4[0x28 - 0x04];
};

class AActor : public UObject
{
public:
    BYTE unk_28[0x104 - 0x28];
    AActor *Owner;                                                           // +0x104
    BYTE unk_108[0x1a4 - 0x108];
    ULevel *XLevel;                                                          // +0x1a4
    BYTE unk_1a8[0x2e8 - 0x1a8];
    DWORD Bits2e8_0 : 15;                                                    // +0x2e8
    DWORD bDeleteMe : 1;                                                     // +0x2e8 bit 15
    DWORD Bits2e8_16 : 16;

    UBOOL IsOwnedBy(const AActor *TestOwner) const;
};

class APlayerController : public AActor
{
public:
    virtual AActor *GetViewTarget();                                         // +0x13c
    virtual UBOOL IsLocalPlayerController();                                 // +0x140
    void execClientHearSound(FFrame &Stack, void *const Result);
};

// Global default sound radius (0x10c71b00).

// RVA 0x122ee0
void APlayerController::execClientHearSound(FFrame &Stack, void *const Result)
{
    P_GET_ACTOR(Actor);
    P_GET_INT(Id);
    P_GET_OBJECT(USound, S);
    P_GET_VECTOR(SoundLocation);
    P_GET_VECTOR(Parameters);
    P_GET_UBOOL(Attenuate);
    P_GET_INT_OPTX(Bone, -1);
    P_FINISH;

    FLOAT Volume = Parameters.X * 0.001f;
    FLOAT Radius = Parameters.Y;
    FLOAT Pitch  = Parameters.Z * 0.001f;

    if (IsLocalPlayerController() && XLevel->Engine->Audio && S)
    {
        if (Actor && Actor->bDeleteMe)
            Actor = NULL;

        INT Flags = 0;
        if (!Attenuate && Actor && XLevel->Engine->Audio)
        {
            UViewport *Viewport = XLevel->Engine->Audio->GetViewport();
            if (Viewport && Actor->IsOwnedBy(Viewport->Actor->GetViewTarget()))
                Flags |= SF_No3D;
        }

        XLevel->Engine->Audio->PlaySound(
            Actor, Id, S, SoundLocation, Volume,
            Radius ? Radius : GAudioDefaultRadius,
            Pitch, Flags, 0, 0, Bone);
    }
}

// Scaffolding for the link, not part of the unit.
// AActor::IsOwnedBy lives in another unit (RVA 0x92790, published in
// actor/actor_events_get_entry.cpp). In the retail whole-program link, execClientHearSound
// sees IsOwnedBy with custom convention (this in EAX, TestOwner in ECX), read-only
// (Actor is not reloaded after the call), and EDX clobbered (forcing Actor into
// ESI and Flags into EBP). This stand-in body gives the single-TU LTCG link the
// same call-site summary; only execClientHearSound's bytes are compared.
__declspec(noinline) UBOOL AActor::IsOwnedBy(const AActor *TestOwner) const
{
    const AActor *Arg = this;
    if (!Arg)
        return 0;
    ULevel *SavedLevel = Arg->XLevel;
    do
    {
        if (Arg == TestOwner)
            return 1;
        Arg = Arg->Owner;
    } while (Arg);
    return SavedLevel == (ULevel *)1;
}
void Escape(void *);
extern Native GExecTable[1];
void Driver_122ee0()
{
    Escape(GNatives);
    Escape(&GAudioDefaultRadius);
    GExecTable[0] = (Native)&APlayerController::execClientHearSound;
}
