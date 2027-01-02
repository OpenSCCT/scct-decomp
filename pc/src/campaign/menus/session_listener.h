// session_listener.h -- what the pages that wait for the cooperative session have in common
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_SESSION_LISTENER_H
#define CAMPAIGN_MENUS_SESSION_LISTENER_H

#include "match_settings.h"

// What the session tells its listener.
enum ESessionEvent {
    SESSION_Left = 3,
    SESSION_Joined = 4                              // or the attempt failed
};

// UGameEngine::netRole
enum ENetRole {
    NETROLE_None,
    NETROLE_Host,
    NETROLE_Client
};

// The session calls the methods of one such object. Vtable at VA 0x110defc4.
class CSessionListener {
public:
    virtual void OnSessionEvent(INT Event) {}       // 0x221ae0
    virtual void OnPlayerAdded(INT Player) {}       // 0x221af0
    virtual void OnPlayerRemoved(INT Player) {}     // 0x221b00
    virtual void OnPlayersChanged() {}              // 0x221b10
    virtual void OnSessionEnded() {}                // 0x221b20
};

void SetSessionListener(CSessionListener *Listener);            // 0x61f00
void RemoveSessionListener(CSessionListener *Listener);         // 0x61f90
UBOOL JoinSession(const FMatchSettings *Settings);              // 0x5fee0
UBOOL IsInSession();                                            // 0x5b8a0
void SetSessionPassword(const TCHAR *Password);                 // 0x5b800

// What the program was started for, or what ended the last session. 0 is nothing.
enum {
    REQUEST_Banned = 1,
    REQUEST_HostLan = 101,
    REQUEST_HostOnline = 104,
    REQUEST_JoinOnline = 106
};
INT GetSessionRequest();                                        // 0x5b870
FMatchSettings *GetRequestedSettings();                         // 0x5b830
extern INT GSessionRequest;                                     // 0x1122de44

#endif // CAMPAIGN_MENUS_SESSION_LISTENER_H
