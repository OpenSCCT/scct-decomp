// input_axes.cpp -- UInput: the commands of the axes, and the keys that belong to a command
#include "../actor/controllers.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/fstring_split.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../mesh/skeletal_mesh.h"
#include "../netz/player_input_definition.h"
#include "../object/class.h"
#include "input.h"

// GetLocalizedKeyName: the text a menu shows for a key, and whether there is one. The name is invented.
UBOOL GetLocalizedKeyName(BYTE Key, const TCHAR *KeyName, FString &Text)
{
    if (Key >= IK_0 && Key <= IK_9) {
        Text = FString::Printf(L"%i", Key - IK_0);
    } else if (Key >= IK_A && Key <= IK_Z) {
        Text = FString::Printf(L"%c", Key);
    } else if (Key >= IK_F1 && Key <= IK_F24) {
        Text = FString::Printf(L"F%i", Key - IK_F1 + 1);
    } else {
        FString Entry = FString::Printf(L"IK_%s", KeyName);
        Text = Localize(L"Interactions", *Entry, L"Localization\\PreGame_PC", 0, 0, 1);
        if (Text == Localize(L"Interactions", L"IK_None", L"Localization\\PreGame_PC", 0, 0, 1)) {
            Text = L"";
            return 0;
        }
    }
    return 1;
}

// UInput::DirectAxis: carries out the commands of an axis, or sends its value to the other player
void UInput::DirectAxis(INT Key, FLOAT Value, FLOAT DeltaSeconds)
{
    if (Engine && (Engine->bMultiplayer || Engine->bRecordReplay)) {
        if (GFrameTime < Viewport->Actor->netWarmUP) {
            return;
        }
        if (!GIsEditor && CoopInput && CoopInput->IsADuplicationMaster() && bSendsInput) {
            if (!bPadDisabled) {
                CoopInput->SetAxis(Key, Value);
            }
            return;
        }
    }
    if (RecordAxis(Key, Value, DeltaSeconds)) {
        return;
    }
    FString Rest(*Bindings[Key]);
    FString Command(Rest);
    FString Tail(Rest);
    while (Rest.Len()) {
        if (!Rest.Split(FString(L"|"), &Command, &Tail)) {
            Command = Rest;
            Rest = L"";
        } else {
            Rest = Tail;
        }
        InputAction = IST_Hold;
        InputDelta = Value;
        ExecInputCommands(*Command, *GLog);
        InputAction = IST_None;
        InputDelta = 1.0f;
    }
}

// UInput::GetBindingsOf: the numbers of all keys that carry out a command. The name is invented.
void UInput::GetBindingsOf(const TCHAR *Command, TArray<EInputKey> &Keys)
{
    for (INT Key = 0; Key < INPUT_KEY_COUNT; Key++) {
        if (!appStricmp(Command, *Bindings[Key])) {
            Keys.AddItem((EInputKey)Key);
        }
    }
}
