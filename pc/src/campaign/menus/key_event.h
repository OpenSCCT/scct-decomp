// key_event.h -- what the menus of a running game know about a key
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_KEY_EVENT_H
#define CAMPAIGN_MENUS_KEY_EVENT_H

#include "../core/app_strings.h"
#include "../core/containers.h"
#include "../magma/handlers.h"

// The pages of a running game get the command that the player has bound to the key as well.
struct FBoundKeyEvent : public magma::KeyEvent {
    INT unk_8;
    const FString *Command;                         // 0x0c

    UBOOL IsCommand(const TCHAR *Name) const { return appStricmp(**Command, Name) == 0; }       // 0x22ce40
};

#endif // CAMPAIGN_MENUS_KEY_EVENT_H
