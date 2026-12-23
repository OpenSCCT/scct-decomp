// versus_ase_server.h -- state of the server reporting library for The All-Seeing Eye
//
// The library answers the queries of the game browser of udpsoft.com, whose host names it holds.
// The library's own names are all invented. The Windows functions are declared as the retail calls
// show them: all but GetTickCount go through the linker's import thunks.
#ifndef VERSUS_ASE_SERVER_H
#define VERSUS_ASE_SERVER_H

enum { ASE_PACKET_SIZE = 4096, ASE_BUFFER_SIZE = 8192, ASE_MAX_TEXT = 254 };
enum { ASE_KEYS = 256, ASE_KEY_SIZE = 8 };

typedef unsigned int SOCKET;

struct sockaddr {
    unsigned short sa_family;
    char sa_data[14];
};

struct sockaddr_in {
    short sin_family;
    unsigned short sin_port;
    unsigned long sin_addr;
    char sin_zero[8];
};

struct hostent {
    char *h_name;
    char **h_aliases;
    short h_addrtype;
    short h_length;
    char **h_addr_list;
};

struct fd_set {
    unsigned int fd_count;
    SOCKET fd_array[64];
};

struct timeval {
    long tv_sec;
    long tv_usec;
};

enum { INVALID_SOCKET = -1, INADDR_NONE = -1 };
enum { AF_INET = 2, SOCK_DGRAM = 2, INADDR_ANY = 0 };
enum { FIONBIO = 0x8004667e };

// An entry of the table that hashes a challenge: shuffled by bytes, looked up by words.
union FAseKey {
    unsigned char Bytes[ASE_KEY_SIZE];
    unsigned int Words[2];
};

extern "C" {
SOCKET __stdcall socket(int Family, int Type, int Protocol);
int __stdcall closesocket(SOCKET Socket);
int __stdcall bind(SOCKET Socket, const sockaddr *Address, int Length);
int __stdcall ioctlsocket(SOCKET Socket, long Command, unsigned long *Argument);
int __stdcall select(int Count, fd_set *Read, fd_set *Write, fd_set *Except,
    const timeval *Timeout);
int __stdcall recvfrom(SOCKET Socket, char *Buffer, int Length, int Flags, sockaddr *From,
    int *FromLength);
int __stdcall sendto(SOCKET Socket, const char *Buffer, int Length, int Flags,
    const sockaddr *To, int ToLength);
unsigned short __stdcall htons(unsigned short Value);
unsigned long __stdcall inet_addr(const char *Text);
hostent *__stdcall gethostbyname(const char *Name);
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
}

// Initialized data, in the order the game file holds it.
extern SOCKET GAseSocket;           // INVALID_SOCKET until the first start
extern int GAseHeartbeatDelay;      // milliseconds, doubled after each report
extern char GAseGame[32];           // "scct" unless the start names another game
extern unsigned int GAseKeyLow;     // the game's key for the challenge of a master server
extern unsigned int GAseKeyHigh;
extern const char *GAseError;       // what the last failed call tripped over
extern int GAseSeed;                // state of the random numbers that shuffle the key table

// Read-only data.
extern const unsigned int GAseKeyAdd1;  // what the hash of a challenge adds to its low half
extern const unsigned int GAseKeyAdd2;  // and to its high half

extern int GAseSequence;            // tells the parts of one long reply from those of another
extern char GAsePacket[ASE_BUFFER_SIZE];
extern int GAseHeartbeat;           // the server reports to the master servers
extern int GAsePort;                // the game's own port
extern char *GAseWrite;             // the end of the reply so far
extern FAseKey GAseKeyTable[ASE_KEYS];
extern sockaddr_in GAseMaster;
extern sockaddr_in GAseMaster2;
extern int GAseQueryPort;           // the port that answers the browser
extern char *GAseWriteLimit;
extern int GAseRunning;             // the socket is open
extern int GAseFallback;            // the first master server is known by its address only
extern int GAseNextHeartbeat;       // tick count at which the next report is due
extern int GAseBlocking;            // the socket could not be made non-blocking

//
// versus_ase_server.cpp
//
void AseStop();
int AseStart(int Port, int bHeartbeat, const char *Address, int QueryPort, const char *Game,
    unsigned int KeyLow, unsigned int KeyHigh);
int AseStart(int Port, int bHeartbeat, const char *Address);
void AseWriteServer(const char *Name, const char *GameType, const char *Map, const char *Version,
    int bPassword, int Players, int MaxPlayers);
void AseWriteRule(const char *Name, const char *Value);
void AseWritePlayer(const char *Name, const char *Team, const char *Skin, const char *Score,
    const char *Ping, const char *Time);
int AseUpdate();

// The game's part of a reply: it calls the writers above.
void AseReportServer();
void AseReportRules();
void AseReportPlayers();

#endif
