// ai_controller.cpp -- virtual function 169 of AAIController.

// Returns 1 when the pointer argument is set and the byte at its offset 0x2c has bit 0x10,
// otherwise 0. The this pointer is not used. File offset 0x103320, VA 0x10a03320. The class and
// method names are invented; the offsets are the binary's, and the argument's type is a guess.

class UnkType_10a03320
{
public:
    int UnkMethod_10a03320(UnkType_10a03320 *Other);

private:
    unsigned char unk_00[0x2c];     // not read by this function
    unsigned char unk_2c;           // guess: the same class as the argument
};

// UnkType_10a03320::UnkMethod_10a03320
int UnkType_10a03320::UnkMethod_10a03320(UnkType_10a03320 *Other)
{
    if ( Other && ( Other->unk_2c & 0x10 ) )
    {
        return 1;
    }
    return 0;
}

// File offset 0x103370, VA 0x10a03370: it sets bit 0x10 of the flags at offset 0x2c0 and stores its
// 12-byte by-value argument at offset 0x2c4. The class, method and member names are invented; the
// offset and the bytes are the binary's.

struct UnkType_10a03370_Triple
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10a03370
{
public:
    unsigned char unk_0[0x2c0];
    int unk_2c0;
    UnkType_10a03370_Triple unk_2c4;

    void Unk_10a03370(UnkType_10a03370_Triple Value);
};

// UnkType_10a03370::Unk_10a03370
void UnkType_10a03370::Unk_10a03370(UnkType_10a03370_Triple Value)
{
    unk_2c0 |= 0x10;
    unk_2c4 = Value;
}

// Destructor at VA 0x10bb76f0 of a class with a vtable (VA 0x110c5468): calls the method at VA
// 0x10cd7a30; then its parent class's inline destructor stores that class's vtable (VA 0x110c51a8)
// and calls the same method, and the root class destructor at VA 0x1092ad20 runs. The class, member
// and method names are invented; the addresses are the binary's.

class UnkType_10bb76f0_Root
{
public:
    virtual ~UnkType_10bb76f0_Root();

    void Unk_10cd7a30();
};

class UnkType_10bb76f0_Parent : public UnkType_10bb76f0_Root
{
public:
    virtual ~UnkType_10bb76f0_Parent()
    {
        Unk_10cd7a30();
    }
};

class UnkType_10bb76f0 : public UnkType_10bb76f0_Parent
{
public:
    virtual ~UnkType_10bb76f0();
};

// UnkType_10bb76f0::~UnkType_10bb76f0
UnkType_10bb76f0::~UnkType_10bb76f0()
{
    Unk_10cd7a30();
}
