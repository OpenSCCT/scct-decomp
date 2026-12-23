// hk_collision_dispatcher.cpp -- functions at file offsets 0x538360 to 0x53bbe0.

// Thiscall method at VA 0x10e38360: stores the object it is given in every cell of one row and one
// column (both chosen by the index it is given) of the 8 by 8 grid of reference-counted object
// pointers at 0x0c, taking a reference for each store and dropping the one held by the replaced
// object (count at 0x06, deleted at zero). All names are invented.

class UnkType_10e38360_Item
{
public:
    virtual ~UnkType_10e38360_Item();

    // UnkType_10e38360_Item::AddRef
    void AddRef()
    {
        unk_06++;
    }

    // UnkType_10e38360_Item::Release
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
};

class UnkType_10e38360
{
public:
    void Unk_10e38360(UnkType_10e38360_Item* Item, int Index);

private:
    int unk_00;
    int unk_04;
    int unk_08;
    UnkType_10e38360_Item* unk_0c[8][8];
};

// UnkType_10e38360::Unk_10e38360
void UnkType_10e38360::Unk_10e38360(UnkType_10e38360_Item* Item, int Index)
{
    for ( int Other = 0; Other < 8; Other++ )
    {
        Item->AddRef();
        unk_0c[Other][Index]->Release();
        unk_0c[Other][Index] = Item;
        Item->AddRef();
        unk_0c[Index][Other]->Release();
        unk_0c[Index][Other] = Item;
    }
}

// Thiscall method at VA 0x10e38770: ORs the mask word of the second index into that of the first
// (words at 0x10c), then repeats for every pair in the array at 0x4d90 (count at 0x4d94) whose
// second member is the first index, one level deeper. guess: propagates a set of flags along links.
// All names are invented.

struct UnkType_10e38770_Link
{
    int unk_00;
    int unk_04;
};

class UnkType_10e38770
{
public:
    void Unk_10e38770(int Target, int Source, int Depth);

private:
    int unk_00[0x10c / 4];
    unsigned int unk_10c[(0x4d90 - 0x10c) / 4];
    UnkType_10e38770_Link* unk_4d90;
    int unk_4d94;
};

// UnkType_10e38770::Unk_10e38770
void UnkType_10e38770::Unk_10e38770(int Target, int Source, int Depth)
{
    unk_10c[Target] |= unk_10c[Source];
    for ( int Index = 0; Index < unk_4d94; Index++ )
    {
        UnkType_10e38770_Link& Link = unk_4d90[Index];
        if ( Link.unk_04 == Target )
        {
            Unk_10e38770(Link.unk_00, Link.unk_04, Depth + 1);
        }
    }
}

// Function at VA 0x10e3bbe0: calls the method at VA 0x10e38a80 on Target twelve times with fixed
// pairs of small numbers. guess: registers a table of pairings. All names are invented; the
// addresses and the numbers are the binary's.

class UnkType_10e3bbe0_Target
{
public:
    void Unk_10e38a80(int First, int Second);
};

// Unk_10e3bbe0
void Unk_10e3bbe0(UnkType_10e3bbe0_Target* Target)
{
    Target->Unk_10e38a80(0x4, 0x1);
    Target->Unk_10e38a80(0x5, 0x1);
    Target->Unk_10e38a80(0x6, 0x1);
    Target->Unk_10e38a80(0x7, 0x1);
    Target->Unk_10e38a80(0x8, 0x1);
    Target->Unk_10e38a80(0x17, 0x1);
    Target->Unk_10e38a80(0xb, 0x2);
    Target->Unk_10e38a80(0xa, 0x2);
    Target->Unk_10e38a80(0x13, 0x3);
    Target->Unk_10e38a80(0x1, 0x10);
    Target->Unk_10e38a80(0x12, 0xd);
    Target->Unk_10e38a80(0xe, 0xd);
}
