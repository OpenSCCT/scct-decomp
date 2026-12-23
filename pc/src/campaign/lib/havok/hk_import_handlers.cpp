// hk_import_handlers.cpp -- functions at file offsets 0x57f2d0 to 0x589680.

#include "memory_global.h"
#include "havok_globals.h"

// Cdecl function at VA 0x10e7f2d0: returns the single instance held in the global at VA 0x1131c09c,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114ef28; its own vtables are at VA 0x1114ef30 and VA 0x1114ef2c. All names
// are invented.

class UnkType_10e7f2d0_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e7f2d0_Count
{
    // UnkType_10e7f2d0_Count::UnkType_10e7f2d0_Count
    UnkType_10e7f2d0_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e7f2d0_Counted : public UnkType_10e7f2d0_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c09c : public UnkType_10e7f2d0_Base0, public UnkType_10e7f2d0_Counted
{
public:
    // UnkType_1131c09c::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e7f2d0_Counted* Object, UnkType_1131c09c** Slot);

// Unk_10e7f2d0
UnkType_1131c09c* Unk_10e7f2d0()
{
    if ( !GUnk_1131c09c )
    {
        GUnk_1131c09c = new UnkType_1131c09c;
        Unk_10e7eda0(GUnk_1131c09c, &GUnk_1131c09c);
    }
    return GUnk_1131c09c;
}

// Cdecl function at VA 0x10e83760: returns the single instance held in the global at VA 0x1131c0a4,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114f580; its own vtables are at VA 0x1114f5ac and VA 0x1114f5a4. All
// names are invented.

struct UnkType_10e83760_Count
{
    // UnkType_10e83760_Count::UnkType_10e83760_Count
    UnkType_10e83760_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e83760_Counted : public UnkType_10e83760_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e83760_Base8
{
public:
    // UnkType_10e83760_Base8::UnkType_10e83760_Base8
    UnkType_10e83760_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0a4 : public UnkType_10e83760_Counted, public UnkType_10e83760_Base8
{
public:
    // UnkType_1131c0a4::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e83760_Counted* Object, UnkType_1131c0a4** Slot);

// Unk_10e83760
UnkType_1131c0a4* Unk_10e83760()
{
    if ( !GUnk_1131c0a4 )
    {
        GUnk_1131c0a4 = new UnkType_1131c0a4;
        Unk_10e7eda0(GUnk_1131c0a4, &GUnk_1131c0a4);
    }
    return GUnk_1131c0a4;
}

// Cdecl function at VA 0x10e837c0: returns the single instance held in the global at VA 0x1131c0b4,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114f580; its own vtables are at VA 0x1114f5b8 and VA 0x1114f5b0. All
// names are invented.

struct UnkType_10e837c0_Count
{
    // UnkType_10e837c0_Count::UnkType_10e837c0_Count
    UnkType_10e837c0_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e837c0_Counted : public UnkType_10e837c0_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e837c0_Base8
{
public:
    // UnkType_10e837c0_Base8::UnkType_10e837c0_Base8
    UnkType_10e837c0_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0b4 : public UnkType_10e837c0_Counted, public UnkType_10e837c0_Base8
{
public:
    // UnkType_1131c0b4::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e837c0_Counted* Object, UnkType_1131c0b4** Slot);

// Unk_10e837c0
UnkType_1131c0b4* Unk_10e837c0()
{
    if ( !GUnk_1131c0b4 )
    {
        GUnk_1131c0b4 = new UnkType_1131c0b4;
        Unk_10e7eda0(GUnk_1131c0b4, &GUnk_1131c0b4);
    }
    return GUnk_1131c0b4;
}

// Cdecl function at VA 0x10e83820: returns the single instance held in the global at VA 0x1131c0b8,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114f580; its own vtables are at VA 0x1114f5c4 and VA 0x1114f5bc. All
// names are invented.

struct UnkType_10e83820_Count
{
    // UnkType_10e83820_Count::UnkType_10e83820_Count
    UnkType_10e83820_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e83820_Counted : public UnkType_10e83820_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e83820_Base8
{
public:
    // UnkType_10e83820_Base8::UnkType_10e83820_Base8
    UnkType_10e83820_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0b8 : public UnkType_10e83820_Counted, public UnkType_10e83820_Base8
{
public:
    // UnkType_1131c0b8::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e83820_Counted* Object, UnkType_1131c0b8** Slot);

// Unk_10e83820
UnkType_1131c0b8* Unk_10e83820()
{
    if ( !GUnk_1131c0b8 )
    {
        GUnk_1131c0b8 = new UnkType_1131c0b8;
        Unk_10e7eda0(GUnk_1131c0b8, &GUnk_1131c0b8);
    }
    return GUnk_1131c0b8;
}

// Cdecl function at VA 0x10e83880: returns the single instance held in the global at VA 0x1131c0bc,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114f580; its own vtables are at VA 0x1114f5d0 and VA 0x1114f5c8. All
// names are invented.

struct UnkType_10e83880_Count
{
    // UnkType_10e83880_Count::UnkType_10e83880_Count
    UnkType_10e83880_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e83880_Counted : public UnkType_10e83880_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e83880_Base8
{
public:
    // UnkType_10e83880_Base8::UnkType_10e83880_Base8
    UnkType_10e83880_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0bc : public UnkType_10e83880_Counted, public UnkType_10e83880_Base8
{
public:
    // UnkType_1131c0bc::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e83880_Counted* Object, UnkType_1131c0bc** Slot);

// Unk_10e83880
UnkType_1131c0bc* Unk_10e83880()
{
    if ( !GUnk_1131c0bc )
    {
        GUnk_1131c0bc = new UnkType_1131c0bc;
        Unk_10e7eda0(GUnk_1131c0bc, &GUnk_1131c0bc);
    }
    return GUnk_1131c0bc;
}

// Cdecl function at VA 0x10e838e0: returns the single instance held in the global at VA 0x1131c0c0,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114f580; its own vtables are at VA 0x1114f5dc and VA 0x1114f5d4. All
// names are invented.

struct UnkType_10e838e0_Count
{
    // UnkType_10e838e0_Count::UnkType_10e838e0_Count
    UnkType_10e838e0_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e838e0_Counted : public UnkType_10e838e0_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e838e0_Base8
{
public:
    // UnkType_10e838e0_Base8::UnkType_10e838e0_Base8
    UnkType_10e838e0_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0c0 : public UnkType_10e838e0_Counted, public UnkType_10e838e0_Base8
{
public:
    // UnkType_1131c0c0::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e838e0_Counted* Object, UnkType_1131c0c0** Slot);

// Unk_10e838e0
UnkType_1131c0c0* Unk_10e838e0()
{
    if ( !GUnk_1131c0c0 )
    {
        GUnk_1131c0c0 = new UnkType_1131c0c0;
        Unk_10e7eda0(GUnk_1131c0c0, &GUnk_1131c0c0);
    }
    return GUnk_1131c0c0;
}

// Cdecl function at VA 0x10e83940: returns the single instance held in the global at VA 0x1131c0ac,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114f580; its own vtables are at VA 0x1114f5e8 and VA 0x1114f5e0. All
// names are invented.

struct UnkType_10e83940_Count
{
    // UnkType_10e83940_Count::UnkType_10e83940_Count
    UnkType_10e83940_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e83940_Counted : public UnkType_10e83940_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e83940_Base8
{
public:
    // UnkType_10e83940_Base8::UnkType_10e83940_Base8
    UnkType_10e83940_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0ac : public UnkType_10e83940_Counted, public UnkType_10e83940_Base8
{
public:
    // UnkType_1131c0ac::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e83940_Counted* Object, UnkType_1131c0ac** Slot);

// Unk_10e83940
UnkType_1131c0ac* Unk_10e83940()
{
    if ( !GUnk_1131c0ac )
    {
        GUnk_1131c0ac = new UnkType_1131c0ac;
        Unk_10e7eda0(GUnk_1131c0ac, &GUnk_1131c0ac);
    }
    return GUnk_1131c0ac;
}

// Cdecl function at VA 0x10e88be0: returns the single instance held in the global at VA 0x1131c0d0,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114fec4; its own vtables are at VA 0x1114fee4 and VA 0x1114fee0. All names
// are invented.

class UnkType_10e88be0_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e88be0_Count
{
    // UnkType_10e88be0_Count::UnkType_10e88be0_Count
    UnkType_10e88be0_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e88be0_Counted : public UnkType_10e88be0_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c0d0 : public UnkType_10e88be0_Base0, public UnkType_10e88be0_Counted
{
public:
    // UnkType_1131c0d0::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e88be0_Counted* Object, UnkType_1131c0d0** Slot);

// Unk_10e88be0
UnkType_1131c0d0* Unk_10e88be0()
{
    if ( !GUnk_1131c0d0 )
    {
        GUnk_1131c0d0 = new UnkType_1131c0d0;
        Unk_10e7eda0(GUnk_1131c0d0, &GUnk_1131c0d0);
    }
    return GUnk_1131c0d0;
}

// Cdecl function at VA 0x10e88c40: returns the single instance held in the global at VA 0x1131c0d4,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114fec8; its own vtables are at VA 0x1114fef0 and VA 0x1114feec. All names
// are invented.

class UnkType_10e88c40_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e88c40_Count
{
    // UnkType_10e88c40_Count::UnkType_10e88c40_Count
    UnkType_10e88c40_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e88c40_Counted : public UnkType_10e88c40_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c0d4 : public UnkType_10e88c40_Base0, public UnkType_10e88c40_Counted
{
public:
    // UnkType_1131c0d4::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e88c40_Counted* Object, UnkType_1131c0d4** Slot);

// Unk_10e88c40
UnkType_1131c0d4* Unk_10e88c40()
{
    if ( !GUnk_1131c0d4 )
    {
        GUnk_1131c0d4 = new UnkType_1131c0d4;
        Unk_10e7eda0(GUnk_1131c0d4, &GUnk_1131c0d4);
    }
    return GUnk_1131c0d4;
}

// Cdecl function at VA 0x10e88ca0: returns the single instance held in the global at VA 0x1131c0d8,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114fecc; its own vtables are at VA 0x1114fefc and VA 0x1114fef8. All names
// are invented.

class UnkType_10e88ca0_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e88ca0_Count
{
    // UnkType_10e88ca0_Count::UnkType_10e88ca0_Count
    UnkType_10e88ca0_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e88ca0_Counted : public UnkType_10e88ca0_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c0d8 : public UnkType_10e88ca0_Base0, public UnkType_10e88ca0_Counted
{
public:
    // UnkType_1131c0d8::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e88ca0_Counted* Object, UnkType_1131c0d8** Slot);

// Unk_10e88ca0
UnkType_1131c0d8* Unk_10e88ca0()
{
    if ( !GUnk_1131c0d8 )
    {
        GUnk_1131c0d8 = new UnkType_1131c0d8;
        Unk_10e7eda0(GUnk_1131c0d8, &GUnk_1131c0d8);
    }
    return GUnk_1131c0d8;
}

// Cdecl function at VA 0x10e88d00: returns the single instance held in the global at VA 0x1131c0dc,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114fed0; its own vtables are at VA 0x1114ff08 and VA 0x1114ff04. All names
// are invented.

class UnkType_10e88d00_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e88d00_Count
{
    // UnkType_10e88d00_Count::UnkType_10e88d00_Count
    UnkType_10e88d00_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e88d00_Counted : public UnkType_10e88d00_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c0dc : public UnkType_10e88d00_Base0, public UnkType_10e88d00_Counted
{
public:
    // UnkType_1131c0dc::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e88d00_Counted* Object, UnkType_1131c0dc** Slot);

// Unk_10e88d00
UnkType_1131c0dc* Unk_10e88d00()
{
    if ( !GUnk_1131c0dc )
    {
        GUnk_1131c0dc = new UnkType_1131c0dc;
        Unk_10e7eda0(GUnk_1131c0dc, &GUnk_1131c0dc);
    }
    return GUnk_1131c0dc;
}

// Cdecl function at VA 0x10e88d60: returns the single instance held in the global at VA 0x1131c0e0,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114fed4; its own vtables are at VA 0x1114ff14 and VA 0x1114ff10. All names
// are invented.

class UnkType_10e88d60_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e88d60_Count
{
    // UnkType_10e88d60_Count::UnkType_10e88d60_Count
    UnkType_10e88d60_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e88d60_Counted : public UnkType_10e88d60_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c0e0 : public UnkType_10e88d60_Base0, public UnkType_10e88d60_Counted
{
public:
    // UnkType_1131c0e0::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e88d60_Counted* Object, UnkType_1131c0e0** Slot);

// Unk_10e88d60
UnkType_1131c0e0* Unk_10e88d60()
{
    if ( !GUnk_1131c0e0 )
    {
        GUnk_1131c0e0 = new UnkType_1131c0e0;
        Unk_10e7eda0(GUnk_1131c0e0, &GUnk_1131c0e0);
    }
    return GUnk_1131c0e0;
}

// Cdecl function at VA 0x10e88dc0: returns the single instance held in the global at VA 0x1131c0e4,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114fed8; its own vtables are at VA 0x1114ff20 and VA 0x1114ff1c. All names
// are invented.

class UnkType_10e88dc0_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e88dc0_Count
{
    // UnkType_10e88dc0_Count::UnkType_10e88dc0_Count
    UnkType_10e88dc0_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e88dc0_Counted : public UnkType_10e88dc0_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c0e4 : public UnkType_10e88dc0_Base0, public UnkType_10e88dc0_Counted
{
public:
    // UnkType_1131c0e4::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e88dc0_Counted* Object, UnkType_1131c0e4** Slot);

// Unk_10e88dc0
UnkType_1131c0e4* Unk_10e88dc0()
{
    if ( !GUnk_1131c0e4 )
    {
        GUnk_1131c0e4 = new UnkType_1131c0e4;
        Unk_10e7eda0(GUnk_1131c0e4, &GUnk_1131c0e4);
    }
    return GUnk_1131c0e4;
}

// Cdecl function at VA 0x10e88e20: returns the single instance held in the global at VA 0x1131c0e8,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a base at 0x00 and a
// reference-counted base at 0x08 (one reference, count at 0x0e), whose inline constructor installs
// the vtable at VA 0x1114fedc; its own vtables are at VA 0x1114ff2c and VA 0x1114ff28. All names
// are invented.

class UnkType_10e88e20_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

struct UnkType_10e88e20_Count
{
    // UnkType_10e88e20_Count::UnkType_10e88e20_Count
    UnkType_10e88e20_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e88e20_Counted : public UnkType_10e88e20_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_1131c0e8 : public UnkType_10e88e20_Base0, public UnkType_10e88e20_Counted
{
public:
    // UnkType_1131c0e8::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

};

void Unk_10e7eda0(UnkType_10e88e20_Counted* Object, UnkType_1131c0e8** Slot);

// Unk_10e88e20
UnkType_1131c0e8* Unk_10e88e20()
{
    if ( !GUnk_1131c0e8 )
    {
        GUnk_1131c0e8 = new UnkType_1131c0e8;
        Unk_10e7eda0(GUnk_1131c0e8, &GUnk_1131c0e8);
    }
    return GUnk_1131c0e8;
}

// Cdecl function at VA 0x10e89550: returns the single instance held in the global at VA 0x1131c0ec,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114ffa4; its own vtables are at VA 0x1114ffc4 and VA 0x1114ffbc. All
// names are invented.

struct UnkType_10e89550_Count
{
    // UnkType_10e89550_Count::UnkType_10e89550_Count
    UnkType_10e89550_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e89550_Counted : public UnkType_10e89550_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e89550_Base8
{
public:
    // UnkType_10e89550_Base8::UnkType_10e89550_Base8
    UnkType_10e89550_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0ec : public UnkType_10e89550_Counted, public UnkType_10e89550_Base8
{
public:
    // UnkType_1131c0ec::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e89550_Counted* Object, UnkType_1131c0ec** Slot);

// Unk_10e89550
UnkType_1131c0ec* Unk_10e89550()
{
    if ( !GUnk_1131c0ec )
    {
        GUnk_1131c0ec = new UnkType_1131c0ec;
        Unk_10e7eda0(GUnk_1131c0ec, &GUnk_1131c0ec);
    }
    return GUnk_1131c0ec;
}

// Cdecl function at VA 0x10e895b0: returns the single instance held in the global at VA 0x1131c0f0,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114ffa4; its own vtables are at VA 0x1114ffd0 and VA 0x1114ffc8. All
// names are invented.

struct UnkType_10e895b0_Count
{
    // UnkType_10e895b0_Count::UnkType_10e895b0_Count
    UnkType_10e895b0_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e895b0_Counted : public UnkType_10e895b0_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e895b0_Base8
{
public:
    // UnkType_10e895b0_Base8::UnkType_10e895b0_Base8
    UnkType_10e895b0_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0f0 : public UnkType_10e895b0_Counted, public UnkType_10e895b0_Base8
{
public:
    // UnkType_1131c0f0::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e895b0_Counted* Object, UnkType_1131c0f0** Slot);

// Unk_10e895b0
UnkType_1131c0f0* Unk_10e895b0()
{
    if ( !GUnk_1131c0f0 )
    {
        GUnk_1131c0f0 = new UnkType_1131c0f0;
        Unk_10e7eda0(GUnk_1131c0f0, &GUnk_1131c0f0);
    }
    return GUnk_1131c0f0;
}

// Cdecl function at VA 0x10e89680: returns the single instance held in the global at VA 0x1131c0cc,
// creating it on first use (16 bytes from the allocator with tag 5) and passing it with the
// global's address to the cdecl function at VA 0x10e7eda0. The class has a reference-counted base
// at 0x00 (one reference, count at 0x06) and a second base at 0x08 whose inline constructor
// installs the vtable at VA 0x1114ffa4; its own vtables are at VA 0x1114ffdc and VA 0x1114ffd4. All
// names are invented.

struct UnkType_10e89680_Count
{
    // UnkType_10e89680_Count::UnkType_10e89680_Count
    UnkType_10e89680_Count()
        : unk_02(1)
    {
    }

    unsigned short unk_00;
    short unk_02;
};

class UnkType_10e89680_Counted : public UnkType_10e89680_Count
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10e89680_Base8
{
public:
    // UnkType_10e89680_Base8::UnkType_10e89680_Base8
    UnkType_10e89680_Base8()
    {
    }

    virtual void VirtualSlot0();
};

class UnkType_1131c0cc : public UnkType_10e89680_Counted, public UnkType_10e89680_Base8
{
public:
    // UnkType_1131c0cc::operator new
    // guess: allocates from the allocator with tag 5 and records the size in the 16-bit word at
    // 0x04 of the new block.
    static void* operator new(unsigned int Size)
    {
        void* Block = GUnk_1131b3d8->VirtualSlot4(Size, 5);
        ((unsigned short*)Block)[2] = (unsigned short)Size;
        return Block;
    }

private:
    int unk_0c;
};

void Unk_10e7eda0(UnkType_10e89680_Counted* Object, UnkType_1131c0cc** Slot);

// Unk_10e89680
UnkType_1131c0cc* Unk_10e89680()
{
    if ( !GUnk_1131c0cc )
    {
        GUnk_1131c0cc = new UnkType_1131c0cc;
        Unk_10e7eda0(GUnk_1131c0cc, &GUnk_1131c0cc);
    }
    return GUnk_1131c0cc;
}
