// hk_world.cpp -- functions at file offsets 0x553c10 to 0x559a10.

// Thiscall method at VA 0x10e53c10. While the byte at 0x12c is 1, it appends Item to the pointer
// array at 0xfc (growing it through VA 0x10dfc430), counts a reference on Item (the word at 6) and
// sets Handled to false. Otherwise it picks the object at 0x44 of the object at 0x0c of Item, or of
// the one at 0x10 when the first one's word at 0x24 is -1, passes this object and Item to VA
// 0x10e669e0, hands Item to the picked object's second virtual method and sets Handled to true. It
// returns Handled. All names are invented; the addresses are the binary's.

class UnkType_10e53c10;
struct UnkType_10e53c10_Item;
struct UnkType_10e53c10_Array;

void Unk_10dfc430(UnkType_10e53c10_Array* Array, int ElementSize);

void Unk_10e669e0(UnkType_10e53c10* Owner, UnkType_10e53c10_Item* Item);

struct UnkType_10e53c10_Array
{
    UnkType_10e53c10_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e53c10_Array::Add
    // guess: appends one pointer, growing the storage through VA 0x10dfc430 when it is full.
    void Add(UnkType_10e53c10_Item* Item)
    {
        if ( unk_04 == ( unk_08 & 0x7fffffff ) )
        {
            Unk_10dfc430(this, 4);
        }
        unk_00[unk_04] = Item;
        unk_04++;
    }
};

class UnkType_10e53c10_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(UnkType_10e53c10_Item* Item);

private:
    int unk_04[8];

public:
    int unk_24;
};

struct UnkType_10e53c10_Side
{
    int unk_00[17];
    UnkType_10e53c10_Target* unk_44;
};

struct UnkType_10e53c10_Item
{
    int unk_00;
    short unk_04;
    short unk_06;
    int unk_08;
    UnkType_10e53c10_Side* unk_0c;
    UnkType_10e53c10_Side* unk_10;
};

class UnkType_10e53c10
{
public:
    bool* Unk_10e53c10(bool* Handled, UnkType_10e53c10_Item* Item);

private:
    int unk_00[0xfc / 4];
    UnkType_10e53c10_Array unk_fc;
    int unk_108[9];
    unsigned char unk_12c;
};

// UnkType_10e53c10::Unk_10e53c10
bool* UnkType_10e53c10::Unk_10e53c10(bool* Handled, UnkType_10e53c10_Item* Item)
{
    if ( unk_12c == 1 )
    {
        unk_fc.Add(Item);
        Item->unk_06++;
        *Handled = false;
        return Handled;
    }

    UnkType_10e53c10_Target* Target = Item->unk_0c->unk_44;

    if ( Target->unk_24 == -1 )
    {
        Target = Item->unk_10->unk_44;
    }
    Unk_10e669e0(this, Item);
    Target->VirtualSlot1(Item);
    *Handled = true;
    return Handled;
}

// Thiscall method at VA 0x10e54280: for every object in the pointer array at 0x108 (count at
// 0x10c), passes its member at 0x44 to the method at VA 0x10e540d0 when that member is set and its
// byte at 0x29 is nonzero, then drops one reference to the object (count at 0x06, deleted at zero);
// finally empties the array. All names are invented.

struct UnkType_10e54280_Owner
{
    int unk_00[10];
    char unk_28;
    char unk_29;
};

class UnkType_10e54280_Item
{
public:
    virtual ~UnkType_10e54280_Item();

    // UnkType_10e54280_Item::Release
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
    int unk_08[15];
    UnkType_10e54280_Owner* unk_44;
};

class UnkType_10e54280
{
public:
    void Unk_10e540d0(UnkType_10e54280_Owner* Owner);
    void Unk_10e54280();

private:
    int unk_00[0x108 / 4];
    UnkType_10e54280_Item** unk_108;
    int unk_10c;
};

// UnkType_10e54280::Unk_10e54280
void UnkType_10e54280::Unk_10e54280()
{
    for ( int Index = 0; Index < unk_10c; Index++ )
    {
        UnkType_10e54280_Owner* Owner = unk_108[Index]->unk_44;
        if ( Owner && Owner->unk_29 )
        {
            Unk_10e540d0(Owner);
        }
        unk_108[Index]->Release();
    }
    unk_10c = 0;
}

// Thiscall method at VA 0x10e57a40. With the byte at 0x12c set to 1 for the duration, it numbers
// Item (the word at 0x20) from the counter at 0x134 counting down when Item's byte at 0x40 is set,
// or from the counter at 0x130 counting up otherwise, then passes Item to the methods at VA
// 0x10e53b10 and VA 0x10e55b50. It then restores the byte, counts a reference on Item (the word at
// 6), passes this object and Item to VA 0x10e667b0 and returns Item. All names are invented; the
// addresses are the binary's.

class UnkType_10e57a40;
struct UnkType_10e57a40_Item;

void Unk_10e667b0(UnkType_10e57a40* Owner, UnkType_10e57a40_Item* Item);

struct UnkType_10e57a40_Item
{
    int unk_00;
    short unk_04;
    short unk_06;
    int unk_08[6];
    int unk_20;
    int unk_24[7];
    unsigned char unk_40;
};

class UnkType_10e57a40
{
public:
    UnkType_10e57a40_Item* Unk_10e57a40(UnkType_10e57a40_Item* Item);

private:
    void Unk_10e53b10(UnkType_10e57a40_Item* Item);
    void Unk_10e55b50(UnkType_10e57a40_Item* Item);

    int unk_00[0x12c / 4];
    char unk_12c;
    int unk_130;
    int unk_134;
};

// UnkType_10e57a40::Unk_10e57a40
UnkType_10e57a40_Item* UnkType_10e57a40::Unk_10e57a40(UnkType_10e57a40_Item* Item)
{
    int Saved = unk_12c;

    unk_12c = 1;
    Item->unk_20 = Item->unk_40 ? unk_134-- : unk_130++;
    Unk_10e53b10(Item);
    Unk_10e55b50(Item);
    unk_12c = Saved;
    Item->unk_06++;
    Unk_10e667b0(this, Item);
    return Item;
}

// Thiscall method at VA 0x10e580e0. While the byte at 0x12c is 1, it appends Item to the pointer
// array at 0xf0 (growing it through VA 0x10dfc430), counts a reference on Item (the word at 6) and
// sets Handled to false. Otherwise it calls the method at VA 0x10e57ee0 when the word at 0x24 is
// positive, passes Item to the method at VA 0x10e56060, calls Item's method at VA 0x10e54b90,
// passes Item to the method at VA 0x10e561e0 and sets Handled to true. It returns Handled. All
// names are invented; the addresses are the binary's.

struct UnkType_10e580e0_Item;
struct UnkType_10e580e0_Array;

void Unk_10dfc430(UnkType_10e580e0_Array* Array, int ElementSize);

struct UnkType_10e580e0_Array
{
    UnkType_10e580e0_Item** unk_00;
    int unk_04;
    int unk_08;

    // UnkType_10e580e0_Array::Add
    // guess: appends one pointer, growing the storage through VA 0x10dfc430 when it is full.
    void Add(UnkType_10e580e0_Item* Item)
    {
        if ( unk_04 == ( unk_08 & 0x7fffffff ) )
        {
            Unk_10dfc430(this, 4);
        }
        unk_00[unk_04] = Item;
        unk_04++;
    }
};

struct UnkType_10e580e0_Item
{
    void Unk_10e54b90();

    int unk_00;
    short unk_04;
    short unk_06;
};

class UnkType_10e580e0
{
public:
    bool* Unk_10e580e0(bool* Handled, UnkType_10e580e0_Item* Item);

private:
    void Unk_10e57ee0();
    void Unk_10e56060(UnkType_10e580e0_Item* Item);
    void Unk_10e561e0(UnkType_10e580e0_Item* Item);

    int unk_00[9];
    int unk_24;
    int unk_28[0xc8 / 4];
    UnkType_10e580e0_Array unk_f0;
    int unk_fc[0x30 / 4];
    unsigned char unk_12c;
};

// UnkType_10e580e0::Unk_10e580e0
bool* UnkType_10e580e0::Unk_10e580e0(bool* Handled, UnkType_10e580e0_Item* Item)
{
    if ( unk_12c == 1 )
    {
        unk_f0.Add(Item);
        Item->unk_06++;
        *Handled = false;
        return Handled;
    }
    if ( unk_24 > 0 )
    {
        Unk_10e57ee0();
    }
    Unk_10e56060(Item);
    Item->Unk_10e54b90();
    Unk_10e561e0(Item);
    *Handled = true;
    return Handled;
}

// Method at VA 0x10e59a10: builds a pair of Scale and its reciprocal and passes it to the methods
// at VA 0x10e587b0 and 0x10e589f0. The class, member, method and parameter names are invented; the
// addresses are the binary's.

class UnkType_10e59a10_Pair
{
public:
    float unk_0;
    float unk_4;
};

class UnkType_10e59a10
{
public:
    void Unk_10e587b0(UnkType_10e59a10_Pair* Pair);
    void Unk_10e589f0(UnkType_10e59a10_Pair* Pair);
    void Unk_10e59a10(float Scale);
};

// UnkType_10e59a10::Unk_10e59a10
void UnkType_10e59a10::Unk_10e59a10(float Scale)
{
    UnkType_10e59a10_Pair Pair;

    Pair.unk_0 = Scale;
    Pair.unk_4 = 1.0f / Scale;
    Unk_10e587b0(&Pair);
    Unk_10e589f0(&Pair);
}
