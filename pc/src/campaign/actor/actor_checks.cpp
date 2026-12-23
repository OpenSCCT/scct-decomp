// actor_checks.cpp -- functions at file offsets 0x8e050 to 0x194930.

// File offset 0x8e050, VA 0x1098e050: Unless its object has bit 0x20 and its argument bit 0x40000
// set in the flags at offset 0x2c, it returns 1 when the argument is in the chain of objects linked
// through offset 0xa8 starting at this one; otherwise 0. The class, method and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_1098e050
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0xa8 - 0x30];
    UnkType_1098e050* unk_a8;

    int Unk_1098e050(UnkType_1098e050* Other);
};

// UnkType_1098e050::Unk_1098e050
int UnkType_1098e050::Unk_1098e050(UnkType_1098e050* Other)
{
    if ( ( unk_2c & 0x20 ) && ( Other->unk_2c & 0x40000 ) )
    {
        return 0;
    }
    for ( UnkType_1098e050* Link = this; Link; Link = Link->unk_a8 )
    {
        if ( Link == Other )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x8fcf0, VA 0x1098fcf0: it sets the bit numbered by the byte at offset 0xb4 in the
// word array at offset 0x3ab0 of the object at offset 0x7c. The element count is not established.
// The class and method names are invented; the offset and the bytes are the binary's.

struct UnkType_1098fcf0_Bits
{
    unsigned char unk_00[0x3ab0];   // not read by this function
    unsigned int unk_3ab0[1];       // bit words; the element count is not established
};

class UnkType_1098fcf0
{
public:
    void UnkSetBit();

private:
    unsigned char unk_00[0x7c];     // not read by this function
    UnkType_1098fcf0_Bits *unk_7c;
    unsigned char unk_80[0x34];     // not read by this function
    unsigned char unk_b4;
};

// UnkType_1098fcf0::UnkSetBit
void UnkType_1098fcf0::UnkSetBit()
{
    int Index = unk_b4;
    unsigned int *Words = unk_7c->unk_3ab0;
    Words[Index >> 5] |= 1 << ( Index & 0x1f );
}

// Returns 1 when the argument is this or one of the objects reached from this through the pointers
// at offset 0xa8, otherwise 0. File offset 0x182270, VA 0x10a82270. The class and method names are
// invented; the offset is the binary's, and the pointee type is a guess.

class UnkNode_10a82270
{
public:
    int UnkMethod_10a82270(UnkNode_10a82270 *Target);

private:
    unsigned char unk_00[0xa8];     // not read by this function
    UnkNode_10a82270 *unk_a8;       // guess: next object in a chain
};

// UnkNode_10a82270::UnkMethod_10a82270
int UnkNode_10a82270::UnkMethod_10a82270(UnkNode_10a82270 *Target)
{
    UnkNode_10a82270 *node;

    node = this;
    while ( node != 0 )
    {
        if ( node == Target )
        {
            return 1;
        }
        node = node->unk_a8;
    }
    return 0;
}

// File offset 0x182ab0, VA 0x10a82ab0: when its argument is non-null it returns the first non-null
// entry of the pointer array at offset 0x28 (count at 0x2c) of the object at offset 0x7c whose word
// at offset 0x54 is the argument; otherwise null. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10a82ab0_Item
{
public:
    unsigned char unk_0[0x54];
    void* unk_54;
};

class UnkType_10a82ab0_List
{
public:
    unsigned char unk_0[0x28];
    UnkType_10a82ab0_Item** unk_28;
    int unk_2c;
};

class UnkType_10a82ab0
{
public:
    unsigned char unk_0[0x7c];
    UnkType_10a82ab0_List* unk_7c;

    UnkType_10a82ab0_Item* Unk_10a82ab0(void* Key);
};

// UnkType_10a82ab0::Unk_10a82ab0
UnkType_10a82ab0_Item* UnkType_10a82ab0::Unk_10a82ab0(void* Key)
{
    if ( Key )
    {
        for ( int i = 0; i < unk_7c->unk_2c; i++ )
        {
            if ( unk_7c->unk_28[i] && unk_7c->unk_28[i]->unk_54 == Key )
            {
                return unk_7c->unk_28[i];
            }
        }
    }
    return 0;
}

// File offset 0x186110, VA 0x10a86110: guess: sets the object at offset 0x228 to its argument when
// the argument is non-null and the check at VA 0x10a85b50 accepts it. While flag 0x2000000 at 0x30
// is set, the listener at 0x3a10 of the owner at 0x7c is told before (virtual slot 3) and after
// (virtual slot 2) the change. It then calls its method at VA 0x10993770. The class, member,
// parameter and callee names are invented; the offset and the bytes are the binary's.

class UnkType_10a86110;

class UnkType_10a86110_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(UnkType_10a86110* Object);
    virtual void VirtualSlot3(UnkType_10a86110* Object);
};

class UnkType_10a86110_Owner
{
public:
    unsigned char unk_0[0x3a10];
    UnkType_10a86110_Listener* unk_3a10;
};

class UnkType_10a86110_Value;

int Unk_10a85b50(UnkType_10a86110_Value* Value);

class UnkType_10a86110
{
public:
    unsigned char unk_0[0x30];
    unsigned int unk_30;
    unsigned char unk_34[0x7c - 0x34];
    UnkType_10a86110_Owner* unk_7c;
    unsigned char unk_80[0x228 - 0x80];
    UnkType_10a86110_Value* unk_228;

    void Unk_10a86110(UnkType_10a86110_Value* Value);
    void Unk_10993770();
};

// UnkType_10a86110::Unk_10a86110
void UnkType_10a86110::Unk_10a86110(UnkType_10a86110_Value* Value)
{
    if ( Value && Unk_10a85b50(Value) )
    {
        if ( unk_30 & 0x2000000 )
        {
            UnkType_10a86110_Listener* Listener = unk_7c->unk_3a10;
            if ( Listener )
            {
                Listener->VirtualSlot3(this);
            }
        }
        unk_228 = Value;
        if ( unk_30 & 0x2000000 )
        {
            UnkType_10a86110_Listener* Listener = unk_7c->unk_3a10;
            if ( Listener )
            {
                Listener->VirtualSlot2(this);
            }
        }
        Unk_10993770();
    }
}

// Free function at VA 0x10a93820: returns true when the byte at 0x2e4 of its argument is set, and
// otherwise whether the float at 0x24c is above 2^-23 (the float epsilon). The class, member and
// function names are invented; the offsets and the constant are the binary's.

class UnkType_10a93820
{
public:
    char unk_0[0x24c];
    float unk_24c;
    char unk_250[0x2e4 - 0x250];
    unsigned char unk_2e4;
};

// Unk_10a93820
bool Unk_10a93820(UnkType_10a93820* Object)
{
    if ( Object->unk_2e4 )
    {
        return true;
    }
    return Object->unk_24c > 1.1920929e-07f;
}

// File offset 0x193890, VA 0x10a93890: it returns 1 when bit 0x2000000 of the flags at offset 0x30
// is set and the word at offset 0x188 is nonzero, with either bit 0x80 or 0x40000 set in the flags
// at offset 0x2c or the byte at offset 0x4c equal to 10; otherwise 0. The class, method and member
// names are invented; the offset and the bytes are the binary's.

class UnkType_10a93890
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    int unk_30;
    unsigned char unk_34[0x4c - 0x34];
    unsigned char unk_4c;
    unsigned char unk_4d[0x188 - 0x4d];
    int unk_188;

    int Unk_10a93890();
};

// UnkType_10a93890::Unk_10a93890
int UnkType_10a93890::Unk_10a93890()
{
    if ( unk_30 & 0x2000000 )
    {
        if ( unk_188 && ( ( unk_2c & 0x80 ) || ( unk_2c & 0x40000 ) ) )
        {
            return 1;
        }
        if ( unk_4c == 10 && unk_188 )
        {
            return 1;
        }
    }
    return 0;
}

// File offset 0x1938d0, VA 0x10a938d0: it walks the chain of objects linked through offset 0xa8,
// starting at its own object (which may be null), and returns 1 when one of them has a nonzero word
// at offset 0x188 and bit 0x80 or 0x40000 set in the flags at offset 0x2c, else 0. The class,
// method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10a938d0
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
    unsigned char unk_30[0xa8 - 0x30];
    UnkType_10a938d0* unk_a8;
    unsigned char unk_ac[0x188 - 0xac];
    int unk_188;

    int Unk_10a938d0();
};

// UnkType_10a938d0::Unk_10a938d0
int UnkType_10a938d0::Unk_10a938d0()
{
    for ( UnkType_10a938d0* Link = this; Link; Link = Link->unk_a8 )
    {
        if ( Link->unk_188 && ( ( Link->unk_2c & 0x80 ) || ( Link->unk_2c & 0x40000 ) ) )
        {
            return 1;
        }
    }
    return 0;
}

// Returns 1 when the argument is this or one of the objects reached from this through the pointers
// at offset 0x28, otherwise 0. File offset 0x194930, VA 0x10a94930. The class and method names are
// invented; the offset is the binary's, and the pointee type is a guess.

class UnkNode_10a94930
{
public:
    int UnkMethod_10a94930(UnkNode_10a94930 *Target);

private:
    unsigned char unk_00[0x28];     // not read by this function
    UnkNode_10a94930 *unk_28;       // guess: next object in a chain
};

// UnkNode_10a94930::UnkMethod_10a94930
int UnkNode_10a94930::UnkMethod_10a94930(UnkNode_10a94930 *Target)
{
    UnkNode_10a94930 *node;

    node = this;
    while ( node != 0 )
    {
        if ( node == Target )
        {
            return 1;
        }
        node = node->unk_28;
    }
    return 0;
}
