// versus_input_exec.cpp -- UInput: the console commands that bindings and menus use
#include "versus_input_commands.h"

FLOAT Abs_4f020(FLOAT Value);
extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);

inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

// The joystick's direction keys. Names invented from the axes that press them.
enum {
    IK_PadUp = 0xd4,
    IK_PadRight = 0xd5,
    IK_PadDown = 0xd6,
    IK_PadLeft = 0xd7
};
enum { PAD_Up, PAD_Right, PAD_Down, PAD_Left };

// UInput::Exec: VAXISBUTTONS and HAXISBUTTONS press direction keys from an axis; the others log a
// key's name, its localized name or its binding.
UBOOL UInput::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"VAXISBUTTONS")) {
        FLOAT Limit = 0.0f;
        FLOAT SpeedBase = 1.0f;
        FLOAT DeadZone = 0.0f;
        FLOAT Speed = 0.0f;
        Parse(Cmd, L"LIMIT=", Limit);
        Parse(Cmd, L"SPEEDBASE=", SpeedBase);
        Parse(Cmd, L"DEADZONE=", DeadZone);
        Parse(Cmd, L"SPEED=", Speed);

        if (Speed + DeadZone < 0.0f) {
            if (bAxisLatched[PAD_Right] || bAxisLatched[PAD_Left])
                return 0;
            if (!bAxisLatched[PAD_Up] && Abs_4f020(Speed * SpeedBase) > Limit) {
                bAxisLatched[PAD_Up] = 1;
                KeyDownTable[IK_PadUp] = IST_Press;
                Process(Ar, static_cast<EInputKey>(IK_PadUp), IST_Press, 0.0f);
            }
            if (bAxisLatched[PAD_Down] == 1) {
                bAxisLatched[PAD_Down] = 0;
                KeyDownTable[IK_PadDown] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadDown), IST_Release, 0.0f);
            }
        } else if (Speed - DeadZone > 0.0f) {
            if (bAxisLatched[PAD_Right] || bAxisLatched[PAD_Left])
                return 0;
            if (!bAxisLatched[PAD_Down] && Abs_4f020(Speed * SpeedBase) > Limit) {
                bAxisLatched[PAD_Down] = 1;
                KeyDownTable[IK_PadDown] = IST_Press;
                Process(Ar, static_cast<EInputKey>(IK_PadDown), IST_Press, 0.0f);
            }
            if (bAxisLatched[PAD_Up] == 1) {
                bAxisLatched[PAD_Up] = 0;
                KeyDownTable[IK_PadUp] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadUp), IST_Release, 0.0f);
            }
        } else {
            if (bAxisLatched[PAD_Up] == 1) {
                bAxisLatched[PAD_Up] = 0;
                KeyDownTable[IK_PadUp] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadUp), IST_Release, 0.0f);
            }
            if (bAxisLatched[PAD_Down] == 1) {
                bAxisLatched[PAD_Down] = 0;
                KeyDownTable[IK_PadDown] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadDown), IST_Release, 0.0f);
            }
        }
    } else if (ParseCommand(&Cmd, L"HAXISBUTTONS")) {
        FLOAT Limit = 0.0f;
        FLOAT SpeedBase = 1.0f;
        FLOAT DeadZone = 0.0f;
        FLOAT Speed = 0.0f;
        Parse(Cmd, L"LIMIT=", Limit);
        Parse(Cmd, L"SPEEDBASE=", SpeedBase);
        Parse(Cmd, L"DEADZONE=", DeadZone);
        Parse(Cmd, L"SPEED=", Speed);

        if (Speed - DeadZone > 0.0f) {
            if (bAxisLatched[PAD_Up] || bAxisLatched[PAD_Down])
                return 0;
            if (!bAxisLatched[PAD_Right] && Abs_4f020(Speed * SpeedBase) > Limit) {
                bAxisLatched[PAD_Right] = 1;
                KeyDownTable[IK_PadRight] = IST_Press;
                Process(Ar, static_cast<EInputKey>(IK_PadRight), IST_Press, 0.0f);
            }
            if (bAxisLatched[PAD_Left] == 1) {
                bAxisLatched[PAD_Left] = 0;
                KeyDownTable[IK_PadLeft] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadLeft), IST_Release, 0.0f);
            }
        } else if (Speed + DeadZone < 0.0f) {
            if (bAxisLatched[PAD_Up] || bAxisLatched[PAD_Down])
                return 0;
            if (!bAxisLatched[PAD_Left] && Abs_4f020(Speed * SpeedBase) > Limit) {
                bAxisLatched[PAD_Left] = 1;
                KeyDownTable[IK_PadLeft] = IST_Press;
                Process(Ar, static_cast<EInputKey>(IK_PadLeft), IST_Press, 0.0f);
            }
            if (bAxisLatched[PAD_Right] == 1) {
                bAxisLatched[PAD_Right] = 0;
                KeyDownTable[IK_PadRight] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadRight), IST_Release, 0.0f);
            }
        } else {
            if (bAxisLatched[PAD_Left] == 1) {
                bAxisLatched[PAD_Left] = 0;
                KeyDownTable[IK_PadLeft] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadLeft), IST_Release, 0.0f);
            }
            if (bAxisLatched[PAD_Right] == 1) {
                bAxisLatched[PAD_Right] = 0;
                KeyDownTable[IK_PadRight] = IST_Release;
                Process(Ar, static_cast<EInputKey>(IK_PadRight), IST_Release, 0.0f);
            }
        }
    } else if (ParseCommand(&Cmd, L"KEYNAME")) {
        EInputKey Key = static_cast<EInputKey>(appAtoi(Cmd));
        Ar.Log(GetKeyName(Key));
        return 1;
    } else if (ParseCommand(&Cmd, L"LOCALIZEDKEYNAME")) {
        EInputKey Key = static_cast<EInputKey>(appAtoi(Cmd));
        FString Name;
        GetLocalizedKeyName(Key, Name);
        Ar.Log(*Name);
        return 1;
    } else if (ParseCommand(&Cmd, L"KEYBINDING")) {
        EInputKey Key;
        if (FindKeyName(Cmd, Key)) {
            if (Bindings[Key].Len())
                Ar.Log(*Bindings[Key]);
        }
        return 1;
    }
    return 0;
}
