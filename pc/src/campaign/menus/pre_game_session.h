// pre_game_session.h -- what the menus before a game tell the session that is about to start
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_PRE_GAME_SESSION_H
#define CAMPAIGN_MENUS_PRE_GAME_SESSION_H

#include "../core/containers.h"

// Each function keeps a value for the own player. The last parameter tells whether the partner hears of it at once.
UBOOL SetOwnModel(UBOOL bNewest, UBOOL bSend);                  // 0x5dda0, whether the card has shader model 3
UBOOL SetOwnName(const TCHAR *Name, UBOOL bSend);               // 0x5d8d0
UBOOL SendOwnState(UBOOL bSend);                                // 0x5d910
UBOOL ForgetOtherStations(UBOOL bSend);                         // 0x63030, a guess
UBOOL SetOwnReady(BYTE bReady, UBOOL bSend);                    // 0x5da20
UBOOL SetOwnHost(BYTE bHost, UBOOL bSend);                      // 0x5da80
UBOOL SetOwnNetRole(BYTE NetRole, UBOOL bSend);                 // 0x5dae0
UBOOL SetOwnInvertMouse(BYTE bInvert, BYTE bKnown, UBOOL bSend);        // 0x5db40
UBOOL SetOwnSensitivity(BYTE Sensitivity, UBOOL bSend);         // 0x5dc10
UBOOL SetOwnScreenSize(INT Width, INT Height, UBOOL bSend);     // 0x5dd30
UBOOL SetOwnEquipment(const TArray<INT> &Items, UBOOL bSend);   // 0x5dcc0
UBOOL SetOwnUnk8E(BYTE bNew, UBOOL bSend);                      // 0x5dc70
UBOOL SendOwnPlayer();                                          // 0x5b950

void StopSession(BYTE bWait);                                   // 0x64310, a guess

#endif // CAMPAIGN_MENUS_PRE_GAME_SESSION_H
