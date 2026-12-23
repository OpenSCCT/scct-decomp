// global_interaction_manager.cpp -- constructor or destructor of UGlobalInteractionManager.

// Constructor at VA 0x1099cc80 (vtable at VA 0x110c9850): runs the base class constructor at VA
// 0x10cd7930, zeroes the word at 0x28 and passes the 16 bytes at 0x2c, 0 and 16 to the function at
// VA 0x10ccad40. The class, member and function names are invented; the offsets and the addresses
// are the binary's.

void Unk_10ccad40(void* Dest, int Value, int Count);

class UnkType_1099cc80_Base
{
public:
    UnkType_1099cc80_Base();
    virtual ~UnkType_1099cc80_Base();

protected:
    unsigned char unk_04[0x28 - 0x04];
};

class UnkType_1099cc80 : public UnkType_1099cc80_Base
{
public:
    UnkType_1099cc80();
    virtual ~UnkType_1099cc80();

private:
    int unk_28;
    unsigned char unk_2c[0x10];
};

// UnkType_1099cc80::UnkType_1099cc80
UnkType_1099cc80::UnkType_1099cc80() : unk_28(0)
{
    Unk_10ccad40(unk_2c, 0, sizeof(unk_2c));
}

// Static function at VA 0x1099ce80 taking a block: when it is set, constructs an object in it with
// the class's inline constructor (vtable at VA 0x110c9850): runs the base class constructor at VA
// 0x10cd7930, zeroes the word at 0x28 and passes the 16 bytes at 0x2c, 0 and 16 to the function at
// VA 0x10ccad40. guess: the engine's InternalConstructor of a class. The class, member and function
// names are invented; the offsets and the addresses are the binary's.

inline void* operator new(unsigned int Size, void* Block)
{
    return Block;
}

class UnkType_1099ce80_Base
{
public:
    UnkType_1099ce80_Base();
    virtual ~UnkType_1099ce80_Base();

protected:
    unsigned char unk_04[0x28 - 0x04];
};

class UnkType_1099ce80 : public UnkType_1099ce80_Base
{
public:
    UnkType_1099ce80() : unk_28(0)
    {
        Unk_10ccad40(unk_2c, 0, sizeof(unk_2c));
    }

    virtual ~UnkType_1099ce80();

    static void Unk_1099ce80(void* Block);

private:
    int unk_28;
    unsigned char unk_2c[0x10];
};

// UnkType_1099ce80::Unk_1099ce80
void UnkType_1099ce80::Unk_1099ce80(void* Block)
{
    new(Block) UnkType_1099ce80;
}

// File offset 0x9d870, VA 0x1099d870: it returns the element of the int array at offset 0x28 at the
// index in its argument, or 0 when the index is negative or above the count at offset 0x2c less
// one. The class and method names are invented; the offset and the bytes are the binary's.

class UnkType_1099d870
{
public:
    int UnkGetItemChecked(int Index) const;

private:
    unsigned char unk_00[0x28];     // not read by this function
    int *unk_28;
    int unk_2c;
};

// UnkType_1099d870::UnkGetItemChecked
int UnkType_1099d870::UnkGetItemChecked(int Index) const
{
    if ( Index < 0 || Index > unk_2c - 1 )
    {
        return 0;
    }
    return unk_28[Index];
}
