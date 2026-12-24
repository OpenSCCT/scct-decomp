// w4_item_0123.cpp -- UGUIController input, sound, and EAX status methods
// Versus RVA 0x156dc0-0x156f9f:
//   0x156dc0 UGUIController::MousePressed
//   0x156e00 UGUIController::MouseReleased
//   0x156e20 UGUIController::PlayInterfaceSound
//   0x156e70 UGUIController::PlaySound
//   0x156ed0 UGUIController::execGetEAXStatus
//   0x156f20 UGUIController::execSetEAXStatus

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/exec.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"
#include "gui_core.h"

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

enum EClickSound {
    CS_None  = 0,
    CS_Click = 1,
    CS_Edit  = 2,
    CS_Up    = 3,
    CS_Down  = 4
};

struct FGuid;
struct FFrame;
class UClass;
class UStruct;
class USound;
class ULevel;
class UEngine;
class UPlayer;
class UInteractionMaster;
class AActor;
class APlayerController;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];              // 0x10c819d8

struct FFrame : public FOutputDevice {
    UStruct *Node;
    UObject *Object;
    BYTE    *Code;
    BYTE    *Locals;

    inline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH         Stack.Code++

class UEngine : public UObject {
public:
    BYTE             unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio; // 0x34
};

class ULevel : public UObject {
public:
    BYTE     unk_28[0xc8];
    UEngine *Engine; // 0xf0
};

class AActor : public UObject {
public:
    BYTE    unk_28[0x17c];
    ULevel *XLevel; // 0x1a4
};

class APlayerController : public AActor {
public:
};

class UPlayer : public UObject {
public:
    BYTE               unk_28[0x8];
    APlayerController *Actor; // 0x30
};

// UGUIController::MousePressed (RVA 0x156dc0)
UBOOL UGUIController::MousePressed(UBOOL IsRepeat)
{
    bIgnoreUntilPress = 0;

    if (ActiveControl && ActiveControl != ActivePage)
        return ActiveControl->MousePressed(IsRepeat);

    if (ActivePage)
        ActivePage->NativeInvalidate();

    return 0;
}

// UGUIController::MouseReleased (RVA 0x156e00)
UBOOL UGUIController::MouseReleased()
{
    if (!bIgnoreUntilPress && ActiveControl)
        return ActiveControl->MouseReleased();

    return 0;
}

// UGUIController::PlayInterfaceSound (RVA 0x156e20)
// Retail kept it out of line across 5 callers.
__declspec(noinline) void UGUIController::PlayClickSound(BYTE SoundType)
{
    USound *Sound = 0;
    switch (SoundType) {
    case CS_Click:
        Sound = ClickSound;
        break;
    case CS_Edit:
        Sound = EditSound;
        break;
    case CS_Up:
        Sound = UpSound;
        break;
    case CS_Down:
        Sound = DownSound;
        break;
    default:
        return;
    }

    if (Sound)
        PlayInterfaceSound(Sound);
}

// UGUIController::PlaySound (RVA 0x156e70)
void UGUIController::PlayInterfaceSound(USound *Sound)
{
    if (ViewportOwner->Actor && ViewportOwner->Actor->XLevel &&
        ViewportOwner->Actor->XLevel->Engine && ViewportOwner->Actor->XLevel->Engine->Audio) {
        ViewportOwner->Actor->XLevel->Engine->Audio->PlaySound(
            0, 0, Sound, GMath_Zero, 1.0f, 4096.0f, 1.0f, 0x10, 0.0f, 0.0f, -1);
    }
}

// UGUIController::execGetEAXStatus (RVA 0x156ed0)
void UGUIController::execGetEAXStatus(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (ViewportOwner->Actor && ViewportOwner->Actor->XLevel &&
        ViewportOwner->Actor->XLevel->Engine && ViewportOwner->Actor->XLevel->Engine->Audio) {
        *(UBOOL *)Result =
            ViewportOwner->Actor->XLevel->Engine->Audio->Exec(L"GETEAXSTATUS", *GLog);
    }
}

// UGUIController::execSetEAXStatus (RVA 0x156f20)
void UGUIController::execSetEAXStatus(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(bEnable);
    P_FINISH;

    if (ViewportOwner->Actor && ViewportOwner->Actor->XLevel &&
        ViewportOwner->Actor->XLevel->Engine && ViewportOwner->Actor->XLevel->Engine->Audio) {
        if (bEnable)
            ViewportOwner->Actor->XLevel->Engine->Audio->Exec(L"SETEAXSTATUS TRUE", *GLog);
        else
            ViewportOwner->Actor->XLevel->Engine->Audio->Exec(L"SETEAXSTATUS FALSE", *GLog);
    }
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(const void *);
void Driver_156e20(UGUIController *C, BYTE SoundType, USound *Sound)
{
    Escape(GMath_Zero.Vector);
    C->PlayClickSound(SoundType);
    C->PlayInterfaceSound(Sound);
}
