// ase_server.cpp -- the server reporting library for The All-Seeing Eye
//
// Built by Visual C++ 5 with /O2 /G6. The functions stand in the order of the game file. The code
// of AseWriteServer and AseUpdate depends on the rest of the file: alone, both differ.

#include <string.h>

#include "ase_server.h"

enum {
    ASE_PORT_OFFSET = 123,          // from the game's port to the one that answers the browser
    ASE_MASTER_PORT = 27900,
    ASE_SOCKET_TRIES = 8,
    ASE_BIND_TRIES = 64,
    ASE_MODE_TRIES = 8,
    ASE_RESOLVE_TRIES = 2,
    ASE_FIRST_HEARTBEAT = 15000     // milliseconds
};

// AseStop: closes the socket if the library is running.
void AseStop()
{
    if (GAseRunning) {
        closesocket(GAseSocket);
    }
    GAseRunning = 0;
}

// A pseudo-random number from 0 to 32767.
inline int AseRandom()
{
    GAseSeed = GAseSeed * 214013 + 2531011;
    return (GAseSeed >> 16) & 0x7fff;
}

// The first address of a host, or INADDR_NONE.
inline unsigned long AseResolve(const char *Name)
{
    hostent *Host = gethostbyname(Name);
    if (Host) {
        return *(unsigned long *)Host->h_addr_list[0];
    }
    return INADDR_NONE;
}

// AseStart: opens the socket on a free port and finds the master servers.
int AseStart(int Port, int bHeartbeat, const char *Address, int QueryPort, const char *Game,
    unsigned int KeyLow, unsigned int KeyHigh)
{
    unsigned long NonBlocking = 1;
    int BindTries = ASE_BIND_TRIES;
    int SocketTries = ASE_SOCKET_TRIES;
    int ModeTries = ASE_MODE_TRIES;
    sockaddr_in Local;
    int Index;
    int Byte;

    if (GAseRunning) {
        closesocket(GAseSocket);
    }
    GAseRunning = 0;

    memset(&Local, 0, sizeof(Local));
    Local.sin_family = AF_INET;
    Local.sin_addr.s_addr = INADDR_ANY;
    if (Address) {
        unsigned long Given = inet_addr(Address);
        if (Given != INADDR_NONE) {
            Local.sin_addr.s_addr = Given;
        }
    }
    GAsePort = Port;
    if (Game) {
        strncpy(GAseGame, Game, sizeof(GAseGame) - 1);
        GAseGame[sizeof(GAseGame) - 1] = 0;
        GAseKeyLow = KeyLow;
        GAseKeyHigh = KeyHigh;
    }
    if (!QueryPort) {
        QueryPort = Port + ASE_PORT_OFFSET;
    }
    GAseQueryPort = QueryPort;
    Local.sin_port = htons(QueryPort);
    GAseRunning = 0;

    // Every column of the key table is a permutation of the 256 byte values.
    for (Index = 0; Index < ASE_KEYS; Index++) {
        GAseKeyTable[Index].Words[0] = GAseKeyTable[Index].Words[1] = Index * 0x01010101;
    }
    for (Index = 0; Index < ASE_KEYS; Index++) {
        for (Byte = 0; Byte < ASE_KEY_SIZE; Byte++) {
            int Other = Index + AseRandom() % (ASE_KEYS - Index);
            unsigned char Kept = GAseKeyTable[Index].Bytes[Byte];
            GAseKeyTable[Index].Bytes[Byte] = GAseKeyTable[Other].Bytes[Byte];
            GAseKeyTable[Other].Bytes[Byte] = Kept;
        }
    }

    while ((GAseSocket = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET) {
        if (!--SocketTries) {
            GAseError = "socket failed";
            return 0;
        }
    }
    // Tries the ports from the wanted one up, and half way again without the given address.
    while (bind(GAseSocket, (sockaddr *)&Local, sizeof(Local))) {
        GAseQueryPort++;
        Local.sin_port = htons(GAseQueryPort);
        if (BindTries == ASE_BIND_TRIES / 2 && Local.sin_addr.s_addr) {
            GAseQueryPort = Port + ASE_PORT_OFFSET;
            Local.sin_addr.s_addr = INADDR_ANY;
        }
        if (!--BindTries) {
            closesocket(GAseSocket);
            GAseError = "bind failed";
            return 0;
        }
    }
    GAseBlocking = 0;
    while (ioctlsocket(GAseSocket, FIONBIO, &NonBlocking)) {
        if (!--ModeTries) {
            GAseBlocking = 1;
            break;
        }
    }

    if (bHeartbeat) {
        int bFound = 0;
        memset(&GAseMaster, 0, sizeof(GAseMaster));
        GAseMaster.sin_family = GAseMaster2.sin_family = AF_INET;
        GAseMaster.sin_port = GAseMaster2.sin_port = htons(ASE_MASTER_PORT);
        for (Index = 0; !bFound && Index < ASE_RESOLVE_TRIES; Index++) {
            GAseMaster.sin_addr.s_addr = AseResolve("master.udpsoft.com");
            bFound = GAseMaster.sin_addr.s_addr != INADDR_NONE;
        }
        GAseMaster2.sin_addr.s_addr = AseResolve("master2.udpsoft.com");
        GAseFallback = 0;
        if (!bFound) {
            bFound = 1;
            GAseFallback = 1;
            GAseMaster.sin_addr.s_addr = inet_addr("195.156.109.234");
        }
        GAseHeartbeatDelay = ASE_FIRST_HEARTBEAT;
        // NOTE: never true since the fixed address above counts as found.
        if (!bFound) {
            closesocket(GAseSocket);
            GAseError = "unable to resolve master address";
            return 0;
        }
    }
    GAseHeartbeat = bHeartbeat;
    GAseRunning = 1;
    return 1;
}

// AseStart: the short form, with the default address, query port, game name and key.
int AseStart(int Port, int bHeartbeat, const char *Address)
{
    return AseStart(Port, bHeartbeat, Address, 0, 0, 0, 0);
}

// AseStart: the form without a game name.
int AseStart(int Port, int bHeartbeat, const char *Address, int QueryPort)
{
    return AseStart(Port, bHeartbeat, Address, QueryPort, 0, 0, 0);
}

// AseStart: the form without an address.
int AseStart(int Port, int bHeartbeat)
{
    return AseStart(Port, bHeartbeat, 0, 0, 0, 0, 0);
}

enum { ASE_MAX_DIGITS = 16 };

// WriteNumber: writes a number in decimal and returns its length.
inline int WriteNumber(char *Out, int Value)
{
    char Digits[ASE_MAX_DIGITS];
    char *End = Digits + ASE_MAX_DIGITS;
    char *First = End;
    char *Start = Out;
    int bNegative = 0;
    if (Value < 0) {
        Value = -Value;
        bNegative = 1;
    }
    while (Value >= 10) {
        *--First = Value % 10 + '0';
        Value /= 10;
    }
    *--First = Value + '0';
    if (bNegative) {
        *--First = '-';
    }
    while (First != End) {
        *Out++ = *First++;
    }
    return Out - Start;
}

// WriteText: writes at most Left characters of a text and returns their number.
inline int WriteText(char *Out, const char *Text, int Left)
{
    char *Start = Out;
    while (Left-- && *Text) {
        *Out++ = *Text++;
    }
    return Out - Start;
}

// AseWriteServer: writes the fields of the server itself into the reply. Each field starts with a
// byte that counts itself and the text.
void AseWriteServer(const char *Name, const char *GameType, const char *Map, const char *Version,
    int bPassword, int Players, int MaxPlayers)
{
    char *Size = GAseWrite;
    char *Out = GAseWrite + 1;
    if (Out > GAseWriteLimit) {
        return;
    }
    if (Name) {
        Out += WriteText(Out, Name, ASE_MAX_TEXT);
    }
    *Size = Out - Size;
    Size = Out++;
    if (GameType) {
        Out += WriteText(Out, GameType, ASE_MAX_TEXT);
    }
    *Size = Out - Size;
    Size = Out++;
    if (Map) {
        Out += WriteText(Out, Map, ASE_MAX_TEXT);
    }
    *Size = Out - Size;
    Size = Out++;
    if (Version) {
        Out += WriteText(Out, Version, ASE_MAX_TEXT);
    }
    *Size = Out - Size;
    Size = Out++;
    Out += WriteNumber(Out, bPassword);
    *Size = Out - Size;
    Size = Out++;
    Out += WriteNumber(Out, Players);
    *Size = Out - Size;
    Size = Out++;
    Out += WriteNumber(Out, MaxPlayers);
    *Size = Out - Size;
    GAseWrite = Out;
}

// AseWriteRule: the name and the value of one rule in an answer to a game browser. Each text
// follows a byte that counts itself and the text.
void AseWriteRule(const char *Name, const char *Value)
{
    int Left;
    char *Size = GAseWrite;
    char *Out = GAseWrite + 1;
    if (Out > GAseWriteLimit) {
        return;
    }
    Left = ASE_MAX_TEXT;
    while (*Name && Left--) {
        *Out++ = *Name++;
    }
    *Size = Out - Size;
    Size = Out++;
    Left = ASE_MAX_TEXT;
    while (*Value && Left--) {
        *Out++ = *Value++;
    }
    *Size = Out - Size;
    GAseWrite = Out;
}

// The fields a player has in the reply, by the bits of the byte ahead of them.
enum {
    ASE_PLAYER_NAME = 1,
    ASE_PLAYER_TEAM = 2,
    ASE_PLAYER_SKIN = 4,
    ASE_PLAYER_SCORE = 8,
    ASE_PLAYER_PING = 16,
    ASE_PLAYER_TIME = 32
};

// AseWritePlayer: writes one player into the reply. A null pointer leaves its field out.
void AseWritePlayer(const char *Name, const char *Team, const char *Skin, const char *Score,
    const char *Ping, const char *Time)
{
    char *Flags = GAseWrite;
    char *Out = GAseWrite + 1;
    int Fields = 0;
    if (Out > GAseWriteLimit) {
        return;
    }
    if (Name) {
        Fields |= ASE_PLAYER_NAME;
        char *Size = Out++;
        int Left = ASE_MAX_TEXT;
        while (*Name && Left--) {
            *Out++ = *Name++;
        }
        *Size = Out - Size;
    }
    if (Team) {
        Fields |= ASE_PLAYER_TEAM;
        char *Size = Out++;
        int Left = ASE_MAX_TEXT;
        while (*Team && Left--) {
            *Out++ = *Team++;
        }
        *Size = Out - Size;
    }
    if (Skin) {
        Fields |= ASE_PLAYER_SKIN;
        char *Size = Out++;
        int Left = ASE_MAX_TEXT;
        while (*Skin && Left--) {
            *Out++ = *Skin++;
        }
        *Size = Out - Size;
    }
    if (Score) {
        Fields |= ASE_PLAYER_SCORE;
        char *Size = Out++;
        int Left = ASE_MAX_TEXT;
        while (*Score && Left--) {
            *Out++ = *Score++;
        }
        *Size = Out - Size;
    }
    if (Ping) {
        Fields |= ASE_PLAYER_PING;
        char *Size = Out++;
        int Left = ASE_MAX_TEXT;
        while (*Ping && Left--) {
            *Out++ = *Ping++;
        }
        *Size = Out - Size;
    }
    if (Time) {
        Fields |= ASE_PLAYER_TIME;
        char *Size = Out++;
        int Left = ASE_MAX_TEXT;
        while (*Time && Left--) {
            *Out++ = *Time++;
        }
        *Size = Out - Size;
    }
    if (Fields) {
        *Flags = Fields;
        GAseWrite = Out;
    }
}

enum {
    ASE_LONGEST_PING = 20,          // one byte more than the longest ping that is answered
    ASE_REPLY_LIMIT = 6144,         // the writers above add nothing beyond it
    ASE_DATAGRAM_SIZE = 1364,       // a reply this long goes out in parts
    ASE_SEQUENCE_SIZE = 4,          // the sequence number behind each part
    ASE_HEADER_SIZE = 4,            // "EYE" and the number of the part, from '1'
    ASE_PART_LIMIT = ASE_DATAGRAM_SIZE - ASE_SEQUENCE_SIZE,
    ASE_PART_STEP = ASE_PART_LIMIT - ASE_HEADER_SIZE,
    ASE_MAX_GAME = 500,
    ASE_CHALLENGE_SIZE = 8,
    ASE_LONGEST_DELAY = 1800000,    // milliseconds, as the two below
    ASE_FALLBACK_DELAY = 120000,
    ASE_DAY = 86400000
};

// WriteGame: writes the name of the game and returns its length.
inline int WriteGame(char *Out)
{
    char *Start = Out;
    const char *Text = GAseGame;
    while (*Text) {
        *Out++ = *Text++;
    }
    return Out - Start;
}

// AseSendHeartbeat: tells the master servers, when a report is due, that the server is there.
inline void AseSendHeartbeat(SOCKET Socket, int Port)
{
    char Text[128];
    int Now;
    int Length;

    if (!GAseRunning || Socket == INVALID_SOCKET) {
        return;
    }
    Now = GetTickCount();
    if (!GAseNextHeartbeat) {
        GAseNextHeartbeat = Now;
    }
    if (Now - GAseNextHeartbeat < 0) {
        return;
    }
    Text[0] = '\\';
    Text[1] = 'h';
    Text[2] = 'b';
    Text[3] = '\\';
    Length = WriteNumber(Text + 4, Port) + 4;
    Text[Length++] = '\\';
    Length += WriteGame(Text + Length);
    if (GAseSocket != INVALID_SOCKET) {
        Socket = GAseSocket;
    }
    GAseNextHeartbeat = Now + GAseHeartbeatDelay;
    if (GAseHeartbeatDelay < ASE_LONGEST_DELAY) {
        GAseHeartbeatDelay <<= 1;
    }
    if (GAseFallback && GAseHeartbeatDelay == ASE_FALLBACK_DELAY) {
        GAseNextHeartbeat = Now + ASE_DAY;
    }
    if (GAseMaster2.sin_addr.s_addr != INADDR_NONE) {
        sendto(Socket, Text, Length, 0, (sockaddr *)&GAseMaster2, sizeof(GAseMaster2));
    }
    sendto(Socket, Text, Length, 0, (sockaddr *)&GAseMaster, sizeof(GAseMaster));
}

// AseUpdate: answers the queries that have come and reports to the master servers.
int AseUpdate()
{
    int FromLength = sizeof(sockaddr_in);
    sockaddr_in From;
    int Size;

    if (!GAseRunning) {
        GAseError = "not initialized";
        return 0;
    }
    if (GAseBlocking) {
        fd_set Waiting;
        timeval Limit;
        Limit.tv_sec = 0;
        Limit.tv_usec = 0;
        Waiting.fd_array[0] = GAseSocket;
        Waiting.fd_count = 1;
        if (select(GAseSocket + 1, &Waiting, 0, 0, &Limit) <= 0) {
            return 1;
        }
    }
    while ((Size = recvfrom(GAseSocket, GAsePacket, ASE_PACKET_SIZE, 0, (sockaddr *)&From,
        &FromLength)) > 0) {
        if (GAsePacket[0] == 'p' && Size < ASE_LONGEST_PING && GAseHeartbeat) {
            GAsePacket[0] = 'P';
            sendto(GAseSocket, GAsePacket, Size, 0, (sockaddr *)&From, FromLength);
        } else if (GAsePacket[0] == 's') {
            // The server's state: the game and its port, then what the game itself writes.
            GAsePacket[0] = 'E';
            GAsePacket[1] = 'Y';
            GAsePacket[2] = 'E';
            GAsePacket[3] = '1';
            char *Field = GAsePacket + 4;
            char *Out = GAsePacket + 5;
            Out += WriteGame(Out);
            int Port = GAsePort;
            *Field = Out - Field;
            Field = Out++;
            Out += WriteNumber(Out, Port);
            *Field = Out - Field;
            GAseWrite = Out;
            GAseWriteLimit = GAsePacket + ASE_REPLY_LIMIT;
            AseReportServer();
            AseReportRules();
            *GAseWrite = 1;
            GAseWrite++;
            AseReportPlayers();
            Size = GAseWrite - GAsePacket;
            if (Size < ASE_DATAGRAM_SIZE) {
                sendto(GAseSocket, GAsePacket, Size, 0, (sockaddr *)&From, FromLength);
            } else {
                // The sequence number takes the place of the bytes behind a part while it is sent.
                // The next part's header goes over the end of the part just sent.
                char *Part = GAsePacket;
                GAseSequence += From.sin_addr.s_addr + GAseNextHeartbeat + 11;
                int Left = Size;
                while (Left > ASE_HEADER_SIZE) {
                    int Length = Left < ASE_PART_LIMIT ? Left : ASE_PART_LIMIT;
                    int Kept = *(int *)(Part + Length);
                    *(int *)(Part + Length) = GAseSequence;
                    sendto(GAseSocket, Part, Length + ASE_SEQUENCE_SIZE, 0, (sockaddr *)&From,
                        FromLength);
                    *(int *)(Part + Length) = Kept;
                    Left -= ASE_PART_STEP;
                    Part[ASE_PART_STEP + 3] = Part[3] + 1;
                    Part += ASE_PART_STEP;
                    Part[0] = 'E';
                    Part[1] = 'Y';
                    Part[2] = 'E';
                    // A last part without text still goes out, with a zero byte.
                    if (Left == ASE_HEADER_SIZE) {
                        Left = ASE_HEADER_SIZE + 1;
                        Part[4] = 0;
                    }
                }
            }
        } else if (GAsePacket[0] == 'g') {
            Size = WriteText(GAsePacket + 1, GAseGame, ASE_MAX_GAME) + 1;
            GAsePacket[0] = 'G';
            sendto(GAseSocket, GAsePacket, Size, 0, (sockaddr *)&From, FromLength);
        } else if (GAsePacket[0] == 'v' && Size == ASE_CHALLENGE_SIZE + 1
            && !memcmp(&From.sin_addr, &GAseMaster.sin_addr, 3)) {
            // A challenge from the master server's network (three bytes of the address are
            // compared), answered with its hash under the game's key.
            unsigned int Low = GAseKeyLow;
            unsigned int High = GAseKeyHigh;
            unsigned char *Challenge = (unsigned char *)GAsePacket + 1;
            const unsigned int *Words = GAseKeyTable[0].Words;
            int Index;
            for (Index = 0; Index < ASE_CHALLENGE_SIZE; Index++) {
                unsigned int Entry = ((Low & 0xff) ^ *Challenge++) * 2;
                unsigned int Old = Low;
                Low = (Low >> 8) ^ (Words[Entry] ^ ((High << 24) + GAseKeyAdd1));
                High = (High >> 8) ^ (Words[Entry + 1] ^ ((Old << 24) + GAseKeyAdd2));
            }
            unsigned int Answer = High + Low;
            GAsePacket[1] = Answer;
            Answer >>= 8;
            GAsePacket[2] = Answer;
            Answer >>= 8;
            GAsePacket[3] = Answer;
            Answer >>= 8;
            GAsePacket[4] = Answer;
            GAsePacket[0] = 'V';
            sendto(GAseSocket, GAsePacket, 5, 0, (sockaddr *)&From, FromLength);
        }
    }
    if (GAseHeartbeat) {
        AseSendHeartbeat(GAseSocket, GAseQueryPort);
    }
    return 1;
}
