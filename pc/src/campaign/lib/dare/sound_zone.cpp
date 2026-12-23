// sound_zone.cpp -- functions at file offsets 0x475360 to 0x4766d0.

// File offset 0x475360, VA 0x10d75360: it counts the 0x18-byte entries at 0x28 (count at 0x30)
// whose two object pointers at 0x4 and 0x8 are both set and disagree in their words at 0x1c, stores
// the count through Count when that is not null, and returns 1 when every entry was counted. The
// class, method, structure, member and parameter names are invented; the offsets and the bytes are
// the binary's.

struct UnkType_10d75360_Object
{
    unsigned char unk_0[0x1c];
    int unk_1c;
};

struct UnkType_10d75360_Entry
{
    int unk_0;
    UnkType_10d75360_Object* unk_4;
    UnkType_10d75360_Object* unk_8;
    unsigned char unk_c[0xc];
};

class UnkType_10d75360
{
public:
    int Unk_10d75360(unsigned int* Count) const;

    unsigned char unk_0[0x28];
    UnkType_10d75360_Entry* unk_28;
    int unk_2c;
    unsigned int unk_30;
};

// UnkType_10d75360::Unk_10d75360
int UnkType_10d75360::Unk_10d75360(unsigned int* Count) const
{
    unsigned int Found = 0;
    unsigned int Index;

    for ( Index = 0; Index < unk_30; Index++ )
    {
        if ( unk_28[Index].unk_4 != 0 && unk_28[Index].unk_8 != 0
            && unk_28[Index].unk_4->unk_1c != unk_28[Index].unk_8->unk_1c )
        {
            Found++;
        }
    }
    if ( Count != 0 )
    {
        *Count = Found;
    }
    return Found == unk_30;
}

// File offset 0x475500, VA 0x10d75500: it returns whichever of the words at 0x80 and 0x84 also
// appears at 0x80 or 0x84 of Other, the first one checked first, or 0. The class, method and member
// names are invented; the offsets and the bytes are the binary's.

class UnkType_10d75500
{
public:
    int Unk_10d75500(const UnkType_10d75500& Other) const;

    unsigned char unk_0[0x80];
    int unk_80;
    int unk_84;
};

// UnkType_10d75500::Unk_10d75500
int UnkType_10d75500::Unk_10d75500(const UnkType_10d75500& Other) const
{
    if ( unk_80 == Other.unk_80 || unk_80 == Other.unk_84 )
    {
        return unk_80;
    }
    if ( unk_84 == Other.unk_80 || unk_84 == Other.unk_84 )
    {
        return unk_84;
    }
    return 0;
}

// File offset 0x475570, VA 0x10d75570: it returns 1 unless the floats at 0x4 and 0x8 equal the
// argument's. The class, method and member names are invented; the offsets and the bytes are the
// binary's.

class UnkType_10d75570
{
public:
    int Unk_10d75570(const UnkType_10d75570& Other) const;

    int unk_0;
    float unk_4;
    float unk_8;
};

// UnkType_10d75570::Unk_10d75570
int UnkType_10d75570::Unk_10d75570(const UnkType_10d75570& Other) const
{
    return unk_4 != Other.unk_4 || unk_8 != Other.unk_8;
}

// Thiscall method at VA 0x10d766d0. It builds a local polymorphic object from its two arguments and
// walks the list whose first node is at 0x48, passing the object to the method at 0x10d75a90 of
// each node's item; it returns 0 at the first item that accepts it, else 1. The class, method and
// parameter names are invented.

class UnkType_10d766d0_Query
{
public:
    UnkType_10d766d0_Query(int First, int Second) : unk_4(First), unk_8(Second) {}
    virtual void VirtualSlot0();

private:
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_10d766d0_Item
{
public:
    int Unk_10d75a90(UnkType_10d766d0_Query* Query);
};

struct UnkType_10d766d0_Node
{
    UnkType_10d766d0_Node* unk_0;
    int unk_4;
    UnkType_10d766d0_Item* unk_8;
};

class UnkType_10d766d0
{
public:
    int Unk_10d766d0(int First, int Second);

private:
    unsigned char unk_0[0x48];
    UnkType_10d766d0_Node* unk_48;
};

// UnkType_10d766d0::Unk_10d766d0
int UnkType_10d766d0::Unk_10d766d0(int First, int Second)
{
    UnkType_10d766d0_Query Query(First, Second);
    UnkType_10d766d0_Node* Next;
    UnkType_10d766d0_Node* Node;

    Next = unk_48;
    while ( Next )
    {
        Node = Next;
        Next = Next->unk_0;
        if ( Node->unk_8->Unk_10d75a90(&Query) )
        {
            return 0;
        }
    }
    return 1;
}
