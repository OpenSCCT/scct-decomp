// Work item 0000: Versus RVA 0x122ee0 (APlayerController::execClientHearSound).
// Compiled with VC7.0 /GL and linked with /LTCG: AActor::IsOwnedBy (0x92790,
// published in actor/actor_events_get_entry.cpp) uses LTCG's custom register convention
// (this in EAX, TestOwner in ECX) and is proved read-only across the call.
#include "../build.h"
#include "../../unreal_types.h"
#include "../sound/sound_radius.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"
#include "controller.h"
#include "../script/frame.h"

#define NULL 0

class __single_inheritance UObject;
class USound;
class UViewport;
class ULevel;
class UEngine;

#define P_GET_OBJECT(cls, var) cls *var = NULL; Stack.Step(Stack.Object, &var);
#define P_GET_ACTOR(var)       P_GET_OBJECT(AActor, var)
#define P_GET_INT(var)         INT var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_INT_OPTX(var, def) INT var = def; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL(var)       DWORD var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_VECTOR(var)      FVector var; Stack.Step(Stack.Object, &var);
#define P_FINISH               Stack.Code++;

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
