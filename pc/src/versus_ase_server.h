// versus_ase_server.h -- state of the server reporting library for The All-Seeing Eye
//
// The library answers the queries of the game browser of udpsoft.com, whose host names it holds.
// Every name in it is invented. The socket functions are declared as the retail calls show them:
// all but GetTickCount go through the linker's import thunks.
#ifndef VERSUS_ASE_SERVER_H
#define VERSUS_ASE_SERVER_H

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

enum { ASE_PACKET_SIZE = 4096, ASE_MAX_TEXT = 254 };

extern int GAseRunning;       // the socket is open
extern SOCKET GAseSocket;
extern char *GAseWrite;       // the end of the reply so far
extern char *GAseWriteLimit;

int AseStart(int Port, int bHeartbeat, const char *Address, int QueryPort, const char *Game,
    unsigned int KeyLow, unsigned int KeyHigh);

#endif
