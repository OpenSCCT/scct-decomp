// versus_travel_game.h -- the parts of the game the travel listener looks at
#pragma once
#include "versus_travel.h"

extern DWORD _lan_mode;                 // 3: the host checks CD keys

enum { LAN_MODE_CDKEYS = 3 };

// A name the host does not let in; 0x20 bytes.
struct FBannedName {
    TCHAR Name[16];
};

struct FGameServiceClient {
    BYTE                unk_0[0xc80];
    TArray<FBannedName> BannedNames;    // +0xc80
};

class UGameServiceSubsystem : public UEngine {
public:
    virtual void VirtualSlot39();
#define SLOTS(n) virtual void VirtualSlot##n##0(); virtual void VirtualSlot##n##1(); \
    virtual void VirtualSlot##n##2(); virtual void VirtualSlot##n##3(); \
    virtual void VirtualSlot##n##4(); virtual void VirtualSlot##n##5(); \
    virtual void VirtualSlot##n##6(); virtual void VirtualSlot##n##7(); \
    virtual void VirtualSlot##n##8(); virtual void VirtualSlot##n##9();
    SLOTS(4) SLOTS(5) SLOTS(6) SLOTS(7) SLOTS(8) SLOTS(9) SLOTS(10) SLOTS(11) SLOTS(12)
    SLOTS(13) SLOTS(14) SLOTS(15) SLOTS(16) SLOTS(17) SLOTS(18)
    virtual void VirtualSlot190(); virtual void VirtualSlot191(); virtual void VirtualSlot192();
    virtual INT CheckCDKey(FString AuthID);     // +0x304
#undef SLOTS

    BYTE                unk_28[0x8];
    FGameServiceClient *Client;         // +0x30
};

struct UnkType_3923C0 {
    BYTE                   unk_0[0x40];
    UGameServiceSubsystem *GameService;     // +0x40
    BYTE                   unk_44[0xec];
    ULevel                *Level;           // +0x130
};
extern UnkType_3923C0 *unk_3923c0;
