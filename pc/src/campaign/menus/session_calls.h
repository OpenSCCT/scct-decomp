// session_calls.h -- what the menus ask of the cooperative session over the network
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_SESSION_CALLS_H
#define CAMPAIGN_MENUS_SESSION_CALLS_H

#include "../core/containers.h"

// The address of the session to host or to join, once it is known, and what to do with it.
struct FSessionAddress;

class UGameEngine;

UBOOL IsSessionInvited();                                       // 0x5b7f0
UBOOL IsSessionRequested();                                     // 0x5b860
UBOOL IsCoopSessionRunning();                                   // 0x5d1c0
void RequestSession(const FSessionAddress *Address, INT Port);  // 0x5d7b0
void StartCoopSession(UGameEngine *Engine, UBOOL bClient);      // 0x63fe0
void EndCoopSession(UBOOL bReleaseSockets);                     // 0x61220

// The online service of the cooperative game.
bool IsOnlineServiceActive();                                   // 0x1a41c0
bool LeaveOnlineService();                                      // 0x1a4020

extern UBOOL GOnlineSession;                                    // 0x111f55dc, the internet instead of the local network

#endif // CAMPAIGN_MENUS_SESSION_CALLS_H
