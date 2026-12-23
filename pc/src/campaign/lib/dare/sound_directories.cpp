// sound_directories.cpp -- functions at file offsets 0x7486f0 to 0x748d90.

#include "dare_globals.h"

// File offset 0x7486f0, VA 0x110486f0: it releases the pointers at VA 0x1132c7b0, 0x1132c748,
// 0x1132c730, 0x1132c740 and 0x1132c738 that are set through the stdcall function at VA 0x1103c870,
// clears the first of them and the word at VA 0x1132c7ac. The function name is invented; the
// addresses are the binary's.

void __stdcall Unk_1103c870(void* Pointer);

// Unk_110486f0
void Unk_110486f0()
{
    if ( GUnk_1132c7b0 != 0 )
    {
        Unk_1103c870(GUnk_1132c7b0);
    }
    GUnk_1132c7b0 = 0;
    if ( GUnk_1132c748 != 0 )
    {
        Unk_1103c870(GUnk_1132c748);
    }
    if ( GUnk_1132c730 != 0 )
    {
        Unk_1103c870(GUnk_1132c730);
    }
    if ( GUnk_1132c740 != 0 )
    {
        Unk_1103c870(GUnk_1132c740);
    }
    if ( GUnk_1132c738 != 0 )
    {
        Unk_1103c870(GUnk_1132c738);
    }
    GUnk_1132c7ac = 0;
}

// File offset 0x748b80, VA 0x11048b80: when the word at VA 0x1132c7ac is set it releases the copy
// at VA 0x1132c740 through the stdcall function at VA 0x1103c870 and replaces it with a copy of the
// source's 0x18-byte entries (the data at 0x0, the count at 0x4), allocated through the stdcall
// function at VA 0x1103c830 and filled through the stdcall function at VA 0x1103c5d0, storing the
// count at VA 0x1132c744; without a source, entries or memory it clears both. The type and function
// names are invented; the addresses are the binary's.

void* __stdcall Unk_1103c830(unsigned int Size);

void __stdcall Unk_1103c5d0(void* Destination, const void* Source, unsigned int Size);

struct UnkType_11048b80_Source
{
    void* unk_0;
    int unk_4;
};

// Unk_11048b80
void Unk_11048b80(UnkType_11048b80_Source* Source)
{
    void* Data;
    int Count;
    unsigned int Size;
    void* Copy;

    if ( GUnk_1132c7ac == 0 )
    {
        return;
    }
    if ( GUnk_1132c740 != 0 )
    {
        Unk_1103c870(GUnk_1132c740);
    }
    if ( Source != 0 )
    {
        Data = Source->unk_0;
        if ( Data != 0 )
        {
            Count = Source->unk_4;
            if ( Count != 0 )
            {
                Size = Count * 0x18;
                Copy = Unk_1103c830(Size);
                if ( Copy != 0 )
                {
                    Unk_1103c5d0(Copy, Data, Size);
                    GUnk_1132c744 = Count;
                    GUnk_1132c740 = Copy;
                    return;
                }
            }
        }
    }
    GUnk_1132c740 = 0;
    GUnk_1132c744 = 0;
}

// File offset 0x748c60, VA 0x11048c60: when the word at VA 0x1132c7ac is set it releases the copy
// at VA 0x1132c748 through the stdcall function at VA 0x1103c870 and replaces it with a copy of the
// source's 0xec-byte entries (the data at 0x0, the count at 0x4), allocated through the stdcall
// function at VA 0x1103c830 and filled through the stdcall function at VA 0x1103c5d0, storing the
// count at VA 0x1132c74c; without a source, entries or memory it clears both. The type and function
// names are invented; the addresses are the binary's.

struct UnkType_11048c60_Source
{
    void* unk_0;
    int unk_4;
};

// Unk_11048c60
void Unk_11048c60(UnkType_11048c60_Source* Source)
{
    void* Data;
    int Count;
    unsigned int Size;
    void* Copy;

    if ( GUnk_1132c7ac == 0 )
    {
        return;
    }
    if ( GUnk_1132c748 != 0 )
    {
        Unk_1103c870(GUnk_1132c748);
    }
    if ( Source != 0 )
    {
        Data = Source->unk_0;
        if ( Data != 0 )
        {
            Count = Source->unk_4;
            if ( Count != 0 )
            {
                Size = Count * 0xec;
                Copy = Unk_1103c830(Size);
                if ( Copy != 0 )
                {
                    Unk_1103c5d0(Copy, Data, Size);
                    GUnk_1132c74c = Count;
                    GUnk_1132c748 = Copy;
                    return;
                }
            }
        }
    }
    GUnk_1132c748 = 0;
    GUnk_1132c74c = 0;
}

// File offset 0x748d90, VA 0x11048d90: when the word at VA 0x1132c7ac is set it releases the copy
// at VA 0x1132c730 through the stdcall function at VA 0x1103c870 and replaces it with a copy of the
// source's 0x14-byte entries (the data at 0x0, the count at 0x4), allocated through the stdcall
// function at VA 0x1103c830 and filled through the stdcall function at VA 0x1103c5d0, storing the
// count at VA 0x1132c734; without a source, entries or memory it clears both. The type and function
// names are invented; the addresses are the binary's.

struct UnkType_11048d90_Source
{
    void* unk_0;
    int unk_4;
};

// Unk_11048d90
void Unk_11048d90(UnkType_11048d90_Source* Source)
{
    void* Data;
    int Count;
    unsigned int Size;
    void* Copy;

    if ( GUnk_1132c7ac == 0 )
    {
        return;
    }
    if ( GUnk_1132c730 != 0 )
    {
        Unk_1103c870(GUnk_1132c730);
    }
    if ( Source != 0 )
    {
        Data = Source->unk_0;
        if ( Data != 0 )
        {
            Count = Source->unk_4;
            if ( Count != 0 )
            {
                Size = Count * 0x14;
                Copy = Unk_1103c830(Size);
                if ( Copy != 0 )
                {
                    Unk_1103c5d0(Copy, Data, Size);
                    GUnk_1132c734 = Count;
                    GUnk_1132c730 = Copy;
                    return;
                }
            }
        }
    }
    GUnk_1132c730 = 0;
    GUnk_1132c734 = 0;
}
