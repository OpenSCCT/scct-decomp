// ubi_stats.h -- the part of the ubi.com client that reports statistics (Versus)
#ifndef VERSUS_SERVICE_UBI_STATS_H
#define VERSUS_SERVICE_UBI_STATS_H

// Class and member names are ours.

class FString;

// Where a web address points.
struct FWebAddress {
    ANSICHAR Host[0x400];
    ANSICHAR Path[0x400];
    _WORD Port;
};

// The object at 0x4bc of the client.
class FUbiStats {
public:
    FUbiStats();
    virtual ~FUbiStats();
    FString GetLanguage();
    UBOOL ParseAddress(const ANSICHAR *Address, FWebAddress *Out);

    INT Friend;                    // the last one whose status changed
    INT unk_8[3];                  // the room, the group and the lobby of the player asked for
    TCHAR PlayerName[0x10];        // 0x14
    BYTE unk_34[0x38 - 0x34];
    INT unk_38[3];                 // the room, the group and the lobby of the room asked for
    INT Invite;                    // the invitation that named that room
};

#endif
