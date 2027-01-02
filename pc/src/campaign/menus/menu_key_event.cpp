// menu_key_event.cpp -- a key of the engine as the menus hear about it
#include "menu_key_event.h"

// FMenuKeyEvent::FMenuKeyEvent: a key without a character
FMenuKeyEvent::FMenuKeyEvent(INT InKey)
{
    key = InKey;
    character = 0;
}

// FMenuKeyEvent::FMenuKeyEvent: a character without a key
FMenuKeyEvent::FMenuKeyEvent(_WORD InCharacter)
{
    key = 0;
    character = InCharacter;
}

// FMenuKeyEvent::FMenuKeyEvent: a character that a player has typed
FMenuKeyEvent::FMenuKeyEvent(_WORD InCharacter, UViewport *Viewport, INT Unused)
{
    character = InCharacter;
    key = 0;
    bTranslatesKeys = &Viewport->Actor->translateMagmaKeys;
    Command = &Viewport->Input->Bindings[0];
}

// FMenuKeyEvent::IsNotCommand: whether the player has bound another command than this one to the key
UBOOL FMenuKeyEvent::IsNotCommand(const TCHAR *Name) const
{
    return *Command != Name;
}

// FMenuKeyEvent::MapKey: the menus' number of a key. Keys that the player has bound to a movement become arrow keys
// and a few more, except the mouse buttons and while a text is typed.
INT FMenuKeyEvent::MapKey(INT Key, BYTE bKeepKey)
{
    if (*bTranslatesKeys && !bKeepKey && Key != 1 && Key != 2) {
        if (*Command == L"MoveForward")
            return 0x26;
        if (*Command == L"MoveBackward")
            return 0x28;
        if (*Command == L"StrafeLeft")
            return 0x25;
        if (*Command == L"StrafeRight")
            return 0x27;
        if (*Command == L"Savegame")
            return 0;
        if (*Command == L"Loadgame")
            return 0;
        if (*Command == L"Interaction")
            return 0xd;
        if (*Command == L"Crouch")
            return 0xca;
    }
    return GMenuKeys[Key];
}
