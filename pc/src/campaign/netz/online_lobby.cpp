// online_lobby.cpp -- functions at file offsets 0x205960 to 0x207ec0.

#include "netz_globals.h"
#include "../lib/win32/kernel32.h"

// Thiscall method at VA 0x10b05960. When the state word at 0x16f4 is 5, it enters the critical
// section at VA 0x112238a4, passes the word at 0x15d8, the buffers at 0x15dc and 0x1660, and the
// 16-bit value at 0x16e8 to the stdcall function at VA 0x10f27f80, leaves the critical section and
// clears the state word. The class, method and member names are invented.

void __stdcall Unk_10f27f80(int Value, void* First, void* Second, unsigned short Count);

class UnkType_10b05960
{
public:
    void Unk_10b05960();

private:
    char unk_0000[0x15d8];
    int unk_15d8;
    char unk_15dc[0x1660 - 0x15dc];
    char unk_1660[0x16e8 - 0x1660];
    unsigned short unk_16e8;
    char unk_16ea[0x16f4 - 0x16ea];
    int unk_16f4;
};

// UnkType_10b05960::Unk_10b05960
void UnkType_10b05960::Unk_10b05960()
{
    if ( unk_16f4 == 5 )
    {
        EnterCriticalSection(&GUnk_112238a4);
        Unk_10f27f80(unk_15d8, unk_15dc, unk_1660, unk_16e8);
        LeaveCriticalSection(&GUnk_112238a4);
        unk_16f4 = 0;
    }
}

// Thiscall method at VA 0x10b059c0. When the state word at 0x16f4 is 6, it enters the critical
// section at VA 0x112238a4, passes the word at 0x15d8, the buffers at 0x15dc and 0x1699, and the
// 16-bit value at 0x16e8 to the stdcall function at VA 0x10f27f90, leaves the critical section and
// clears the state word. The class, method and member names are invented.

void __stdcall Unk_10f27f90(int Value, void* First, void* Second, unsigned short Count);

class UnkType_10b059c0
{
public:
    void Unk_10b059c0();

private:
    char unk_0000[0x15d8];
    int unk_15d8;
    char unk_15dc[0x1699 - 0x15dc];
    char unk_1699[0x16e8 - 0x1699];
    unsigned short unk_16e8;
    char unk_16ea[0x16f4 - 0x16ea];
    int unk_16f4;
};

// UnkType_10b059c0::Unk_10b059c0
void UnkType_10b059c0::Unk_10b059c0()
{
    if ( unk_16f4 == 6 )
    {
        EnterCriticalSection(&GUnk_112238a4);
        Unk_10f27f90(unk_15d8, unk_15dc, unk_1699, unk_16e8);
        LeaveCriticalSection(&GUnk_112238a4);
        unk_16f4 = 0;
    }
}

// Thiscall method at VA 0x10b06140. When the state word at 0x16fc is 7, it passes the two words of
// the 0x34-byte block at 0xb34 and the string "I LEAVE" to the stdcall function at VA 0x10ee8590
// and sets the state to 5. It then passes the same two words to the method at VA 0x10efe270; when
// that returns true it clears the whole block. It returns that result. The class, method and member
// names are invented; the string is the binary's.

extern "C" void* __cdecl memset(void* Dest, int Value, unsigned int Count);

void __stdcall Unk_10ee8590(int First, int Second, const char* Text);

struct UnkType_10b06140_Block
{
    int unk_00;
    int unk_04;
    int unk_08[11];
};

class UnkType_10b06140
{
public:
    bool Unk_10b06140();
    bool Unk_10efe270(int First, int Second);

private:
    char unk_0000[0xb34];
    UnkType_10b06140_Block unk_0b34;
    char unk_0b68[0x16fc - 0xb68];
    int unk_16fc;
};

// UnkType_10b06140::Unk_10b06140
bool UnkType_10b06140::Unk_10b06140()
{
    if ( unk_16fc == 7 )
    {
        Unk_10ee8590(unk_0b34.unk_00, unk_0b34.unk_04, "I LEAVE");
        unk_16fc = 5;
    }
    bool bResult = Unk_10efe270(unk_0b34.unk_00, unk_0b34.unk_04);
    if ( bResult )
    {
        memset(&unk_0b34, 0, sizeof(unk_0b34));
    }
    return bResult;
}

// Constructor at VA 0x10b07ec0: constructs the member at 0x1a4 with the constructor at VA
// 0x1095c840. The class names are invented; the offset and the address are the binary's.

class UnkType_10b07ec0_1095c840
{
public:
    UnkType_10b07ec0_1095c840();

private:
    int unk_00;
};

class UnkType_10b07ec0
{
public:
    UnkType_10b07ec0();

private:
    unsigned char unk_000[0x1a4];
    UnkType_10b07ec0_1095c840 unk_1a4;
};

// UnkType_10b07ec0::UnkType_10b07ec0
UnkType_10b07ec0::UnkType_10b07ec0()
{
}
