// versus_global_buffers.cpp -- shared state of a ubi.com GameService object: its release,
// and the four global buffers it allocates, at file offsets 0x261ce0, 0x261eb0, 0x261f20,
// 0x261f90 and 0x261ff0 (VA 0x10b61ce0, 0x10b61eb0, 0x10b61f20, 0x10b61f90, 0x10b61ff0).
//
// Every name is a placeholder; the member offsets, the buffer sizes and the __stdcall calls
// are the binary's. The two buffer functions are called with a receiver in ECX that they
// never read.
#include "versus_build.h"
#include <string.h>

void *__stdcall Unk_10a714d0(unsigned int Size);
void __stdcall Unk_10a71510(void *Memory);
void __cdecl Unk_10b5c980();
void __stdcall Unk_10b62980(void *Value);
void __stdcall Unk_10b629a0(void *Value, void *Buffer, unsigned int Size);
void *__stdcall Unk_10b629b0(int Kind, void *Buffer, unsigned int Size);
void __stdcall Unk_10b629c0(void *Value);
void __stdcall Unk_10b62a10(void *Value);
void __cdecl Unk_10968f20(const char *Format, ...);

extern void *unk_10c74f18;
extern void *unk_10c74f1c;
extern void *unk_10c74f20;
extern int unk_10c74f24;                // number of live objects
extern int unk_10c74f38;

struct UnkPair_10b61eb0
{
    void *unk_00;                       // bytes to copy
    unsigned int unk_04;                // their count
};

extern void *unk_10c74f28;
extern void *unk_10c74f2c;
extern void *unk_10c74f30;
extern void *unk_10c74f34;

class UnkType_10b61b90
{
public:
    void Unk_10b61ce0();
    void Unk_10b61eb0(const UnkPair_10b61eb0 *Value);
    bool Unk_10b61f20();
    void Unk_10b61f90();
    bool Unk_10b61ff0(unsigned int Size);

    unsigned char unk_00[0x4];
    void *unk_04;
    void *unk_08;
    unsigned int unk_0c;
};

// UnkType_10b61b90::Unk_10b61ce0
// Releases this object's two values; the last live object also releases the shared state.
void UnkType_10b61b90::Unk_10b61ce0()
{
    unk_10c74f24--;
    if (unk_08) {
        Unk_10a71510(unk_08);
    }
    unk_08 = 0;
    unk_0c = 0;
    if (unk_04) {
        Unk_10b629c0(unk_04);
    }
    if (unk_10c74f24 == 0) {
        Unk_10968f20("Global uninitialization.\n");
        Unk_10b61f90();
        Unk_10b629c0(unk_10c74f20);
        Unk_10b62a10(unk_10c74f18);
        Unk_10b62980(unk_10c74f1c);
    }
}

// UnkType_10b61b90::Unk_10b61eb0
// Replaces the buffer at 8 with a copy of the given bytes; when the global at 0x10c74f38 is 1
// the value at 4 is released and made again from the new buffer.
void UnkType_10b61b90::Unk_10b61eb0(const UnkPair_10b61eb0 *Value)
{
    if (unk_08) {
        Unk_10a71510(unk_08);
    }
    unk_0c = Value->unk_04;
    unk_08 = Unk_10a714d0(unk_0c);
    memcpy(unk_08, Value->unk_00, unk_0c);
    switch (unk_10c74f38) {
    case 1:
        Unk_10b629c0(unk_04);
        unk_04 = Unk_10b629b0(0, unk_08, unk_0c);
        break;
    }
}

// UnkType_10b61b90::Unk_10b61f20
// Releases the four buffers, allocates them again and reports whether all four exist.
bool UnkType_10b61b90::Unk_10b61f20()
{
    Unk_10b61f90();
    unk_10c74f28 = Unk_10a714d0(0x28);
    unk_10c74f2c = Unk_10a714d0(0x104);
    unk_10c74f30 = Unk_10a714d0(0x2c4);
    unk_10c74f34 = Unk_10a714d0(8);
    if (unk_10c74f28 && unk_10c74f2c && unk_10c74f30 && unk_10c74f34) {
        return true;
    }
    return false;
}

// UnkType_10b61b90::Unk_10b61f90
// Releases the four buffers and clears their pointers.
void UnkType_10b61b90::Unk_10b61f90()
{
    if (unk_10c74f28) {
        Unk_10a71510(unk_10c74f28);
    }
    if (unk_10c74f2c) {
        Unk_10a71510(unk_10c74f2c);
    }
    if (unk_10c74f30) {
        Unk_10a71510(unk_10c74f30);
    }
    if (unk_10c74f34) {
        Unk_10a71510(unk_10c74f34);
    }
    unk_10c74f28 = 0;
    unk_10c74f2c = 0;
    unk_10c74f30 = 0;
    unk_10c74f34 = 0;
}

// UnkType_10b61b90::Unk_10b61ff0
// Replaces the buffer at 8 with one of the given size, at least 16 bytes, and has the
// function at 0x10b629a0 fill it.
bool UnkType_10b61b90::Unk_10b61ff0(unsigned int Size)
{
    Unk_10b5c980();
    if (Size < 0x10) {
        return false;
    }
    if (unk_08) {
        Unk_10a71510(unk_08);
    }
    unk_08 = Unk_10a714d0(Size);
    unk_0c = Size;
    Unk_10b629a0(unk_10c74f1c, unk_08, Size);
    Unk_10b5c980();
    return true;
}
