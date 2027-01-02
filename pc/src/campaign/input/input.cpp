// input.cpp -- UInput: which keys are used and what happens to them before they become commands
#include "input.h"
#include "input_globals.h"
#include "coop_input.h"
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../netz/player_input_definition.h"
#include "../actor/controllers.h"
#include "../object/class.h"
#include "../object/field_iterator.h"
#include "../object/property.h"
#include "../actor/level_infos.h"
#include "../engine/client.h"
#include "../engine/streamer.h"
#include "../level/level.h"
#include "../mesh/skeletal_mesh.h"
#include "../netz/coop_messages.h"
#include "interactions.h"

// The lowest byte of a cache identifier says what it stands for. The names are invented.
enum { CID_InputProperties = 0x10 };

inline QWORD MakeCacheID(INT Base, UObject *Object)
{
    return (Object ? (QWORD)Object->GetIndex() : 0) * 256 + Base;
}

// UInput::Init: joins the input to its viewport and enables the keys that the game uses. The name is that of Versus.
void UInput::Init(UViewport *InViewport, Quazal::PlayerInput *InCoopInput)
{
    Viewport = InViewport;
    ResetInput(0);
    CoopInput = InCoopInput;
    appMemzero(KeyState, INPUT_KEY_COUNT);
    EnablePadKeys();
    EnableTextKeys();
    for (INT i = 0; i <= INPUT_KEY_COUNT; i++) {
        if (IsUsableKey(i)) {
            KeyState[i] |= KEYSTATE_Enabled;
        }
    }
    KeyState[IK_NumLock] |= KEYSTATE_Enabled;
    KeyState[IK_Escape] |= KEYSTATE_Enabled;
    KeyState[INPUT_KEY_COUNT] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    for (INT j = IK_MouseX; j <= IK_MouseZ; j++) {
        KeyState[j] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    }
    KeyState[IK_LeftMouse] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    KeyState[IK_RightMouse] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    KeyState[IK_MiddleMouse] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    KeyState[IK_XButton4] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    KeyState[IK_XButton5] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    KeyState[IK_MouseWheelUp] |= KEYSTATE_Enabled | KEYSTATE_Timed;
    KeyState[IK_MouseWheelDown] |= KEYSTATE_Enabled | KEYSTATE_Timed;
}

// UInput::IsPadKey: whether a key belongs to a pad. The name is invented.
UBOOL UInput::IsPadKey(INT Key)
{
    return (Key >= IK_AnalogUp && Key <= IK_Joy16) || (Key >= IK_DPadUp && Key <= IK_DPadRight);
}

// UInput::DisableInput: takes every key from the player whose input this is. The name is invented.
void UInput::DisableInput()
{
    APlayerController *Actor = Viewport->InputSelector->GetControllerOf(this);
    if (Actor && Actor->bRemote) {
        return;
    }
    for (INT i = 0; i <= INPUT_KEY_COUNT; i++) {
        if (IsUsableKey(i)) {
            KeyState[i] &= ~KEYSTATE_Enabled;
        } else if (i == IK_NumLock || i == IK_Escape || i == IK_MouseWheelUp || i == IK_MouseWheelDown || i == IK_MouseX
            || i == IK_MouseY || i == IK_MouseZ || i == IK_MouseW || i == INPUT_KEY_COUNT) {
            KeyState[i] &= ~KEYSTATE_Enabled;
        }
    }
    bPadDisabled = 1;
}

// UInput::EnableInput: gives the player every key back. The name is invented.
void UInput::EnableInput()
{
    APlayerController *Actor = Viewport->InputSelector->GetControllerOf(this);
    if (Actor && Actor->bRemote) {
        return;
    }
    for (INT i = 0; i <= INPUT_KEY_COUNT; i++) {
        if (IsUsableKey(i)) {
            KeyState[i] |= KEYSTATE_Enabled;
        } else if (i == IK_NumLock || i == IK_Escape || i == IK_MouseWheelUp || i == IK_MouseWheelDown || i == IK_MouseX
            || i == IK_MouseY || i == IK_MouseZ || i == IK_MouseW || i == INPUT_KEY_COUNT) {
            KeyState[i] |= KEYSTATE_Enabled;
        }
    }
    bPadDisabled = 0;
}

// UInput::DisablePadKeys: disables the keys of a pad, apart from those whose bits are set in KeptKeys. The name is
// invented.
void UInput::DisablePadKeys(DWORD KeptKeys)
{
    for (INT i = IK_AnalogUp; i <= IK_Joy16; i++) {
        if (!(KeptKeys & (1 << (i - IK_AnalogUp)))) {
            KeyState[i] &= ~KEYSTATE_Enabled;
            KeyState[i] |= KEYSTATE_Disabled;
        }
    }
    for (INT j = IK_DPadUp; j <= IK_DPadRight; j++) {
        KeyState[j] &= ~KEYSTATE_Enabled;
        KeyState[j] |= KEYSTATE_Disabled;
    }
    bPadDisabled = 1;
}

// UInput::EnablePadKeys: enables the keys of a pad, which repeat. The name is invented.
void UInput::EnablePadKeys()
{
    for (INT i = IK_AnalogUp; i <= IK_Joy16; i++) {
        KeyState[i] &= ~KEYSTATE_Disabled;
        KeyState[i] |= KEYSTATE_Enabled | KEYSTATE_Repeats;
    }
    for (INT j = IK_DPadUp; j <= IK_DPadRight; j++) {
        KeyState[j] &= ~KEYSTATE_Disabled;
        KeyState[j] |= KEYSTATE_Enabled | KEYSTATE_Repeats;
    }
    bPadDisabled = 0;
}

// UInput::DisableTextKeys: disables the letters, the digits and the keys that edit a line of text. The name is
// invented.
void UInput::DisableTextKeys()
{
    INT i;
    for (i = IK_0; i <= IK_Z; i++) {
        KeyState[i] &= ~KEYSTATE_Enabled;
        KeyState[i] |= KEYSTATE_Disabled;
    }
    for (i = IK_NumPad0; i <= IK_NumPad9; i++) {
        KeyState[i] &= ~KEYSTATE_Enabled;
        KeyState[i] |= KEYSTATE_Disabled;
    }
    KeyState[IK_Backspace] &= ~KEYSTATE_Enabled;
    KeyState[IK_Shift] &= ~KEYSTATE_Enabled;
    KeyState[IK_Shift] |= KEYSTATE_Disabled;
    KeyState[IK_Ctrl] &= ~KEYSTATE_Enabled;
    KeyState[IK_Ctrl] |= KEYSTATE_Disabled;
    KeyState[IK_Space] &= ~KEYSTATE_Enabled;
    KeyState[IK_CapsLock] &= ~KEYSTATE_Enabled;
    KeyState[IK_CapsLock] |= KEYSTATE_Disabled;
    KeyState[IK_LeftBracket] &= ~KEYSTATE_Enabled;
    KeyState[IK_LeftBracket] |= KEYSTATE_Disabled;
    KeyState[IK_RightBracket] &= ~KEYSTATE_Enabled;
    KeyState[IK_RightBracket] |= KEYSTATE_Disabled;
}

// UInput::EnableTextKeys: enables them again. The name is invented.
void UInput::EnableTextKeys()
{
    INT i;
    for (i = IK_A; i <= IK_Z; i++) {
        KeyState[i] &= ~KEYSTATE_Disabled;
        KeyState[i] |= KEYSTATE_Enabled;
    }
    for (i = IK_0; i <= IK_9; i++) {
        KeyState[i] &= ~KEYSTATE_Disabled;
        KeyState[i] |= KEYSTATE_Enabled;
    }
    for (i = IK_NumPad0; i <= IK_NumPad9; i++) {
        KeyState[i] &= ~KEYSTATE_Disabled;
        KeyState[i] |= KEYSTATE_Enabled;
    }
    KeyState[IK_Backspace] |= KEYSTATE_Enabled;
    KeyState[IK_Shift] &= ~KEYSTATE_Disabled;
    KeyState[IK_Shift] |= KEYSTATE_Enabled;
    KeyState[IK_Ctrl] &= ~KEYSTATE_Disabled;
    KeyState[IK_Ctrl] |= KEYSTATE_Enabled;
    KeyState[IK_CapsLock] &= ~KEYSTATE_Disabled;
    KeyState[IK_CapsLock] |= KEYSTATE_Enabled;
    KeyState[IK_Space] |= KEYSTATE_Enabled;
    KeyState[IK_LeftBracket] &= ~KEYSTATE_Disabled;
    KeyState[IK_LeftBracket] |= KEYSTATE_Enabled;
    KeyState[IK_RightBracket] &= ~KEYSTATE_Disabled;
    KeyState[IK_RightBracket] |= KEYSTATE_Enabled;
}

// UInput::PollPadKey: asks the co-op input for a key of the pad and tells the engine when it was pressed or
// released. A pressed key repeats. The name is invented.
void UInput::PollPadKey(INT Key)
{
    FLOAT Pressed = CoopInput->GetPadKey(Key, 1);
    if (Pressed > 0.0) {
        Engine->InputEvent(Viewport, Key, IST_Press, Pressed);
        RepeatedKey = Key;
        NextRepeatTime = Engine->GetSeconds() + FirstRepeatDelay;
    }
    FLOAT Released = CoopInput->GetPadKey(Key, 0);
    if (Released > 0.0) {
        Engine->InputEvent(Viewport, Key, IST_Release, Released);
        NextRepeatTime = 0.0;
        RepeatedKey = 0;
    }
}

// UInput::SetAngles: passes two angles to the co-op input. The name is invented.
void UInput::SetAngles(const INT *Angles)
{
    if (CoopInput && Angles) {
        CoopInput->SetFirstAngle(Angles[0]);
        CoopInput->SetSecondAngle(Angles[1]);
    }
}

// UInput::GetAngles: reads them back. The name is invented.
void UInput::GetAngles(FLOAT *Angles)
{
    if (CoopInput && Angles) {
        Angles[0] = CoopInput->GetFirstAngle();
        Angles[1] = CoopInput->GetSecondAngle();
    }
}

// UInput::IsUsableKey: whether the game can bind a key. The name is invented.
UBOOL UInput::IsUsableKey(INT Key)
{
    if ((Key >= IK_NumPad0 && Key <= IK_GreySlash) || (Key >= IK_A && Key <= IK_Z) || (Key >= IK_0 && Key <= IK_9)
        || (Key >= IK_F1 && Key <= IK_F24) || (Key >= IK_Semicolon && Key <= IK_Tilde)
        || (Key >= IK_LeftBracket && Key <= IK_SingleQuote) || (Key >= IK_Space && Key <= IK_Down)
        || (Key >= IK_PrintScrn && Key <= IK_Delete) || Key == IK_ScrollLock || Key == IK_Backspace || Key == IK_Tab
        || Key == IK_Enter || Key == IK_Shift || Key == IK_Ctrl || Key == IK_Alt || Key == IK_Pause
        || Key == IK_CapsLock || Key == IK_Escape || Key == IK_Print || Key == IK_LeftMouse || Key == IK_RightMouse
        || Key == IK_MiddleMouse || Key == IK_XButton4 || Key == IK_XButton5 || IsPadKey(Key)) {
        return 1;
    }
    return 0;
}

// UInput::PreProcess: keeps the state of a key and says whether the change is to be processed. In a co-op session the
// key is sent to both games instead, which process it when it comes back. The name is that of Versus.
UBOOL UInput::PreProcess(INT Key, INT Action, FLOAT Delta)
{
    if (RecordKey(Key, Action, Delta)) {
        return 0;
    }

    UBOOL bChanged = 0;
    switch (Action) {
    case IST_Press:
        if (!(KeyState[Key] & KEYSTATE_Down)) {
            if (!GIsEditor && bSendsInput) {
                KeyState[Key] |= KEYSTATE_SentDown;
            } else {
                KeyState[Key] &= ~KEYSTATE_SentDown;
                KeyState[Key] |= KEYSTATE_Down;
            }
            bChanged = 1;
            if (!bSendsInput && (KeyState[Key] & KEYSTATE_SentUp)) {
                bChanged = 0;
            }
        }
        break;
    case IST_Release:
        if (KeyState[Key] & KEYSTATE_Down) {
            if (!GIsEditor && bSendsInput) {
                KeyState[Key] |= KEYSTATE_SentUp;
            } else {
                KeyState[Key] &= ~(KEYSTATE_Down | KEYSTATE_SentUp);
            }
            bChanged = 1;
        } else if ((KeyState[Key] & KEYSTATE_SentDown) && bSendsInput) {
            bChanged = 1;
            KeyState[Key] &= ~KEYSTATE_SentDown;
        }
        break;
    default:
        bChanged = 1;
        break;
    }

    if (GFrameTime < Viewport->Actor->netWarmUP) {
        return 0;
    }
    if (bChanged && Engine && (Engine->bMultiplayer || Engine->bRecordReplay) && bSendsInput && CoopInput
        && CoopInput->IsADuplicationMaster()) {
        if (Action == IST_Hold) {
            return 0;
        }
        if ((KeyState[Key] & KEYSTATE_Repeats) && (KeyState[Key] & KEYSTATE_Enabled)) {
            return CoopInput->SetPadKey(Key, Action == IST_Press);
        }
        if (KeyState[Key] & KEYSTATE_Timed) {
            if (KeyState[Key] & KEYSTATE_Enabled) {
                CoopTurnEvent Event(Key, Action, Delta);
                return CoopInput->SendTurn(&Event);
            }
        } else if (KeyState[Key] & KEYSTATE_Enabled) {
            if ((KeyState[Key] & KEYSTATE_HostOnly) && Engine->netRole != 1) {
                return 0;
            }
            CoopKeyEvent Event(Key, Action);
            return CoopInput->SendKey(&Event);
        }
        if (KeyState[Key] & KEYSTATE_Disabled) {
            return 0;
        }
    }
    return bChanged;
}

// UInput::FindBinding: the key that a command is bound to, or a later one of them. The name is invented.
BYTE UInput::FindBinding(const TCHAR *Command, INT Skip)
{
    for (BYTE Key = 0; Key < INPUT_KEY_COUNT; Key++) {
        if (appStricmp(Command, *Bindings[Key]) == 0) {
            if (Skip == 0) {
                return Key;
            }
            Skip = 0;
        }
    }
    return 0;
}

// UInput::RebindKey: binds a command to a key and takes it from the key that had it. The name is invented.
void UInput::RebindKey(const TCHAR *KeyName, const TCHAR *Command, const TCHAR *OldKeyName)
{
    if (KeyName && Command) {
        INT Key = 0;
        if (FindKeyName(KeyName, Key)) {
            if (OldKeyName) {
                INT OldKey = 0;
                if (FindKeyName(OldKeyName, OldKey)) {
                    Bindings[OldKey] = L"";
                }
            }
            Bindings[Key] = Command;
        }
    }
}

// UInput::MoveBinding: binds a command to a key and takes it from another. The name is invented.
void UInput::MoveBinding(INT Key, const TCHAR *Command, INT OldKey)
{
    if (OldKey > 0 && OldKey < INPUT_KEY_COUNT) {
        Bindings[OldKey] = L"";
        Bindings[Key] = Command;
    }
}

// UInput::GetKeyName: the name of a key without its prefix. The name is that of Versus.
const TCHAR *UInput::GetKeyName(INT Key)
{
    if (Key >= 0 && Key < INPUT_KEY_COUNT && appStrlen(*InputKeys->Names(Key)) > 3) {
        return *InputKeys->Names(Key) + 3;
    }
    return L"";
}

// UInput::GetInputProperties: the input variables of a class, from the cache of the engine or made anew. The caller
// unlocks the item. The name is invented.
FInputProperties *UInput::GetInputProperties(UStruct *Class, FMemCache::FCacheItem *&Item)
{
    QWORD Id = MakeCacheID(CID_InputProperties, Class);
    FInputProperties *Result = (FInputProperties *)GCache.Get(Id, Item, 8);
    if (!Result) {
        INT Count = 0;
        TFieldIterator<UProperty> It(Class);
        for (; It; ++It) {
            if (It->PropertyFlags & CPF_Input) {
                Count++;
            }
        }
        Result = (FInputProperties *)GCache.Create(Id, Item, sizeof(INT) + Count * sizeof(UProperty *), 8, 0);
        Result->Count = Count;
        INT i = 0;
        for (It = TFieldIterator<UProperty>(Class); It; ++It) {
            if (It->PropertyFlags & CPF_Input) {
                Result->Properties[i++] = *It;
            }
        }
    }
    return Result;
}

// UInput::FindButtonName: the button of an actor with a name, or 0. The name is that of Versus.
BYTE *UInput::FindButtonName(AActor *Actor, const TCHAR *ButtonName)
{
    FName Name(ButtonName, FNAME_Find);
    if (Name != NAME_None) {
        FMemCache::FCacheItem *Item;
        FInputProperties *Properties = GetInputProperties(Actor->GetClass(), Item);
        INT i;
        for (i = 0; i < Properties->Count; i++) {
            if (Properties->Properties[i]->GetFName() == Name && Cast<UByteProperty>(Properties->Properties[i])) {
                break;
            }
        }
        Item->Unlock();
        if (i < Properties->Count) {
            return (BYTE *)Actor + Properties->Properties[i]->Offset;
        }
    }
    return 0;
}

// UInput::FindAxisName: the axis of an actor with a name, or 0. The name is that of Versus.
FLOAT *UInput::FindAxisName(AActor *Actor, const TCHAR *AxisName)
{
    FName Name(AxisName, FNAME_Find);
    if (Name != NAME_None) {
        FMemCache::FCacheItem *Item;
        FInputProperties *Properties = GetInputProperties(Actor->GetClass(), Item);
        INT i;
        for (i = 0; i < Properties->Count; i++) {
            if (Properties->Properties[i]->GetFName() == Name && Cast<UFloatProperty>(Properties->Properties[i])) {
                break;
            }
        }
        Item->Unlock();
        if (i < Properties->Count) {
            return (FLOAT *)((BYTE *)Actor + Properties->Properties[i]->Offset);
        }
    }
    return 0;
}

// UInput::ResetInput: releases every key and clears the input variables of the player. With 1 in Flags the viewport
// keeps the state of the mouse. The name is that of Versus.
void UInput::ResetInput(DWORD Flags)
{
    for (INT i = 0; i < INPUT_KEY_COUNT; i++) {
        KeyState[i] &= ~(KEYSTATE_Down | KEYSTATE_SentUp | KEYSTATE_SentDown);
    }
    for (TFieldIterator<UByteProperty> It(Viewport->Actor->GetClass()); It; ++It) {
        if (It->PropertyFlags & CPF_Input) {
            *((BYTE *)Viewport->Actor + It->Offset) = 0;
        }
    }
    for (TFieldIterator<UFloatProperty> It2(Viewport->Actor->GetClass()); It2; ++It2) {
        if (It2->PropertyFlags & CPF_Input) {
            *(FLOAT *)((BYTE *)Viewport->Actor + It2->Offset) = 0.0f;
        }
    }
    InputAction = IST_None;
    InputDelta = 1.0f;
    if (!(Flags & 1)) {
        Viewport->UpdateInput(1);
    }
}

// UInput::ReadCoopInput: executes what the players of a co-op session have done. Returns 0 when the player whose
// input this is has left. The name is invented.
UBOOL UInput::ReadCoopInput()
{
    if (Engine && (Engine->bMultiplayer || Engine->bRecordReplay) && IsCoopSessionRunning() && CoopInput
        && !bSendsInput) {
        if (!Viewport->InputSelector->SelectPlayer(CoopInput->m_player)) {
            return 0;
        }
        DirectAxis(IK_JoyX, CoopInput->GetAxis(IK_JoyX), 0.0f);
        DirectAxis(IK_JoyY, CoopInput->GetAxis(IK_JoyY), 0.0f);
        DirectAxis(IK_JoyZ, CoopInput->GetAxis(IK_JoyZ), 0.0f);
        DirectAxis(IK_JoyR, CoopInput->GetAxis(IK_JoyR), 0.0f);
        DirectAxis(IK_JoyU, CoopInput->GetAxis(IK_JoyU), 0.0f);
        DirectAxis(IK_JoyV, CoopInput->GetAxis(IK_JoyV), 0.0f);
        INT Key;
        for (Key = IK_AnalogUp; Key <= IK_Joy16; Key++) {
            PollPadKey(Key);
        }
        for (Key = IK_DPadUp; Key <= IK_DPadRight; Key++) {
            PollPadKey(Key);
        }
        LogPlayedInput(CoopInput->m_controllerInput.m_buttons0, CoopInput->m_player == 1, IST_Press);
        LogPlayedInput(CoopInput->m_controllerInput.m_buttons1, CoopInput->m_player == 1, IST_Release);
        if (CoopInput->IsADuplicationMaster()) {
            CoopInput->ClearPressedKeys();
            CoopInput->ClearReleasedKeys();
        }

        CoopKeyEvent KeyEvent;
        while ((Engine->bMultiplayer || Engine->bRecordReplay) && CoopInput->ReceiveKey(&KeyEvent)) {
            if (GFrameTime < Viewport->Actor->netWarmUP) {
                continue;
            }
            LogPlayedInput(KeyEvent.Key, CoopInput->m_player == 1, KeyEvent.Action);
            if (KeyEvent.Action == IST_Hold && (KeyState[KeyEvent.Key] & KEYSTATE_Down)) {
                if (!Engine->Client->InteractionMaster
                    || !Engine->Client->InteractionMaster->ProcessKeyEvent(KeyEvent.Key, IST_Hold, 1.0f, Viewport)) {
                    Process(*GLog, KeyEvent.Key, IST_Hold, 1, 1.0f);
                }
            } else {
                Engine->InputEvent(Viewport, KeyEvent.Key, KeyEvent.Action, 1.0f);
            }
        }

        CoopTurnEvent TurnEvent;
        while ((Engine->bMultiplayer || Engine->bRecordReplay) && CoopInput->ReceiveTurn(&TurnEvent)) {
            if (GFrameTime < Viewport->Actor->netWarmUP) {
                continue;
            }
            Engine->InputEvent(Viewport, TurnEvent.Key, TurnEvent.Action, TurnEvent.Delta);
        }
        Viewport->InputSelector->SelectPlayer(0);
    }
    return 1;
}

// UInput::UInput: reads how fast the keys repeat from the configuration.
UInput::UInput()
{
    InputKeys = FindObject<UEnum>(UInteractions::StaticClass(), L"EInputKey");
    RepeatedKey = 0;
    NextRepeatTime = 0.0;
    FirstRepeatDelay = 0.4f;
    RepeatDelay = 0.2f;
    AnalogThreshold = 0.98f;
    UseAnalogAsPad = 0;
    XBoxControllerAxis = 0;
    GConfig->GetFloat(L"Engine.Input", L"FirstRepeatDelay", FirstRepeatDelay, L"SplinterCell3DefaultUser");
    GConfig->GetFloat(L"Engine.Input", L"RepeatDelay", RepeatDelay, L"SplinterCell3DefaultUser");
    GConfig->GetFloat(L"Engine.Input", L"AnalogThreshold", AnalogThreshold, L"SplinterCell3DefaultUser");
    GConfig->GetBool(L"Engine.Input", L"UseAnalogAsPad", UseAnalogAsPad, L"SplinterCell3DefaultUser");
    GConfig->GetBool(L"Engine.Input", L"XBoxControllerAxis", XBoxControllerAxis, L"SplinterCell3DefaultUser");
    RecordWriter = 0;
    RecordReader = 0;
    bPlayingRecorded = 0;
    LastFrameIndex = 0;
    ShortestFrameTime = 1000000.0;
    LongestFrameTime = 0.0;
    TotalFrameTime = 0.0;
    FrameCount = 0;
    bWriteFrameGraph = 0;
    Engine = 0;
    Viewport = 0;
    bPadDisabled = 0;
    bSendsInput = 0;
    CoopInput = 0;
    StepsWithoutMenu = 0;
    unk_ec4 = -1.0f;
}

// UInput::GetCoopInput: a guess at the name.
Quazal::PlayerInput *UInput::GetCoopInput()
{
    return CoopInput;
}

// UInput::SetCoopInput: a guess at the name.
void UInput::SetCoopInput(Quazal::PlayerInput *InCoopInput)
{
    CoopInput = InCoopInput;
}

// UInput::Process: executes the command of a key. In the game the player sees the key first. The name is that of Versus.
UBOOL UInput::Process(FOutputDevice &Ar, INT Key, INT Action, UBOOL bSent, FLOAT Delta)
{
    if (Key < 0 || Key >= INPUT_KEY_COUNT) {
        return 0;
    }
    if (!GIsEditor && !bSent && Viewport->Actor->eventKeyEvent(Bindings[Key], Action, Delta, Key)) {
        return 0;
    }
    if (!Bindings[Key].Len()) {
        return 0;
    }
    InputAction = Action;
    InputDelta = Delta;
    ExecInputCommands(*Bindings[Key], Ar);
    InputAction = IST_None;
    InputDelta = 1.0f;
    return 1;
}
