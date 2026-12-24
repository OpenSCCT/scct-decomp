// windows_sockets.h -- the structures of the Windows sockets functions that the executable calls
#ifndef CAMPAIGN_CORE_WINDOWS_SOCKETS_H
#define CAMPAIGN_CORE_WINDOWS_SOCKETS_H

typedef unsigned int SOCKET;

// An address, in network byte order. s_addr is all of it at once.
struct in_addr {
    union {
        struct {
            unsigned char s_b1, s_b2, s_b3, s_b4;
        } S_un_b;
        struct {
            unsigned short s_w1, s_w2;
        } S_un_w;
        unsigned long S_addr;
    } S_un;
};
#define s_addr S_un.S_addr

struct sockaddr {
    unsigned short sa_family;
    char sa_data[14];
};

struct sockaddr_in {
    short sin_family;
    unsigned short sin_port;
    in_addr sin_addr;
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

struct WSADATA {
    unsigned short wVersion;
    unsigned short wHighVersion;
    char szDescription[257];
    char szSystemStatus[129];
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char *lpVendorInfo;
};

#endif
