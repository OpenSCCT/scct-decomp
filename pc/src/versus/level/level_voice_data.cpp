// level_voice_data.cpp -- the level's access to the voice data of its network driver
//
// The voice chat code of DS\DSAudioVoice.cpp reads and writes its messages through these two.
#include "../net/net_driver.h"
#include "../net/net_connection.h"

// guess: the level. The method names are invented.
class ULevel {
public:
    INT SendVoiceData(const BYTE *Data, INT Count);
    DWORD ReceiveVoiceData(BYTE *Data, INT Count);

    BYTE             unk_0[0xec];
    UNetDriver      *NetDriver;
};

// UNetDriver::RelayVoice as retail calls it from here: the linker gave it a convention with every
// argument on the stack, which __stdcall stands for.
class UnnamedNetOwner {
public:
    INT __stdcall RelayVoice(const void *Data, INT Count, UNetConnection *Sender);
};

// Passes a message on to the players, from the player at this machine or from a connection.
inline INT ForwardVoice(UNetDriver *Driver, const BYTE *Data, INT Count, UNetConnection *Sender)
{
    return ((UnnamedNetOwner *)Driver)->RelayVoice(Data, Count, Sender);
}

// Hands a message to the server, when there is a connection to one.
inline INT AppendVoice(UNetConnection *Connection, const BYTE *Data, INT Count)
{
    if (Connection)
        return Connection->SendVoice(Data, Count);
    return 0;
}

// ULevel::SendVoiceData
// A client hands the data to its server connection; the server passes it on to the players.
INT ULevel::SendVoiceData(const BYTE *Data, INT Count)
{
    UNetDriver *Driver = NetDriver;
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
        return NetDriver->ReadVoice(Data, Count);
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
