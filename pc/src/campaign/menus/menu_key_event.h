// menu_key_event.h -- a key of the engine as the menus hear about it
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MENU_KEY_EVENT_H
#define CAMPAIGN_MENUS_MENU_KEY_EVENT_H

#include "../actor/controllers.h"
#include "../core/app_strings.h"
#include "../core/containers.h"
#include "../engine/viewport.h"
#include "../input/input.h"
#include "../magma/handlers.h"

// VIEW: part of FBoundKeyEvent, to be joined with key_event.h: a key with the setting of its player that turns some keys
// into keys of the menus, and with the command that the player has bound to it.
struct FMenuKeyEvent : public magma::KeyEvent {
    FMenuKeyEvent(INT InKey);                                       // 0x10d640
    FMenuKeyEvent(_WORD InCharacter);                               // 0x10d660
    FMenuKeyEvent(INT InKey, UViewport *Viewport);                  // 0x10e5e0
    FMenuKeyEvent(_WORD InCharacter, UViewport *Viewport, INT Unused);      // 0x10d6b0

    INT MapKey(INT Key, BYTE bKeepKey);                             // 0x10e000
    UBOOL IsNotCommand(const TCHAR *Name) const;                    // 0x10dfd0

    const INT *bTranslatesKeys;                                     // 0x08, AEPlayerController's translateMagmaKeys
    const FString *Command;                                         // 0x0c
};

// The menus' number of each key of the engine, -1 for one they have no use for.
extern INT GMenuKeys[256];                                          // 0x111f9590

#endif // CAMPAIGN_MENUS_MENU_KEY_EVENT_H
