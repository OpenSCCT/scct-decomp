// dare_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_LIB_DARE_DARE_GLOBALS_H
#define CAMPAIGN_LIB_DARE_DARE_GLOBALS_H

// The object pointer at VA 0x1131a5ac. Name and type invented from its uses.

class UnkType_1131a5ac
{
public:
    void Unk_10d6f910(int First, int Second, int Third);
};

extern UnkType_1131a5ac* GUnk_1131a5ac;

// The global at VA 0x1131a5b4. Name and type invented from its uses.

extern int GUnk_1131a5b4;

// The stdcall function pointer at VA 0x1131a5c4. Name and type invented from its uses.

typedef int (__stdcall* UnkFunc_1131a5c4)(int, int);
extern UnkFunc_1131a5c4 GUnk_1131a5c4;

// The stdcall function pointer at VA 0x1131a5c8. Name and type invented from its uses.

typedef int (__stdcall* UnkFunc_1131a5c8)(int, int, int);
extern UnkFunc_1131a5c8 GUnk_1131a5c8;

// The stdcall function pointer at VA 0x1131a5d0. Name and type invented from its uses.

typedef int (__stdcall* UnkFunc_1131a5d0)(int, int);
extern UnkFunc_1131a5d0 GUnk_1131a5d0;

// The global at VA 0x1132b970, an initialized flag. Name and type invented from its uses.

extern int GUnk_1132b970;

// The global at VA 0x1132ba68, a flag. Name and type invented from its uses.

extern int GUnk_1132ba68;

// The global at VA 0x1132bc5c. Name and type invented from its uses.

extern int GUnk_1132bc5c;

// The global at VA 0x1132c730, a pointer released through the stdcall function at VA 0x1103c870.
// Name and type invented from its uses.

extern void* GUnk_1132c730;

// The global at VA 0x1132c734, the count of the copy at VA 0x1132c730. Name and type invented from
// its uses.

extern int GUnk_1132c734;

// The global at VA 0x1132c738, a pointer released through the stdcall function at VA 0x1103c870.
// Name and type invented from its uses.

extern void* GUnk_1132c738;

// The global at VA 0x1132c740, a pointer released through the stdcall function at VA 0x1103c870.
// Name and type invented from its uses.

extern void* GUnk_1132c740;

// The global at VA 0x1132c744, the count of the copy at VA 0x1132c740. Name and type invented from
// its uses.

extern int GUnk_1132c744;

// The global at VA 0x1132c748, a pointer released through the stdcall function at VA 0x1103c870.
// Name and type invented from its uses.

extern void* GUnk_1132c748;

// The global at VA 0x1132c74c, the count of the copy at VA 0x1132c748. Name and type invented from
// its uses.

extern int GUnk_1132c74c;

// The global at VA 0x1132c7ac. Name and type invented from its uses.

extern int GUnk_1132c7ac;

// The global at VA 0x1132c7b0, a pointer released through the stdcall function at VA 0x1103c870.
// Name and type invented from its uses.

extern void* GUnk_1132c7b0;

// The global object at VA 0x1132e9e0, whose method at VA 0x110533e0 adds an object to it. Names and
// types invented from its uses.

class UnkType_1132e9e0
{
public:
    void Unk_110533e0(void* Object);
};

extern UnkType_1132e9e0 GUnk_1132e9e0;

// The global at VA 0x1132eab0. Name and type invented from its uses.

extern void* GUnk_1132eab0;

// The global at VA 0x1132eb38. Name and type invented from its uses.

extern int GUnk_1132eb38;

// The global at VA 0x1132eb50. Name and type invented from its uses.

extern int GUnk_1132eb50;

#endif
