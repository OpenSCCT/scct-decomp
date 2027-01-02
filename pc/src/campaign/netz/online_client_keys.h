// online_client_keys.h -- the parts of the ubi.com client that handle the CD key
//
// All names are invented.
#ifndef CAMPAIGN_NETZ_ONLINE_CLIENT_KEYS_H
#define CAMPAIGN_NETZ_ONLINE_CLIENT_KEYS_H

#include "online_client_callbacks.h"

// What the menus are told about the CD key.
enum {
    CDKEY_MSG_Failed = 0,                   // guess: the six meanings follow from the error codes
    CDKEY_MSG_Invalid = 1,
    CDKEY_MSG_Refused = 2,
    CDKEY_MSG_NoAnswer = 3,
    CDKEY_MSG_Activated = 4,
    CDKEY_MSG_Waiting = 5
};

// How long the CD key server may take at first, and with the second question. In seconds
enum { CDKEY_FIRST_TIMEOUT = 3, CDKEY_SECOND_TIMEOUT = 6 };

// The name of the game on the CD key server.
extern const char *GOnlineCdKeyGame;                            // 0x110dc794

// Gives the file that keeps the CD key.
void GetAccountsFileName(FString *FileName);                    // 0x20bab0

// Takes the CD key out of that file.
void EraseCdKey();                                              // 0x20ad90

// Unk_10962e20: sends the player with this authorization away. guess: from its use
void Unk_10962e20(const BYTE *Id);

#endif // CAMPAIGN_NETZ_ONLINE_CLIENT_KEYS_H
