// render_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_RENDER_RENDER_GLOBALS_H
#define CAMPAIGN_RENDER_RENDER_GLOBALS_H

// The global at VA 0x111fa6dc, a pointer to a 0x2754-byte object built on first use (constructor at
// VA 0x10b08aa0). Name and type invented from its uses.

class UnkType_111fa6dc
{
public:
    UnkType_111fa6dc();

private:
    char unk_0000[0x2754];
};

extern UnkType_111fa6dc* GUnk_111fa6dc;

// The global flag byte at VA 0x111fa6e0, set once an object has been set up. Name and type invented
// from its uses.

extern bool GUnk_111fa6e0;

// The global at VA 0x111fa7f8, an array of object pointers (data, count at VA 0x111fa7fc, capacity
// at VA 0x111fa800) whose objects have virtual destructors. Name and type invented from its uses.

class UnkType_111fa7f8_Item
{
public:
    virtual ~UnkType_111fa7f8_Item();
};

class UnkType_111fa7f8
{
public:
    UnkType_111fa7f8_Item** unk_0;
    int unk_4;
    int unk_8;
};

extern UnkType_111fa7f8 GUnk_111fa7f8;

// The global at VA 0x113169f8, three floats copied as a whole. Name and type invented from its
// uses.

class UnkType_113169f8
{
public:
    float X;
    float Y;
    float Z;
};

extern UnkType_113169f8 GUnk_113169f8;

#endif
