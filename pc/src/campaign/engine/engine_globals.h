// engine_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_ENGINE_ENGINE_GLOBALS_H
#define CAMPAIGN_ENGINE_ENGINE_GLOBALS_H

// The global at VA 0x111c88a4, a word tested for zero. Name and type invented from its uses.

extern int GUnk_111c88a4;

// The global at VA 0x111fa2e0. Name and type invented from its uses: its method at VA 0x10a759d0
// looks an entry up by key.

class UnkType_111fa2e0
{
public:
    void* Unk_10a759d0(int Key);
};

extern UnkType_111fa2e0 GUnk_111fa2e0;

// The global at VA 0x111fa7ec, a pointer to a one-byte block allocated on first use with the tag
// "UTextureStreamer". Name and type invented from its uses.

extern void* GUnk_111fa7ec;

// The global at VA 0x1120a9b8, a pointer to an object whose destructor is at VA 0x10aaf880. Name
// and type invented from its uses.

class UnkType_1120a9b8
{
public:
    ~UnkType_1120a9b8();

private:
    int unk_0;
    int unk_4;
    int unk_8;
};

extern UnkType_1120a9b8* GUnk_1120a9b8;

// The global at VA 0x111fa7f0, a pointer to an object of the class whose destructor is at VA
// 0x10aaf880. Name invented from its uses.

extern UnkType_1120a9b8* GUnk_111fa7f0;

// The global at VA 0x111fa7f4, a pointer to an object created on first use (0x64 bytes, allocation
// tag "UTextureStreamer", constructor at VA 0x1097b7f0). Name and type invented from its uses; slot
// 2 takes an object and two zero words.

class UnkType_111fa7f4
{
public:
    UnkType_111fa7f4();

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(void* Object, int First, int Second);

private:
    char unk_04[0x64 - 0x04];
};

extern UnkType_111fa7f4* GUnk_111fa7f4;

// The global at VA 0x1120a99c, a stack allocator: the current top (aligned up before each
// allocation) and the end of the current chunk at VA 0x1120a9a0; its method at VA 0x10d01de0 starts
// a new chunk of at least the given size. Name and type invented from its uses.

class UnkType_1120a99c
{
public:
    // UnkType_1120a99c::PushBytes
    unsigned char* PushBytes(int Count, int Align)
    {
        unsigned char* Result =
            (unsigned char*)(((unsigned long)unk_0 + Align - 1) & ~(unsigned long)(Align - 1));
        unk_0 = Result + Count;
        if ( unk_0 > unk_4 )
        {
            Unk_10d01de0(Count + Align);
            Result =
                (unsigned char*)(((unsigned long)unk_0 + Align - 1) & ~(unsigned long)(Align - 1));
            unk_0 = Result + Count;
        }
        return Result;
    }

    void Unk_10d01de0(int MinSize);

    unsigned char* unk_0;
    unsigned char* unk_4;
};

extern UnkType_1120a99c GUnk_1120a99c;

// operator new
inline void* operator new(unsigned int Size, UnkType_1120a99c& Mem)
{
    return Mem.PushBytes(Size, 8);
}

// The global at VA 0x1122377c. Name and type invented from its uses.

extern int GUnk_1122377c;

// The global at VA 0x1122378c. Name and type invented from its uses.

extern float GUnk_1122378c;

// The global at VA 0x11312050, a pointer filled on first use by the function at VA 0x10cdcdb0 with
// the wide string "Core". Name and type invented from its uses.

extern void* GUnk_11312050;

#endif
