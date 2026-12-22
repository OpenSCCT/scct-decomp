// versus_channel_members_link.cpp -- the actor's channel table, as link context
//
// The link derives the registers a function takes its arguments in from its body.
typedef int INT;
typedef unsigned long DWORD;

class UNetConnection;

class AActorChannelTable {
public:
    void ClearPair(UNetConnection *Connection);

    struct FPair {
        UNetConnection *Connection;
        void           *Channel;
    };
    unsigned char unk_000[0x10c];
    FPair         Pairs[4];             // 0x10c
    unsigned char unk_12c[0x2e8 - 0x12c];
    DWORD         Flags;                // 0x2e8
};

// 0x92180
__declspec(noinline) void AActorChannelTable::ClearPair(UNetConnection *Connection)
{
    if (Flags & 1)
        return;
    for (INT i = 0; i < 4; i++) {
        if (Pairs[i].Connection == Connection) {
            Pairs[i].Connection = 0;
            Pairs[i].Channel = 0;
            return;
        }
    }
}
