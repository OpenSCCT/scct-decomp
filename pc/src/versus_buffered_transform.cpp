// versus_buffered_transform.cpp -- run a transform into a scratch buffer and return a fitted copy
#include "versus_build.h"

extern "C" void* __cdecl memcpy(void* Dest, const void* Src, unsigned int Count);
void* __stdcall AllocateStorage(unsigned int Size);
void __stdcall ReleaseStorage(void* Address);

struct UnkType_10b6f270 {
    unsigned char unk_00[0x10];

    int Transform(void** Buffer, int Capacity, int Unk1, int Unk2);
    int GetUnkResult();
};

struct UnkType_10b6fa10 {
    unsigned char unk_00[0xc];
    UnkType_10b6f270 unk_0c;
    int unk_1c;

    void* TransformToNewBuffer(int Unk1, int Unk2, int* OutSize);
};

// UnkType_10b6fa10::TransformToNewBuffer
// guess: runs the member at +0xc into a 1024-byte scratch buffer, stores the produced size in
// OutSize and returns a copy of exactly that size, or null when nothing was produced.
void* UnkType_10b6fa10::TransformToNewBuffer(int Unk1, int Unk2, int* OutSize)
{
    void* Buffer;
    void* Result;

    Buffer = 0;
    Buffer = AllocateStorage(0x400);
    *OutSize = unk_0c.Transform(&Buffer, 0x400, Unk1, Unk2);
    unk_1c = unk_0c.GetUnkResult();
    if (*OutSize > 0) {
        Result = AllocateStorage(*OutSize);
        memcpy(Result, Buffer, *OutSize);
        if (Buffer != 0) {
            ReleaseStorage(Buffer);
        }
        return Result;
    }
    if (Buffer != 0) {
        ReleaseStorage(Buffer);
    }
    return 0;
}
