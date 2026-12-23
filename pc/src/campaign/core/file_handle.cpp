// file_handle.cpp -- functions at file offsets 0x1a60 to 0xd6e0.

#include "../lib/win32/kernel32.h"

// Method at VA 0x10901a60: when the handle at 0x04 is not -1, calls virtual slot 5 (vtable offset
// 0x14), closes the handle with CloseHandle and sets it to -1. The class, member and method names
// are invented; the offset, the constant and the slot are the binary's.

class UnkType_10901a60
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();

    void Unk_10901a60();

private:
    HANDLE unk_04;
};

// UnkType_10901a60::Unk_10901a60
void UnkType_10901a60::Unk_10901a60()
{
    if ( unk_04 != (HANDLE)-1 )
    {
        VirtualSlot5();
        CloseHandle(unk_04);
        unk_04 = (HANDLE)-1;
    }
}

// Method at VA 0x1090d6e0: closes the handle at 0x04 with CloseHandle unless it is invalid, opens
// the file its argument names with CreateFileW for reading (shared for reading, existing files
// only, flags 0x60000000), stores the handle at 0x04 and returns whether it is valid. The class,
// member and method names are invented; the offset and the constants are the binary's.

class UnkType_1090d6e0
{
public:
    int Unk_1090d6e0(const unsigned short* FileName);

private:
    int unk_00;
    HANDLE unk_04;
};

// UnkType_1090d6e0::Unk_1090d6e0
int UnkType_1090d6e0::Unk_1090d6e0(const unsigned short* FileName)
{
    if ( unk_04 != INVALID_HANDLE_VALUE )
    {
        CloseHandle(unk_04);
    }
    unk_04 = CreateFileW(FileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                         FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING, 0);
    return unk_04 != INVALID_HANDLE_VALUE;
}
