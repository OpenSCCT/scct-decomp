// direct_play_user.h -- the engine's side of the DirectPlay session, over which players talk
//
// The strings name DirectPlay. The names of the classes, members and functions are invented.
#ifndef CAMPAIGN_NETZ_DIRECT_PLAY_USER_H
#define CAMPAIGN_NETZ_DIRECT_PLAY_USER_H

#include "observer_list.h"
#include "../../campaign_import_GUID.h"
#include "../../campaign_import_HRESULT.h"

class APlayerController;
class CDirectPlayUser;
class UGameEngine;

typedef TObserverList<CDirectPlayUser *> CDirectPlayUserList;

// The DirectPlay peer with its voice chat: 0xbc bytes (constructor 0x3383c0).
// VIEW: part of the class whose functions stand at 0x336c00-0x339200.
class CDirectPlayPeer {
public:
    virtual ~CDirectPlayPeer();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual HRESULT Init(const GUID &Application, DWORD Port);      // slot 6
    virtual void Close();                                           // slot 7

    bool IsHost();                                                  // 0x336da0
    HRESULT Host(const TCHAR *Name, INT Option1, INT Option2, INT Option3, INT Option4);    // 0x336af0
    HRESULT Connect(const TCHAR *Address, INT Option1, INT Option2);    // 0x336f00
    HRESULT HostVoice(void *Window, INT Option1, INT Player, GUID Compression, INT Option2);    // 0x339020
    HRESULT ConnectVoice(void *Window, INT Option1, INT Player, INT Option2);   // 0x3389b0
    HRESULT StartVoice(INT Option1, INT Option2);                   // 0x338640
    HRESULT TestVoice(void *Window, UBOOL bAsk);                    // 0x338550
    HRESULT Update(INT *Dropped);                                   // 0x4fbb40

    void AddUser(CDirectPlayUser *User);                            // 0x1e7900
    void RemoveUser(CDirectPlayUser *User);                         // 0x1e7940

    INT unk_4[7];
    CDirectPlayUserList Listeners;                                  // 0x20
    INT unk_2c;
    CDirectPlayUserList Users;                                      // 0x30
};

CDirectPlayPeer *CreateDirectPlayPeer();                            // 0x338410
CDirectPlayPeer *GetDirectPlayPeer();                               // 0x338440
void DestroyDirectPlayPeer();                                       // 0x338450

// What the engine does when something happens in the session (table 0x110db8a0).
class CDirectPlayUser {
public:
    CDirectPlayUser();
    ~CDirectPlayUser() {}
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(INT, INT, INT);
    virtual void Connected(INT Option1, INT Option2);               // slot 2
    virtual void VirtualSlot3(INT, INT, INT);
    virtual bool VirtualSlot4(INT, INT, INT, INT);
    virtual void VoiceConnected();                                  // slot 5
    virtual void VirtualSlot6(INT);
    virtual void VirtualSlot7(INT, INT);
    virtual void VirtualSlot8(INT);
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void Speaking(DWORD Level, INT Option);                 // slot 16
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void SetTime(FLOAT NewTime);                            // slot 19

    void Close();                                                   // 0x1e7320
    void Tick();                                                    // 0x1e73a0
    HRESULT Host(const TCHAR *Name, INT Option, const GUID &Compression);   // 0x1e75e0
    HRESULT TestVoice(UBOOL bAsk);                                  // 0x1e76f0
    HRESULT Join(const TCHAR *Url, INT InPlayer);                   // 0x1e7aa0

    bool               bVoice;      // 0x04
    INT                Player;      // 0x08
    DWORD              NoiseDelay;  // 0x0c, frames until the voice makes a noise again
    FLOAT              Time;        // 0x10
    INT                unk_14;
    UGameEngine       *Engine;      // 0x18
    APlayerController *Controller;  // 0x1c
};

CDirectPlayUser *CreateDirectPlayUser();                            // 0x1e79a0
void DestroyDirectPlayUser();                                       // 0x1e7a50
const TCHAR *GetDirectPlayErrorText(HRESULT Error);                 // 0x1e7460

#endif // CAMPAIGN_NETZ_DIRECT_PLAY_USER_H
