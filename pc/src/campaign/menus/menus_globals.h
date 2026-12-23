// menus_globals.h -- the globals of this folder that nobody has named yet.
#ifndef CAMPAIGN_MENUS_MENUS_GLOBALS_H
#define CAMPAIGN_MENUS_MENUS_GLOBALS_H

// The global at VA 0x111c24f4, a pointer to a wide string (it is initialized to L"MenuSettings").
// The name is invented.

extern const unsigned short* GUnk_111c24f4;

// The global at VA 0x111f55dc. Name and type invented from its uses.

extern int GUnk_111f55dc;

// The global at VA 0x111f9f64, a pointer to an object whose bytes at 0x28 and 0x29 are read as
// settings. Name and type invented from its uses.

class UnkType_111f9f64
{
public:
    unsigned char unk_00[0x28];
    unsigned char unk_28;
    unsigned char unk_29;
};

extern UnkType_111f9f64* GUnk_111f9f64;

// The global at VA 0x1120b6b4: a pointer to an object whose fields 0x48-0x68 are compared field by
// field with those of the object the global at VA 0x1120b6b8 points to. Names and types invented
// from those uses.

class UnkType_1120b6b4
{
public:
    char unk_0[0x48];
    int unk_48;
    float unk_4c;
    float unk_50;
    float unk_54;
    float unk_58;
    char unk_5c[0x64 - 0x5c];
    unsigned char unk_64;
    char unk_65[0x68 - 0x65];
    unsigned int unk_68_0 : 1;
};

extern UnkType_1120b6b4* GUnk_1120b6b4;

// The global at VA 0x1120b6b8: a pointer to an object of the class the global at VA 0x1120b6b4
// points to. Name and type invented from its uses.

extern UnkType_1120b6b4* GUnk_1120b6b8;

// The global at VA 0x1120b700. Name and type invented from its uses.

extern bool GUnk_1120b700;

// The global at VA 0x1122d890. Name and type invented from its uses.

extern int GUnk_1122d890;

// The global at VA 0x1122d894. Name and type invented from its uses.

extern int GUnk_1122d894;

// The global at VA 0x1122da60, a string of wide characters (data, count and capacity). Name and
// type invented from its uses.

class UnkType_1122da60
{
public:
    // guess: the text, or L"" when empty (an inline accessor)
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

extern UnkType_1122da60 GUnk_1122da60;

// The global at VA 0x1122dba8, a string of wide characters (data, count and capacity). Name and
// type invented from its uses.

class UnkType_1122dba8
{
public:
    // guess: the text, or L"" when empty (an inline accessor)
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

extern UnkType_1122dba8 GUnk_1122dba8;

// The global at VA 0x1122dd64, a string of wide characters (data, count and capacity). Name and
// type invented from its uses.

class UnkType_1122dd64
{
public:
    // guess: the text, or L"" when empty (an inline accessor)
    const unsigned short* operator*() const
    {
        return unk_04 ? unk_00 : L"";
    }

    unsigned short* unk_00;
    int unk_04;
    int unk_08;
};

extern UnkType_1122dd64 GUnk_1122dd64;

// The global at VA 0x1122ded4. Name and type invented from its uses.

extern int GUnk_1122ded4;

// The global at VA 0x1122ded8. Name and type invented from its uses.

extern int GUnk_1122ded8;

// The global at VA 0x1122e02c. Name and type invented from its uses.

extern int GUnk_1122e02c;

// The global at VA 0x1122e030. Name and type invented from its uses.

extern int GUnk_1122e030;

// The global at VA 0x1122e178. Name and type invented from its uses.

extern int GUnk_1122e178;

// The global at VA 0x1122e28c. Name and type invented from its uses.

extern int GUnk_1122e28c;

// The global at VA 0x1122e3fc. Name and type invented from its uses.

extern int GUnk_1122e3fc;

// The global at VA 0x1122e428. Name and type invented from its uses.

extern int GUnk_1122e428;

// The global at VA 0x1122e42c. Name and type invented from its uses.

extern int GUnk_1122e42c;

// The global at VA 0x1122e470. Name and type invented from its uses.

extern int GUnk_1122e470;

// The global at VA 0x1122e480. Name and type invented from its uses.

extern int GUnk_1122e480;

// The global at VA 0x1122e4dc. Name and type invented from its uses.

extern int GUnk_1122e4dc;

// The global at VA 0x1122e4e0. Name and type invented from its uses.

extern int GUnk_1122e4e0;

// The global at VA 0x1122e72c, a pointer to an object with at least 15 virtual slots. Name and type
// invented from its uses.

class UnkType_1122e72c
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
};

extern UnkType_1122e72c* GUnk_1122e72c;

// The global at VA 0x1122f608. Name and type invented from its uses.

extern int GUnk_1122f608;

#endif
