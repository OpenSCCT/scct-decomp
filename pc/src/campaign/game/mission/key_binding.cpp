// key_binding.cpp -- AEchelonGameInfo: the keys of the game and their names
#include "../../core/app_strings.h"
#include "echelon_game_info.h"

// AEchelonGameInfo::GetKeyBinding: the key that a name means. The C++ block of the script class declares it.
eKEY_BIND AEchelonGameInfo::GetKeyBinding(const TCHAR *Key)
{
    if (!appStrcmp(Key, L"DPadUp") || !appStrcmp(Key, L"AnalogUp") || !appStrcmp(Key, L"MoveForward"))
        return KEY_MOVE_UP;
    else if (!appStrcmp(Key, L"DPadDown") || !appStrcmp(Key, L"AnalogDown") || !appStrcmp(Key, L"MoveBackward"))
        return KEY_MOVE_DOWN;
    else if (!appStrcmp(Key, L"DPadLeft") || !appStrcmp(Key, L"AnalogLeft") || !appStrcmp(Key, L"StrafeLeft"))
        return KEY_MOVE_LEFT;
    else if (!appStrcmp(Key, L"DPadRight") || !appStrcmp(Key, L"AnalogRight") || !appStrcmp(Key, L"StrafeRight"))
        return KEY_MOVE_RIGHT;
    else if (!appStrcmp(Key, L"Interaction"))
        return KEY_INTERACTION;
    else if (!appStrcmp(Key, L"Scope"))
        return KEY_SCOPE;
    else if (!appStrcmp(Key, L"Jump"))
        return KEY_JUMP;
    else if (!appStrcmp(Key, L"Duck"))
        return KEY_DUCK;
    else if (!appStrcmp(Key, L"Fire"))
        return KEY_FIRE;
    else if (!appStrcmp(Key, L"AltFire"))
        return KEY_ALT_FIRE;
    else if (!appStrcmp(Key, L"ChangeROF"))
        return KEY_CHANGE_ROF;
    else if (!appStrcmp(Key, L"QuickInventory"))
        return KEY_QUICK;
    else if (!appStrcmp(Key, L"FullInventory"))
        return KEY_MENU;
    else if (!appStrcmp(Key, L"ResetCamera"))
        return KEY_RESETCAMERA;
    else if (!appStrcmp(Key, L"Reload"))
        return KEY_WORLDINTERACT;
    else if (!appStrcmp(Key, L"SwitchROF"))
        return KEY_SWITCHROF;
    else if (!appStrcmp(Key, L"BackButton"))
        return KEY_BACK;
    return KEY_NONE;
}

// AEchelonGameInfo::GetStringBinding: the name of a key. The C++ block of the script class declares it.
FString AEchelonGameInfo::GetStringBinding(eKEY_BIND Key)
{
    switch (Key) {
    case KEY_MOVE_UP:
        return FString::Printf(L"AnalogUp");
    case KEY_MOVE_DOWN:
        return FString::Printf(L"AnalogDown");
    case KEY_MOVE_LEFT:
        return FString::Printf(L"AnalogLeft");
    case KEY_MOVE_RIGHT:
        return FString::Printf(L"AnalogRight");
    case KEY_INTERACTION:
        return FString::Printf(L"Interaction");
    case KEY_SCOPE:
        return FString::Printf(L"Scope");
    case KEY_JUMP:
        return FString::Printf(L"Jump");
    case KEY_DUCK:
        return FString::Printf(L"Duck");
    case KEY_FIRE:
        return FString::Printf(L"Fire");
    case KEY_ALT_FIRE:
        return FString::Printf(L"AltFire");
    case KEY_CHANGE_ROF:
        return FString::Printf(L"ChangeROF");
    case KEY_QUICK:
        return FString::Printf(L"QuickInventory");
    case KEY_MENU:
        return FString::Printf(L"FullInventory");
    case KEY_RESETCAMERA:
        return FString::Printf(L"ResetCamera");
    case KEY_SWITCHROF:
        return FString::Printf(L"SwitchROF");
    case KEY_WORLDINTERACT:
        return FString::Printf(L"WorldInteract");
    case KEY_BACK:
        return FString::Printf(L"BackButton");
    default:
        return FString::Printf(L"");
    }
}
