// hk_phantom_callback_shape.cpp -- functions at file offsets 0x6fdfc0 to 0x6fe0a0.

// Constructor at VA 0x10ffdfc0: constructs the 4-byte member at 0x00 with the constructor at VA
// 0x10e10d90, then clears the member at 0x04. The class names are invented; the offsets and
// addresses are the binary's.

class UnkType_10e10d90
{
public:
    UnkType_10e10d90();

private:
    int unk_00;
};

class UnkType_10ffdfc0
{
public:
    UnkType_10ffdfc0();

private:
    UnkType_10e10d90 unk_00;
    int unk_04;
};

// UnkType_10ffdfc0::UnkType_10ffdfc0
UnkType_10ffdfc0::UnkType_10ffdfc0()
{
    unk_04 = 0;
}

// Cdecl function at VA 0x10ffe020 taking a pointer: when it is not null, constructs an object there
// in place: the base constructor at VA 0x10e10d90 runs, then 0x04 is set to 0. It reads like a
// template's construct-in-place helper. The type and function names are invented; the offsets and
// addresses are the binary's.

inline void* __cdecl operator new(unsigned int Size, void* Where) throw()
{
    return Where;
}

class UnkType_10ffe020_Base
{
public:
    UnkType_10ffe020_Base();

private:
    int unk_00;
};

class UnkType_10ffe020 : public UnkType_10ffe020_Base
{
public:
    UnkType_10ffe020()
        : unk_04(0)
    {
    }

private:
    int unk_04;
};

// Unk_10ffe020
void __cdecl Unk_10ffe020(void* Memory)
{
    new(Memory) UnkType_10ffe020;
}

// Destructor at VA 0x10ffe0a0 of a class whose vtable is at VA 0x111704c0: decrements the 16-bit
// reference count at 0x06 of the object at 0x0c and deletes it through its virtual destructor when
// the count reaches zero. The inlined base destructor (vtable at VA 0x110c1d64) then clears the top
// bit of the 16-bit value at 0x04, when set, and calls the method at VA 0x10dfc240 with 0; the root
// class (vtable at VA 0x110c1d60) has an empty destructor. The class, method and member names are
// invented; the offsets and addresses are the binary's.

class UnkType_110c1d60_6fe0a0
{
public:
    virtual ~UnkType_110c1d60_6fe0a0()
    {
    }

    // guess: drops one reference and deletes the object when none remain.
    void Release()
    {
        if ( --unk_6 == 0 )
        {
            delete this;
        }
    }

    unsigned short unk_4;
    unsigned short unk_6;
};

class UnkType_10ffe0a0_Base : public UnkType_110c1d60_6fe0a0
{
public:
    virtual ~UnkType_10ffe0a0_Base()
    {
        if ( unk_4 & 0x8000 )
        {
            unk_4 &= 0x7fff;
            Unk_10dfc240(0);
        }
    }

    void Unk_10dfc240(int Value);
};

class UnkType_10ffe0a0 : public UnkType_10ffe0a0_Base
{
public:
    virtual ~UnkType_10ffe0a0();

private:
    int unk_8;
    UnkType_110c1d60_6fe0a0* unk_c;
};

// UnkType_10ffe0a0::~UnkType_10ffe0a0
UnkType_10ffe0a0::~UnkType_10ffe0a0()
{
    unk_c->Release();
}
