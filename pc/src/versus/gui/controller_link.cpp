// controller_link.cpp -- helpers of the GUI controller, linked in as context
#include "script_layout.h"
#include "../sound/audio_subsystem.h"

// Retail keeps every function here out of line, each with a register convention of its own that the
// linker chooses from the body. Class members below are limited to what the bodies read.

class AActor;

class UEngine : public UObject {
public:
    BYTE             unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE     unk_28[0xf0 - 0x28];
    UEngine *Engine;
};

class APlayerController : public UObject {
public:
    BYTE    unk_28[0x1a4 - 0x28];
    ULevel *XLevel;
};

// UGUIScrollBarBase::eventAlignThumb
__declspec(noinline) void UGUIScrollBarBase::eventAlignThumb()
{
    ProcessEvent(FindFunctionChecked(NAME_AlignThumb, 0), 0, 0);
}

// UGUIController::PlaySound
__declspec(noinline) void UGUIController::PlayInterfaceSound(USound *Sound)
{
    if (ViewportOwner->Actor && ViewportOwner->Actor->XLevel
        && ViewportOwner->Actor->XLevel->Engine && ViewportOwner->Actor->XLevel->Engine->Audio)
        ViewportOwner->Actor->XLevel->Engine->Audio->PlaySound(0, 0, Sound, GMath_Zero,
            1.f, 4096.f, 1.f, SF_No3D, 0.f, 0.f, -1);
}

// UGUIController::PlayInterfaceSound
__declspec(noinline) void UGUIController::PlayClickSound(BYTE SoundNum)
{
    USound *Sound;
    switch (SoundNum) {
    case 1: Sound = ClickSound; break;
    case 2: Sound = EditSound; break;
    case 3: Sound = UpSound; break;
    case 4: Sound = DownSound; break;
    default: return;
    }
    if (Sound)
        PlayInterfaceSound(Sound);
}

// Whether the mouse moved since the last frame. The name is invented.
__declspec(noinline) UBOOL UGUIController::HasMouseMoved()
{
    if (MouseX == LastMouseX && MouseY == LastMouseY)
        return 0;
    return 1;
}
