// versus_level_voice_data.cpp -- the level's access to the voice data of its network driver
//
// The voice chat code of DS\DSAudioVoice.cpp reads and writes its messages through these two.
#include "versus_build.h"
#include "unreal_types.h"

class UnkConnection;

// The connection to the server. The name is the one its recorded functions use.
class UnnamedClass_10ea50 {
public:
    INT AppendString(const void *Src, INT Len);
};

// The network driver. The name is the one its recorded functions use.
class UnnamedNetOwner {
public:
    INT __stdcall UnkFunc_109ef430(const void *Src, INT Len, UnkConnection *Sender);
    DWORD Read(BYTE *Dest, INT Len);

    BYTE                 unk_0[0x38];
    UnnamedClass_10ea50 *ServerConnection;
};

// guess: the level. The method names are invented.
class ULevel {
public:
    INT SendVoiceData(const BYTE *Data, INT Count);
    DWORD ReceiveVoiceData(BYTE *Data, INT Count);

    BYTE             unk_0[0xec];
    UnnamedNetOwner *NetDriver;
};

// Passes a message on to the players. guess: the last parameter is the connection it came from.
inline INT ForwardVoice(UnnamedNetOwner *Driver, const BYTE *Data, INT Count,
                        UnnamedClass_10ea50 *Sender)
{
    return Driver->UnkFunc_109ef430(Data, Count, (UnkConnection *)Sender);
}

// Hands a message to the server, when there is a connection to one.
inline INT AppendVoice(UnnamedClass_10ea50 *Connection, const BYTE *Data, INT Count)
{
    if (Connection)
        return Connection->AppendString(Data, Count);
    return 0;
}

// ULevel::SendVoiceData
// A client hands the data to its server connection; the server passes it on to the players.
INT ULevel::SendVoiceData(const BYTE *Data, INT Count)
{
    UnnamedNetOwner *Driver = NetDriver;
    if (!Driver)
        return 0;
    if (!Driver->ServerConnection)
        return ForwardVoice(NetDriver, Data, Count, NetDriver->ServerConnection);
    return AppendVoice(NetDriver->ServerConnection, Data, Count);
}

// ULevel::ReceiveVoiceData
DWORD ULevel::ReceiveVoiceData(BYTE *Data, INT Count)
{
    if (NetDriver)
        return NetDriver->Read(Data, Count);
    return 0;
}

// Scaffolding for the link, not part of the unit.
INT Driver_LevelVoiceData(ULevel *Level, BYTE *Data, INT Count)
{
    INT Total = Level->ReceiveVoiceData(Data, 1);
    Total += Level->ReceiveVoiceData(Data + Total, Count);
    return Total;
}

// Scaffolding for the link, not part of the unit.
INT Driver_LevelSend(ULevel *Level, BYTE *Data, INT Count)
{
    return Level->SendVoiceData(Data, Count);
}
