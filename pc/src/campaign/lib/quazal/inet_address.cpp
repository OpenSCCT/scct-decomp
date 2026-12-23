// inet_address.cpp -- functions at file offsets 0x4acf90 to 0x4ad0d0.

#include "queuing_socket_member.h"

// Empty member destructor at VA 0x10dacf90.

// UnkType_10de5500_Member::~UnkType_10de5500_Member
UnkType_10de5500_Member::~UnkType_10de5500_Member()
{
}

// File offset 0x4ad050, VA 0x10dad050: it stores Value, converted to network byte order by htonl,
// in the int at offset 4. The class, method and member names are invented; the offset and the bytes
// are the binary's.

extern "C" __declspec(dllimport) unsigned long __stdcall htonl(unsigned long Value);

class UnkType_10dad050
{
public:
    unsigned long unk_0;
    unsigned long unk_4;

    void Unk_10dad050(unsigned long Value);
};

// UnkType_10dad050::Unk_10dad050
void UnkType_10dad050::Unk_10dad050(unsigned long Value)
{
    unk_4 = htonl(Value);
}

// File offset 0x4ad090, VA 0x10dad090: it converts the address at offset 4 to dotted text with
// inet_ntoa, widens it into Buffer with the function at 0x10dbd810 and returns true. The class,
// function, method, member and parameter names are invented; the offset and the bytes are the
// binary's.

struct in_addr
{
    unsigned long S_addr;
};

extern "C" __declspec(dllimport) char* __stdcall inet_ntoa(in_addr Address);

int Unk_10dbd810(const char* Text, unsigned short* Buffer, int Capacity);

class UnkType_10dad090
{
public:
    int unk_0;
    in_addr unk_4;

    bool Unk_10dad090(unsigned short* Buffer, int Capacity);
};

// UnkType_10dad090::Unk_10dad090
bool UnkType_10dad090::Unk_10dad090(unsigned short* Buffer, int Capacity)
{
    Unk_10dbd810(inet_ntoa(unk_4), Buffer, Capacity);
    return true;
}

// File offset 0x4ad0d0, VA 0x10dad0d0: it stores Value, converted to network byte order by htons,
// in the unsigned short at offset 2. The class, method and member names are invented; the offset
// and the bytes are the binary's.

extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short Value);

class UnkType_10dad0d0
{
public:
    unsigned short unk_0;
    unsigned short unk_2;

    void Unk_10dad0d0(unsigned short Value);
};

// UnkType_10dad0d0::Unk_10dad0d0
void UnkType_10dad0d0::Unk_10dad0d0(unsigned short Value)
{
    unk_2 = htons(Value);
}
