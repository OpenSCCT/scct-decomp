// multi_track_source.cpp -- functions at file offsets 0x76fb50 to 0x770cf0.

// File offset 0x76fb50, VA 0x1106fb50: it returns 1 when the version at 0x8c is 7, the word at 0x94
// equals the count at 0x74, the word at 0x98 exceeds the word at 0x28, the words at 0x9c, 0xa4,
// 0xc8 and 0xa8 are set and the word at 0xa0 is four times the count plus 0xc. Otherwise it returns
// 0, first reporting "You have an old MultiTrack version. Rebuild your MultiTrack files!" through
// the stdcall function at VA 0x1103c7d0 when the version is not 7. The class and member names are
// invented; the offsets and the addresses are the binary's.

void __stdcall Unk_1103c7d0(int Level, const char* Message);

class UnkType_1106fb50
{
public:
    int Unk_1106fb50();

    unsigned char unk_0[0x28];
    unsigned int unk_28;
    unsigned char unk_2c[0x74 - 0x2c];
    unsigned int unk_74;
    unsigned char unk_78[0x8c - 0x78];
    int unk_8c;
    unsigned char unk_90[0x94 - 0x90];
    unsigned int unk_94;
    unsigned int unk_98;
    unsigned int unk_9c;
    unsigned int unk_a0;
    unsigned int unk_a4;
    unsigned int unk_a8;
    unsigned char unk_ac[0xc8 - 0xac];
    unsigned int unk_c8;
};

// UnkType_1106fb50::Unk_1106fb50
int UnkType_1106fb50::Unk_1106fb50()
{
    if ( unk_8c == 7 && unk_94 == unk_74 && unk_98 > unk_28 && unk_9c > 0
         && unk_a0 == unk_74 * 4 + 0xc && unk_a4 > 0 && unk_c8 > 0 && unk_a8 > 0 )
    {
        return 1;
    }
    if ( unk_8c != 7 )
    {
        Unk_1103c7d0(0xd, "You have an old MultiTrack version. Rebuild your MultiTrack files!");
    }
    return 0;
}

// File offset 0x76fbd0, VA 0x1106fbd0: it returns -1 when the count at 0xc is set; otherwise it has
// the source object's method at VA 0x1105ef80 copy four words into a local and passes the local to
// the fourth virtual method, returning -1 when that fails and otherwise storing the source at 0x20
// and incrementing the count (returning 0). The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

struct UnkType_1106fbd0_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_1106fbd0_Source
{
public:
    void Unk_1105ef80(UnkType_1106fbd0_Block* Block);
};

class UnkType_1106fbd0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_1106fbd0_Block* Block);

    int Unk_1106fbd0(UnkType_1106fbd0_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x20 - 0x10];
    UnkType_1106fbd0_Source* unk_20;
};

// UnkType_1106fbd0::Unk_1106fbd0
int UnkType_1106fbd0::Unk_1106fbd0(UnkType_1106fbd0_Source* Source)
{
    UnkType_1106fbd0_Block Block;

    if ( unk_c != 0 )
    {
        return -1;
    }
    Source->Unk_1105ef80(&Block);
    if ( VirtualSlot3(&Block) == 0 )
    {
        return -1;
    }
    unk_20 = Source;
    unk_c++;
    return 0;
}

// File offset 0x770090, VA 0x11070090: for the row of 8-byte entries at its argument's index in the
// table at 0x38, it fills every entry's second word with a running offset (starting at the word at
// 0xa0 and growing by the sizes in the matching record of the table at 0x34) and copies it to the
// entry's first word; the count is at 0x74. The class, method and member names are invented; the
// offset and the bytes are the binary's.

struct UnkType_11070090_Sizes
{
    int unk_0;
    int unk_4;
    int unk_8[1];
};

struct UnkType_11070090_Record
{
    int unk_0;
    UnkType_11070090_Sizes* unk_4;
};

struct UnkType_11070090_Entry
{
    int unk_0;
    int unk_4;
};

class UnkType_11070090
{
public:
    void Unk_11070090(int Index);

    unsigned char unk_0[0x34];
    UnkType_11070090_Record* unk_34;
    UnkType_11070090_Entry** unk_38;
    unsigned char unk_3c[0x74 - 0x3c];
    unsigned int unk_74;
    unsigned char unk_78[0xa0 - 0x78];
    int unk_a0;
};

// UnkType_11070090::Unk_11070090
void UnkType_11070090::Unk_11070090(int Index)
{
    unsigned int Entry;

    for ( Entry = 0; Entry < unk_74; Entry++ )
    {
        if ( Entry == 0 )
        {
            unk_38[Index][0].unk_4 = unk_a0;
            unk_38[Index][0].unk_0 = unk_38[Index][0].unk_4;
        }
        else
        {
            unk_38[Index][Entry].unk_4 =
                unk_38[Index][Entry - 1].unk_4 + unk_34[Index].unk_4->unk_8[Entry];
            unk_38[Index][Entry].unk_0 = unk_38[Index][Entry].unk_4;
        }
    }
}

// File offset 0x770100, VA 0x11070100: it searches the 8-byte entries of the array at 0x30 (count
// at 0x74) for one whose first word is its argument, clears that word and returns 1; it returns 0
// when there is none. The class, method and member names are invented; the offset and the bytes are
// the binary's.

struct UnkType_11070100_Entry
{
    void* unk_0;
    int unk_4;
};

class UnkType_11070100
{
public:
    int Unk_11070100(void* Value);

    unsigned char unk_0[0x30];
    UnkType_11070100_Entry* unk_30;
    unsigned char unk_34[0x74 - 0x34];
    unsigned int unk_74;
};

// UnkType_11070100::Unk_11070100
int UnkType_11070100::Unk_11070100(void* Value)
{
    unsigned int Index;

    for ( Index = 0; Index < unk_74; Index++ )
    {
        if ( unk_30[Index].unk_0 == Value )
        {
            unk_30[Index].unk_0 = 0;
            return 1;
        }
    }
    return 0;
}

// File offset 0x770930, VA 0x11070930: Given a non-null value and an index below the count at 0x74,
// it stores the value in the first word of the 8-byte entry at that index of the array at 0x30 when
// that word is zero, and returns 1; otherwise it returns 0. The class, method and member names are
// invented; the offset and the bytes are the binary's.

struct UnkType_11070930_Entry
{
    void* unk_0;
    int unk_4;
};

class UnkType_11070930
{
public:
    int Unk_11070930(void* Value, unsigned int Index);

    unsigned char unk_0[0x30];
    UnkType_11070930_Entry* unk_30;
    unsigned char unk_34[0x74 - 0x34];
    unsigned int unk_74;
};

// UnkType_11070930::Unk_11070930
int UnkType_11070930::Unk_11070930(void* Value, unsigned int Index)
{
    if ( Value != 0 && Index < unk_74 && unk_30[Index].unk_0 == 0 )
    {
        unk_30[Index].unk_0 = Value;
        return 1;
    }
    return 0;
}

// File offset 0x7709a0, VA 0x110709a0: a constructor: after the base constructor at VA 0x1105ee30
// it installs the vtable at VA 0x11176f58, sets the word at 0x10 to 2 and clears the words at 0x20,
// 0x24, 0x30 to 0x3c, 0x44, 0x4c, 0x64, 0x74, 0xcc and 0xd0. For a count of at least 2 it then
// stores a changed count at 0x74 and passes 0 to the method at VA 0x11070190, and calls the method
// at VA 0x1106fa20. The class, method and member names are invented; the offsets and the addresses
// are the binary's.

class UnkType_110709a0_Base
{
public:
    UnkType_110709a0_Base();

    virtual void VirtualSlot0();

    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    unsigned char unk_14[0x20 - 0x14];
};

class UnkType_110709a0 : public UnkType_110709a0_Base
{
public:
    UnkType_110709a0(unsigned int Count);

    virtual void VirtualSlot0();

    void Unk_1106fa20();
    void Unk_11070190(int Value);

    int unk_20;
    int unk_24;
    unsigned char unk_28[0x30 - 0x28];
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    unsigned char unk_40[0x44 - 0x40];
    int unk_44;
    unsigned char unk_48[0x4c - 0x48];
    int unk_4c;
    unsigned char unk_50[0x64 - 0x50];
    int unk_64;
    unsigned char unk_68[0x74 - 0x68];
    unsigned int unk_74;
    unsigned char unk_78[0xcc - 0x78];
    int unk_cc;
    int unk_d0;
};

// UnkType_110709a0::UnkType_110709a0
UnkType_110709a0::UnkType_110709a0(unsigned int Count)
{
    unk_10 = 2;
    unk_24 = 0;
    unk_4c = 0;
    unk_44 = 0;
    unk_38 = 0;
    unk_34 = 0;
    unk_20 = 0;
    unk_30 = 0;
    unk_3c = 0;
    unk_cc = 0;
    unk_d0 = 0;
    unk_74 = 0;
    unk_64 = 0;
    if ( Count >= 2 )
    {
        if ( Count != unk_74 )
        {
            unk_74 = Count;
            Unk_11070190(0);
        }
        Unk_1106fa20();
    }
}

// File offset 0x770cf0, VA 0x11070cf0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11070cf0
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
    virtual void VirtualSlot15();
    virtual ~UnkType_11070cf0();
};

// Unk_11070cf0
void Unk_11070cf0(UnkType_11070cf0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}
