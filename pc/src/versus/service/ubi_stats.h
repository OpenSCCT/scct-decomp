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

// The three numbers by which the service knows a room.
struct FUbiRoomKey {
    INT Room;
    INT Group;
    INT Lobby;
};

// The object at 0x4bc of the client.
class FUbiStats {
public:
    FUbiStats();
    virtual ~FUbiStats();
    FString GetLanguage();
    UBOOL ParseAddress(const ANSICHAR *Address, FWebAddress *Out);

    INT Friend;                    // the last one whose status changed
    FUbiRoomKey FriendRoom;        // where the player asked for is
    TCHAR PlayerName[0x10];        // 0x14
    INT UpdatedInvite;             // the last invitation that changed
    FUbiRoomKey InviteRoom;        // the room asked for
    INT Invite;                    // the invitation that named that room
};

#endif
