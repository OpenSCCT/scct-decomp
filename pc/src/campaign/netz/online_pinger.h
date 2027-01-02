// online_pinger.h -- the object that times the hosts of the listed rooms with ICMP echoes
//
// All names are invented.
#ifndef CAMPAIGN_NETZ_ONLINE_PINGER_H
#define CAMPAIGN_NETZ_ONLINE_PINGER_H

#include "../../unreal_types.h"
#include "../core/windows_sockets.h"

enum {
    PING_Unknown = 1000,                    // milliseconds: also how long an answer may take
    PING_MaxAttempts = 3
};

// What is known of the way to one host.
struct FOnlinePing {
    void SetAddress(const char *InAddress);                     // 0x21a720

    INT Ping;                               // 0x0: milliseconds
    INT NumFailures;                        // 0x4
    DWORD SendTime;                         // 0x8
    _WORD Sequence;                         // 0xc: of the echo under way, or 0
    char Address[0x10];                     // 0xe
};

// An answer that came in.
struct FOnlinePingReply {
    DWORD SendTime;
    DWORD ReceiveTime;
    _WORD Sequence;
};

class COnlinePinger {
public:
    COnlinePinger();                                            // 0x21a5c0
    ~COnlinePinger();                                           // 0x21a5e0
    void Restart();                                             // 0x205820
    void Send(FOnlinePing *Ping);                               // 0x21a390
    void Check(FOnlinePing *Ping);                              // 0x21a4a0
    SOCKET Open();                                              // 0x21a570
    bool Receive();                                             // 0x21a5f0

    // Starts over for the next turn. guess: that it was a method
    void BeginRound()
    {
        NumReplies = 0;
        NumSendsLeft = 5;
    }

    SOCKET Socket;                          // 0x0
    FOnlinePingReply Replies[20];           // 0x4
    INT NumReplies;                         // 0xf4
    INT NumSendsLeft;                       // 0xf8: before the next restart
};

#endif // CAMPAIGN_NETZ_ONLINE_PINGER_H
