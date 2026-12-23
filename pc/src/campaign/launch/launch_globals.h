// launch_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_LAUNCH_LAUNCH_GLOBALS_H
#define CAMPAIGN_LAUNCH_LAUNCH_GLOBALS_H

// The global at VA 0x111f2d18: a thread identifier. Name and type invented from its uses.

extern unsigned long GUnk_111f2d18;

// The global at VA 0x112327f8. Name and type invented from its uses.

extern int GUnk_112327f8;

// The global at VA 0x11317078: an array of pointers (data at 0x00, count at 0x04, capacity at
// 0x08). Names and types invented from its uses.

class UnkType_11317078
{
public:
    void** unk_00;
    int unk_04;
    int unk_08;
};

extern UnkType_11317078 GUnk_11317078;

#endif
