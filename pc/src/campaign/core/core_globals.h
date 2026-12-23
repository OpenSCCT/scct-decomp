// core_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_CORE_CORE_GLOBALS_H
#define CAMPAIGN_CORE_CORE_GLOBALS_H

#include "../lib/win32/kernel32.h"

// The global at VA 0x111c8d40, a pointer to a function taking no arguments. Name and type invented
// from its uses.

typedef void (*UnkType_111c8d40)();
extern UnkType_111c8d40 GUnk_111c8d40;

// The global at VA 0x11230558, a pointer to an output object whose variadic method at VA 0x10cce100
// takes a format string. Name and type invented from its uses.

class UnkType_11230558
{
public:
    void Unk_10cce100(const unsigned short* Format, ...);
};

extern UnkType_11230558* GUnk_11230558;

// The global at VA 0x112327bc. Name and type invented from its uses.

extern int GUnk_112327bc;

// The global at VA 0x11252f34: a pointer to an array of 0x28-byte file records, each with a read
// cursor at 0x0, a file handle at 0x4, an end flag at 0x20 and a word at 0x24 that blocks reading.
// Names and types invented from their uses.

class UnkType_11252f34
{
public:
    unsigned char* unk_0;
    HANDLE unk_4;
    unsigned char unk_8[0x18];
    int unk_20;
    int unk_24;
};

extern UnkType_11252f34* GUnk_11252f34;

// The global at VA 0x112d5158, a buffer of 0x1000 16-bit characters. Name and type invented from
// its uses.

extern unsigned short GUnk_112d5158[0x1000];

// The global at VA 0x112d7160. Name and type invented from its uses.

extern int GUnk_112d7160;

// The global at VA 0x112d716c. Name and type invented from its uses.

extern int GUnk_112d716c;

#endif
