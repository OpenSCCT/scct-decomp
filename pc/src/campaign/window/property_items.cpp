// property_items.cpp -- functions at file offsets 0x155e0 to 0x1ced0.

#include "../core/allocator_global.h"

// Method at VA 0x109155e0: deletes each object in the pointer array at 0x34 (count at 0x38) that
// exists through its virtual destructor (slot 4), then passes 0 to the method at VA 0x10915620 of
// the array. The class, member and method names are invented; the offsets, the slot and the address
// are the binary's.

class UnkType_109155e0_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual ~UnkType_109155e0_Item();
};

class UnkType_10915620_0155e0
{
public:
    void Unk_10915620(int Slack);

    UnkType_109155e0_Item** unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109155e0
{
public:
    void Unk_109155e0();

private:
    unsigned char unk_00[0x34];
    UnkType_10915620_0155e0 unk_34;
};

// UnkType_109155e0::Unk_109155e0
void UnkType_109155e0::Unk_109155e0()
{
    for ( int i = 0; i < unk_34.unk_04; i++ )
    {
        delete unk_34.unk_00[i];
    }
    unk_34.Unk_10915620(0);
}

// Method at VA 0x10915cb0: removes every value in the array at 0x00 (count at 0x04) equal to the
// one its argument refers to, one four-byte element at a time through the method at VA 0x10915cf0,
// and returns how many it removed. The class, member and method names are invented; the offsets,
// the size and the address are the binary's.

class UnkType_10915cb0
{
public:
    int Unk_10915cb0(const int& Item);
    void Unk_10915cf0(int Index, int Count, int ElementSize);

private:
    int* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10915cb0::Unk_10915cb0
int UnkType_10915cb0::Unk_10915cb0(const int& Item)
{
    int OriginalCount = unk_04;
    for ( int i = 0; i < unk_04; i++ )
    {
        if ( unk_00[i] == Item )
        {
            Unk_10915cf0(i--, 1, sizeof(int));
        }
    }
    return OriginalCount - unk_04;
}

// Method at VA 0x10916610: returns by value what the method at VA 0x10d09ff0 of the member at 0x40
// of the object at 0x08 returns for the value the method at VA 0x10d0a520 of that member returns
// for this object. The class, member and method names are invented; the offsets and the addresses
// are the binary's.

class UnkType_10d09ff0_016610
{
public:
    UnkType_10d09ff0_016610(const UnkType_10d09ff0_016610& Other);
    ~UnkType_10d09ff0_016610();

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10916610;

class UnkType_10d0a520_016610
{
public:
    int Unk_10d0a520(UnkType_10916610* Object);
    UnkType_10d09ff0_016610 Unk_10d09ff0(int Value);
};

class UnkType_10916610_08
{
public:
    unsigned char unk_00[0x40];
    UnkType_10d0a520_016610 unk_40;
};

class UnkType_10916610
{
public:
    UnkType_10d09ff0_016610 Unk_10916610();

private:
    unsigned char unk_00[0x08];
    UnkType_10916610_08* unk_08;
};

// UnkType_10916610::Unk_10916610
UnkType_10d09ff0_016610 UnkType_10916610::Unk_10916610()
{
    return unk_08->unk_40.Unk_10d09ff0(unk_08->unk_40.Unk_10d0a520(this));
}

// Method at VA 0x10916700: counts the links from the object at 0x0c, following the pointer at 0x0c
// of each, until it reaches the object virtual slot 57 (vtable offset 0xe4) of the object at 0x08
// returns, asking again at each step. The class, member and method names are invented; the offsets
// and the slot are the binary's.

class UnkType_10916700_Link
{
public:
    unsigned char unk_00[0x0c];
    UnkType_10916700_Link* unk_0c;
};

class UnkType_10916700_08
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual UnkType_10916700_Link* VirtualSlot57();
};

class UnkType_10916700
{
public:
    int Unk_10916700();

private:
    unsigned char unk_00[0x08];
    UnkType_10916700_08* unk_08;
    UnkType_10916700_Link* unk_0c;
};

// UnkType_10916700::Unk_10916700
int UnkType_10916700::Unk_10916700()
{
    UnkType_10916700_Link* Link = unk_0c;
    int Count = 0;
    while ( Link != unk_08->VirtualSlot57() )
    {
        Link = Link->unk_0c;
        Count++;
    }
    return Count;
}

// Method at VA 0x10916dc0: passes its argument to virtual slot 7 (vtable offset 0x1c) of each
// object in the pointer array at 0x34 (count at 0x38). The class, member and method names are
// invented; the offsets and the slot are the binary's.

class UnkType_10916dc0_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(int Value);
};

class UnkType_10916dc0
{
public:
    void Unk_10916dc0(int Value);

private:
    unsigned char unk_00[0x34];
    UnkType_10916dc0_Item** unk_34;
    int unk_38;
};

// UnkType_10916dc0::Unk_10916dc0
void UnkType_10916dc0::Unk_10916dc0(int Value)
{
    for ( int i = 0; i < unk_38; i++ )
    {
        unk_34[i]->VirtualSlot7(Value);
    }
}

// Method at VA 0x10917420: returns the index of the first value in the array at 0x00 (count at
// 0x04) equal to the one its argument refers to; when there is none, adds one element of four bytes
// through the method at VA 0x10917460, stores the value there and returns its index. The class,
// member and method names are invented; the offsets, the size and the address are the binary's.

class UnkType_10917420
{
public:
    int Unk_10917420(const int& Item);
    int Unk_10917460(int Count, int ElementSize);

private:
    int* unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10917420::Unk_10917420
int UnkType_10917420::Unk_10917420(const int& Item)
{
    for ( int i = 0; i < unk_04; i++ )
    {
        if ( unk_00[i] == Item )
        {
            return i;
        }
    }
    int Index = Unk_10917460(1, sizeof(int));
    unk_00[Index] = Item;
    return Index;
}

// Method at VA 0x10918c80 taking a value it does not read: deletes each object in the pointer array
// at 0x28 (count at 0x2c) that exists through its virtual destructor (slot 1), passes 0 to the
// method at VA 0x10918cd0 of the array, clears the value at 0x24 and calls virtual slot 10 (vtable
// offset 0x28). The class, member and method names are invented; the offsets, the slots and the
// address are the binary's.

class UnkType_10918c80_Item
{
public:
    virtual void VirtualSlot0();
    virtual ~UnkType_10918c80_Item();
};

class UnkType_10918cd0_018c80
{
public:
    void Unk_10918cd0(int Slack);

    UnkType_10918c80_Item** unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10918c80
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

    void Unk_10918c80(int);

private:
    unsigned char unk_04[0x24 - 0x04];
    int unk_24;
    UnkType_10918cd0_018c80 unk_28;
};

// UnkType_10918c80::Unk_10918c80
void UnkType_10918c80::Unk_10918c80(int)
{
    for ( int i = 0; i < unk_28.unk_04; i++ )
    {
        delete unk_28.unk_00[i];
    }
    unk_28.Unk_10918cd0(0);
    unk_24 = 0;
    VirtualSlot10();
}

// Method at VA 0x10918f80: deletes each object in the pointer array at 0x28 (count at 0x2c) that
// exists through its virtual destructor (slot 1), empties the array (count and capacity 0, data
// reallocated through virtual slot 1 of the allocator the global at VA 0x111c88a0 points to, tagged
// "FArray"), clears the value at 0x24 and calls virtual slot 10 (vtable offset 0x28); then, when
// the object at 0x0c is set and is not the one virtual slot 57 (offset 0xe4) of the object at 0x08
// returns, passes its argument to that object's virtual slot 12 (offset 0x30). The class, member
// and method names are invented; the offsets, the tag and the slots are the binary's.

class UnkType_10918f80_Item
{
public:
    virtual void VirtualSlot0();
    virtual ~UnkType_10918f80_Item();
};

class UnkType_111c88a0_018f80
{
public:
    void Empty()
    {
        unk_04 = 0;
        unk_08 = 0;
        unk_00 = static_cast<UnkType_10918f80_Item**>(GUnk_111c88a0->Realloc(unk_00, 0,
                                                                                L"FArray"));
    }

    UnkType_10918f80_Item** unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10918f80_0c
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
    virtual void VirtualSlot12(int Value);
};

class UnkType_10918f80_08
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual UnkType_10918f80_0c* VirtualSlot57();
};

class UnkType_10918f80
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

    void Unk_10918f80(int Value);

private:
    int unk_04;
    UnkType_10918f80_08* unk_08;
    UnkType_10918f80_0c* unk_0c;
    unsigned char unk_10[0x24 - 0x10];
    int unk_24;
    UnkType_111c88a0_018f80 unk_28;
};

// UnkType_10918f80::Unk_10918f80
void UnkType_10918f80::Unk_10918f80(int Value)
{
    for ( int i = 0; i < unk_28.unk_04; i++ )
    {
        delete unk_28.unk_00[i];
    }
    unk_28.Empty();
    unk_24 = 0;
    VirtualSlot10();
    if ( unk_0c && unk_0c != unk_08->VirtualSlot57() )
    {
        unk_0c->VirtualSlot12(Value);
    }
}

// Method at VA 0x10919990: passes the archive its argument refers to to virtual slot 7 (vtable
// offset 0x1c) of each object in the pointer array at 0x34 (count at 0x38), then passes the member
// at 0x40 to virtual slot 7 of the archive and the member at 0x44 to virtual slot 6 of the archive
// that returns. The class, member and method names are invented; the offsets and the slots are the
// binary's.

class UnkType_10919990_6
{
public:
    int unk_00;
};

class UnkType_10919990_7
{
public:
    int unk_00;
};

class UnkType_10919990_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual UnkType_10919990_Archive& VirtualSlot6(UnkType_10919990_6& Value);
    virtual UnkType_10919990_Archive& VirtualSlot7(UnkType_10919990_7& Value);
};

class UnkType_10919990_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(UnkType_10919990_Archive& Archive);
};

class UnkType_10919990
{
public:
    void Unk_10919990(UnkType_10919990_Archive& Archive);

private:
    unsigned char unk_00[0x34];
    UnkType_10919990_Item** unk_34;
    int unk_38;
    int unk_3c;
    UnkType_10919990_7 unk_40;
    UnkType_10919990_6 unk_44;
};

// UnkType_10919990::Unk_10919990
void UnkType_10919990::Unk_10919990(UnkType_10919990_Archive& Archive)
{
    for ( int i = 0; i < unk_38; i++ )
    {
        unk_34[i]->VirtualSlot7(Archive);
    }
    Archive.VirtualSlot7(unk_40).VirtualSlot6(unk_44);
}

// Method at VA 0x10919c30: calls the method at VA 0x10918d10 and then the method at VA 0x109155e0
// on the same object. The class and method names are invented; the addresses are the binary's.

class UnkType_10919c30
{
public:
    void Unk_10919c30();
    void Unk_10918d10();
    void Unk_109155e0();
};

// UnkType_10919c30::Unk_10919c30
void UnkType_10919c30::Unk_10919c30()
{
    Unk_10918d10();
    Unk_109155e0();
}

// Method at VA 0x10919e40: passes this object and its argument to its virtual slot 28 (vtable
// offset 0x70), then calls its virtual slots 39 (offset 0x9c) and 10 (offset 0x28). The class and
// method names are invented; the slots are the binary's.

class UnkType_10919e40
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28(UnkType_10919e40* Object, int Value);
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();

    void Unk_10919e40(int Value);
};

// UnkType_10919e40::Unk_10919e40
void UnkType_10919e40::Unk_10919e40(int Value)
{
    VirtualSlot28(this, Value);
    VirtualSlot39();
    VirtualSlot10();
}

// Method at VA 0x1091a0d0: passes the archive its argument refers to to virtual slot 7 (vtable
// offset 0x1c) of each object in the pointer array at 0x34 (count at 0x38), then passes the member
// at 0x40 to virtual slot 6 of the archive and the member at 0x70 to virtual slot 7 of the archive
// that returns. The class, member and method names are invented; the offsets and the slots are the
// binary's.

class UnkType_1091a0d0_6
{
public:
    int unk_00;
};

class UnkType_1091a0d0_7
{
public:
    int unk_00;
};

class UnkType_1091a0d0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual UnkType_1091a0d0_Archive& VirtualSlot6(UnkType_1091a0d0_6& Value);
    virtual UnkType_1091a0d0_Archive& VirtualSlot7(UnkType_1091a0d0_7& Value);
};

class UnkType_1091a0d0_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(UnkType_1091a0d0_Archive& Archive);
};

class UnkType_1091a0d0
{
public:
    void Unk_1091a0d0(UnkType_1091a0d0_Archive& Archive);

private:
    unsigned char unk_00[0x34];
    UnkType_1091a0d0_Item** unk_34;
    int unk_38;
    int unk_3c;
    UnkType_1091a0d0_6 unk_40;
    unsigned char unk_44[0x70 - 0x44];
    UnkType_1091a0d0_7 unk_70;
};

// UnkType_1091a0d0::Unk_1091a0d0
void UnkType_1091a0d0::Unk_1091a0d0(UnkType_1091a0d0_Archive& Archive)
{
    for ( int i = 0; i < unk_38; i++ )
    {
        unk_34[i]->VirtualSlot7(Archive);
    }
    Archive.VirtualSlot6(unk_40).VirtualSlot7(unk_70);
}

// Method at VA 0x1091aaa0: calls virtual slot 38 (vtable offset 0x98) when its argument is 0;
// deletes the objects at 0x4c, 0x50, 0x54 and 0x58 through their virtual destructors (slot 1) and
// clears the pointers; then passes its argument to the method at VA 0x10918f80. The class, member
// and method names are invented; the offsets, the slots and the address are the binary's.

class UnkType_1091aaa0_Item
{
public:
    virtual void VirtualSlot0();
    virtual ~UnkType_1091aaa0_Item();
};

class UnkType_1091aaa0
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();

    void Unk_1091aaa0(int Flag);
    void Unk_10918f80(int Flag);

private:
    unsigned char unk_04[0x48];
    UnkType_1091aaa0_Item* unk_4c;
    UnkType_1091aaa0_Item* unk_50;
    UnkType_1091aaa0_Item* unk_54;
    UnkType_1091aaa0_Item* unk_58;
};

// UnkType_1091aaa0::Unk_1091aaa0
void UnkType_1091aaa0::Unk_1091aaa0(int Flag)
{
    if ( !Flag )
    {
        VirtualSlot38();
    }
    delete unk_4c;
    unk_4c = 0;
    delete unk_50;
    unk_50 = 0;
    delete unk_54;
    unk_54 = 0;
    delete unk_58;
    unk_58 = 0;
    Unk_10918f80(Flag);
}

// Method at VA 0x1091ab10: calls the method at VA 0x10918d10 and then the method at VA 0x109155e0
// on the same object. The class and method names are invented; the addresses are the binary's.

class UnkType_1091ab10
{
public:
    void Unk_1091ab10();
    void Unk_10918d10();
    void Unk_109155e0();
};

// UnkType_1091ab10::Unk_1091ab10
void UnkType_1091ab10::Unk_1091ab10()
{
    Unk_10918d10();
    Unk_109155e0();
}

// Method at VA 0x1091b640: calls the method at VA 0x10918d10 and then the method at VA 0x109155e0
// on the same object. The class and method names are invented; the addresses are the binary's.

class UnkType_1091b640
{
public:
    void Unk_1091b640();
    void Unk_10918d10();
    void Unk_109155e0();
};

// UnkType_1091b640::Unk_1091b640
void UnkType_1091b640::Unk_1091b640()
{
    Unk_10918d10();
    Unk_109155e0();
}

// Method at VA 0x1091ced0: passes the archive its argument refers to to virtual slot 7 (vtable
// offset 0x1c) of each object in the pointer array at 0x34 (count at 0x38), then passes the member
// at 0x50 to virtual slot 6 of the archive, the member at 0x60 to its virtual slot 7 and the member
// at 0x64 to virtual slot 6 of the archive that returns. The class, member and method names are
// invented; the offsets and the slots are the binary's.

class UnkType_1091ced0_6
{
public:
    int unk_00;
};

class UnkType_1091ced0_7
{
public:
    int unk_00;
};

class UnkType_1091ced0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual UnkType_1091ced0_Archive& VirtualSlot6(UnkType_1091ced0_6& Value);
    virtual UnkType_1091ced0_Archive& VirtualSlot7(UnkType_1091ced0_7& Value);
};

class UnkType_1091ced0_Item
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(UnkType_1091ced0_Archive& Archive);
};

class UnkType_1091ced0
{
public:
    void Unk_1091ced0(UnkType_1091ced0_Archive& Archive);

private:
    unsigned char unk_00[0x34];
    UnkType_1091ced0_Item** unk_34;
    int unk_38;
    int unk_3c;
    unsigned char unk_40[0x50 - 0x40];
    UnkType_1091ced0_6 unk_50;
    unsigned char unk_54[0x60 - 0x54];
    UnkType_1091ced0_7 unk_60;
    UnkType_1091ced0_6 unk_64;
};

// UnkType_1091ced0::Unk_1091ced0
void UnkType_1091ced0::Unk_1091ced0(UnkType_1091ced0_Archive& Archive)
{
    for ( int i = 0; i < unk_38; i++ )
    {
        unk_34[i]->VirtualSlot7(Archive);
    }
    Archive.VirtualSlot6(unk_50);
    Archive.VirtualSlot7(unk_60).VirtualSlot6(unk_64);
}
