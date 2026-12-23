// hk_simulation_island.cpp -- functions at file offsets 0x555790 to 0x564c60.

// Thiscall method at VA 0x10e55790: takes the end of Link that is not the object at 0x04 (each end
// points at the part at 0x10 of a node), and unless the byte at 0x40 of that node's object at 0x20
// is set, passes Link to the method at VA 0x10e55820 of that object's owner (0x44) and adds the
// owner to the pointer array at 0x08 when it is not already there (growing it through VA
// 0x10dfc430). All names are invented; the addresses are the binary's.

struct UnkType_10e55790_Link;
class UnkType_10e55790_Owner;
struct UnkType_10e55790_Array;

void Unk_10dfc430(UnkType_10e55790_Array* Array, int ElementSize);

class UnkType_10e55790_Owner
{
public:
    void Unk_10e55820(UnkType_10e55790_Link* Link);
};

struct UnkType_10e55790_State
{
    int unk_00[16];
    unsigned char unk_40;
    UnkType_10e55790_Owner* unk_44;
};

struct UnkType_10e55790_Front
{
    int unk_00[4];
};

struct UnkType_10e55790_End
{
    int unk_00[4];
};

struct UnkType_10e55790_Node : public UnkType_10e55790_Front, public UnkType_10e55790_End
{
    UnkType_10e55790_State* unk_20;
};

struct UnkType_10e55790_Link
{
    UnkType_10e55790_End* unk_00;
    UnkType_10e55790_End* unk_04;
};

struct UnkType_10e55790_Array
{
    UnkType_10e55790_Owner** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e55790_Array::Find
    // guess: returns the index of Item, or -1.
    int Find(UnkType_10e55790_Owner* Item)
    {
        for ( int Index = 0; Index < unk_04; Index++ )
        {
            if ( unk_00[Index] == Item )
            {
                return Index;
            }
        }
        return -1;
    }

    // UnkType_10e55790_Array::Add
    // guess: appends one pointer, growing the storage through VA 0x10dfc430 when it is full.
    void Add(UnkType_10e55790_Owner* Item)
    {
        if ( unk_04 == ( unk_08 & 0x7fffffff ) )
        {
            Unk_10dfc430(this, 4);
        }
        unk_00[unk_04] = Item;
        unk_04++;
    }
};

class UnkType_10e55790
{
public:
    void Unk_10e55790(UnkType_10e55790_Link* Link);

private:
    int unk_00;
    UnkType_10e55790_Node* unk_04;
    UnkType_10e55790_Array unk_08;
};

// UnkType_10e55790::Unk_10e55790
void UnkType_10e55790::Unk_10e55790(UnkType_10e55790_Link* Link)
{
    UnkType_10e55790_End* Self = unk_04;
    UnkType_10e55790_End* Other = Link->unk_00 == Self ? Link->unk_04 : Link->unk_00;

    UnkType_10e55790_State* State = static_cast<UnkType_10e55790_Node*>(Other)->unk_20;

    if ( State->unk_40 )
    {
        return;
    }

    UnkType_10e55790_Owner* Owner = State->unk_44;

    Owner->Unk_10e55820(Link);
    if ( unk_08.Find(Owner) == -1 )
    {
        unk_08.Add(Owner);
    }
}

// Thiscall method at VA 0x10e63df0: the inverse of VA 0x10e64c00. It removes the object it is given
// from the pointer array at 0x3c by moving the last element into its slot (index at 0x58 of each
// object), clears the object's owner (0x44) and index, passes the negated result of the sixth
// virtual method of the object's member at 0x3c to the fifth virtual method of this object and sets
// the byte at 0x28. The class and method names are invented.

struct UnkType_10e64c00_Array;
struct UnkType_10e64c00_Item;

void Unk_10dfc430(UnkType_10e64c00_Array* Array, int ElementSize);

struct UnkType_10e64c00_Array
{
    UnkType_10e64c00_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e64c00_Array::Add
    // guess: appends one pointer, growing the storage through VA 0x10dfc430 when it is full.
    void Add(UnkType_10e64c00_Item* Item)
    {
        if ( unk_04 == ( unk_08 & 0x7fffffff ) )
        {
            Unk_10dfc430(this, 4);
        }
        unk_00[unk_04] = Item;
        unk_04++;
    }
};

class UnkType_10e64c00_3c
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5();
};

class UnkType_10e64c00;

struct UnkType_10e64c00_Item
{
    int unk_00[15];
    UnkType_10e64c00_3c* unk_3c;
    int unk_40;
    UnkType_10e64c00* unk_44;
    int unk_48[4];
    int unk_58;
};

class UnkType_10e64c00
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int Value);

    void Unk_10e63df0(UnkType_10e64c00_Item* Item);
    void Unk_10e64c00(UnkType_10e64c00_Item* Item);

private:
    int unk_04[9];
    unsigned char unk_28;
    unsigned char unk_29;
    unsigned char unk_2a;
    unsigned char unk_2b;
    int unk_2c[4];
    UnkType_10e64c00_Array unk_3c;
};

// UnkType_10e64c00::Unk_10e63df0
void UnkType_10e64c00::Unk_10e63df0(UnkType_10e64c00_Item* Item)
{
    unk_3c.unk_00[Item->unk_58] = unk_3c.unk_00[unk_3c.unk_04 - 1];
    unk_3c.unk_00[Item->unk_58]->unk_58 = Item->unk_58;
    unk_3c.unk_04--;
    Item->unk_44 = 0;
    Item->unk_58 = -1;
    VirtualSlot4(-Item->unk_3c->VirtualSlot5());
    unk_28 = 1;
}

// Thiscall method at VA 0x10e63e50: removes Item from the pointer array at 0x58 (closing the gap),
// has Item fill in a record of four words through its eleventh virtual method, passes Item and the
// record to this object's fourth virtual method, sets the byte at 0x28, clears Item's word at 0x14
// and drops one reference to Item (the word at 6), deleting it when none is left. All names are
// invented; the addresses are the binary's.

struct UnkType_10e63e50_Record
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

class UnkType_10e63e50_Item
{
public:
    virtual ~UnkType_10e63e50_Item();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10(UnkType_10e63e50_Record* Record);

    // UnkType_10e63e50_Item::Release
    // guess: drops one reference and deletes the item when none is left.
    void Release()
    {
        unk_06--;
        if ( unk_06 == 0 )
        {
            delete this;
        }
    }

    short unk_04;
    short unk_06;
    int unk_08[3];
    int unk_14;
};

struct UnkType_10e63e50_Array
{
    UnkType_10e63e50_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e63e50_Array::Find
    // guess: returns the index of Item, or -1.
    int Find(UnkType_10e63e50_Item* Item)
    {
        for ( int Index = 0; Index < unk_04; Index++ )
        {
            if ( unk_00[Index] == Item )
            {
                return Index;
            }
        }
        return -1;
    }

    // UnkType_10e63e50_Array::Remove
    // guess: removes the entry at Index, moving the later entries down.
    void Remove(int Index)
    {
        unk_04--;
        for ( int Later = Index; Later < unk_04; Later++ )
        {
            unk_00[Later] = unk_00[Later + 1];
        }
    }
};

class UnkType_10e63e50
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3(UnkType_10e63e50_Item* Item, UnkType_10e63e50_Record* Record);

    void Unk_10e63e50(UnkType_10e63e50_Item* Item);

private:
    int unk_04[9];
    unsigned char unk_28;
    int unk_2c[11];
    UnkType_10e63e50_Array unk_58;
};

// UnkType_10e63e50::Unk_10e63e50
void UnkType_10e63e50::Unk_10e63e50(UnkType_10e63e50_Item* Item)
{
    UnkType_10e63e50_Record Record;

    unk_58.Remove(unk_58.Find(Item));
    Item->VirtualSlot10(&Record);
    VirtualSlot3(Item, &Record);
    unk_28 = 1;
    Item->unk_14 = 0;
    Item->Release();
}

// File offset 0x564860, VA 0x10e64860: it finds Item in the pointer array at offset 0x4c (count at
// offset 0x50), removes it by shifting the later entries down, clears the item's int at offset 0x10
// and sets the byte at offset 0x28. An absent item gives index -1. The class, structure, method and
// member names are invented; the offset and the bytes are the binary's.

struct UnkType_10e64860_Item
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
};

struct UnkType_10e64860_Array
{
    UnkType_10e64860_Item** Data;
    int Num;

    int FindIndex(UnkType_10e64860_Item* Item) const
    {
        int i;

        for ( i = 0; i < Num; i++ )
        {
            if ( Data[i] == Item )
            {
                return i;
            }
        }
        return -1;
    }

    void RemoveAt(int Index)
    {
        int i;

        Num--;
        for ( i = Index; i < Num; i++ )
        {
            Data[i] = Data[i + 1];
        }
    }
};

class UnkType_10e64860
{
public:
    unsigned char unk_0[0x28];
    bool unk_28;
    unsigned char unk_29[0x23];
    UnkType_10e64860_Array unk_4c;

    void Unk_10e64860(UnkType_10e64860_Item* Item);
};

// UnkType_10e64860::Unk_10e64860
void UnkType_10e64860::Unk_10e64860(UnkType_10e64860_Item* Item)
{
    unk_4c.RemoveAt(unk_4c.FindIndex(Item));
    Item->unk_10 = 0;
    unk_28 = true;
}

// Thiscall method at VA 0x10e64c60: appends the object it is given to the pointer array at 0x58,
// fills a 16-byte record through the object's eleventh virtual method and passes both to this
// object's third virtual method, then takes a reference to the object (count at 0x06) and makes
// this object its owner (member at 0x14). The class and method names are invented.

struct UnkType_10e64c60_Array;
class UnkType_10e64c60_Item;

void Unk_10dfc430(UnkType_10e64c60_Array* Array, int ElementSize);

struct UnkType_10e64c60_Array
{
    UnkType_10e64c60_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e64c60_Array::Add
    // guess: appends one pointer, growing the storage through VA 0x10dfc430 when it is full.
    void Add(UnkType_10e64c60_Item* Item)
    {
        if ( unk_04 == ( unk_08 & 0x7fffffff ) )
        {
            Unk_10dfc430(this, 4);
        }
        unk_00[unk_04] = Item;
        unk_04++;
    }
};

struct UnkType_10e64c60_Record
{
    int unk_00[4];
};

class UnkType_10e64c60;

class UnkType_10e64c60_Item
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
    virtual void VirtualSlot10(UnkType_10e64c60_Record* Record);

    short unk_04;
    short unk_06;
    int unk_08[3];
    UnkType_10e64c60* unk_14;
};

class UnkType_10e64c60
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(UnkType_10e64c60_Item* Item, UnkType_10e64c60_Record* Record);

    void Unk_10e64c60(UnkType_10e64c60_Item* Item);

private:
    int unk_04[0x54 / 4];
    UnkType_10e64c60_Array unk_58;
};

// UnkType_10e64c60::Unk_10e64c60
void UnkType_10e64c60::Unk_10e64c60(UnkType_10e64c60_Item* Item)
{
    UnkType_10e64c60_Record Record;
    unk_58.Add(Item);
    Item->VirtualSlot10(&Record);
    VirtualSlot2(Item, &Record);
    Item->unk_06++;
    Item->unk_14 = this;
}
