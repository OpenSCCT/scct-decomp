// mesh_instance.cpp -- constructor or destructor of UMeshInstance.

// Virtual destructor at VA 0x109cd0a0 (vtable at VA 0x110cf588): calls the method at VA 0x10cd7a30,
// then runs the inline destructor of its base class (vtable at VA 0x110c0b98), which calls the same
// method, and ends in that class's base destructor at VA 0x10cdc460. The class and method names are
// invented; the addresses are the binary's.

class UnkType_109cd0a0_Base
{
public:
    virtual ~UnkType_109cd0a0_Base();
    void Unk_10cd7a30();
};

class UnkType_109cd0a0_Middle : public UnkType_109cd0a0_Base
{
public:
    virtual ~UnkType_109cd0a0_Middle()
    {
        Unk_10cd7a30();
    }
};

class UnkType_109cd0a0 : public UnkType_109cd0a0_Middle
{
public:
    virtual ~UnkType_109cd0a0();
};

// UnkType_109cd0a0::~UnkType_109cd0a0
UnkType_109cd0a0::~UnkType_109cd0a0()
{
    Unk_10cd7a30();
}

// File offset 0xcd1b0, VA 0x109cd1b0: it stores zero through its first pointer argument; its other
// arguments are not used. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_109cd1b0
{
public:
    void UnkZeroFirst(int *First, int Second);
};

// UnkType_109cd1b0::UnkZeroFirst
void UnkType_109cd1b0::UnkZeroFirst(int *First, int Second)
{
    *First = 0;
}

// File offset 0xcd1d0, VA 0x109cd1d0: it stores zero through its first pointer argument; its other
// arguments are not used. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_109cd1d0
{
public:
    void UnkZeroFirst(int *First, int Second);
};

// UnkType_109cd1d0::UnkZeroFirst
void UnkType_109cd1d0::UnkZeroFirst(int *First, int Second)
{
    *First = 0;
}

// File offset 0xcd240, VA 0x109cd240: it stores zero through its first pointer argument; its other
// arguments are not used. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_109cd240
{
public:
    void UnkZeroFirst(int *First, int Second, int Third);
};

// UnkType_109cd240::UnkZeroFirst
void UnkType_109cd240::UnkZeroFirst(int *First, int Second, int Third)
{
    *First = 0;
}

// File offset 0xcd300, VA 0x109cd300: it stores zero through its first pointer argument; its other
// arguments are not used. The class and method names are invented; the offset and the bytes are the
// binary's.

class UnkType_109cd300
{
public:
    void UnkZeroFirst(int *First, int Second);
};

// UnkType_109cd300::UnkZeroFirst
void UnkType_109cd300::UnkZeroFirst(int *First, int Second)
{
    *First = 0;
}

// Method at VA 0x109cd360 taking nine argument words: calls virtual slot 34 (vtable offset 0x88),
// then passes every argument unchanged to virtual slot 24 (vtable offset 0x60) of the object it
// returns and returns that call's result. The class, structure and method names are invented; the
// slots are the binary's.

struct UnkType_109cd360_Vector
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_109cd360_Target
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
    virtual int VirtualSlot24(int Arg0, int Arg1, UnkType_109cd360_Vector Start,
                              UnkType_109cd360_Vector End, int Arg4);
};

class UnkType_109cd360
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
    virtual UnkType_109cd360_Target* VirtualSlot34();

    int Unk_109cd360(int Arg0, int Arg1, UnkType_109cd360_Vector Start,
                     UnkType_109cd360_Vector End, int Arg4);
};

// UnkType_109cd360::Unk_109cd360
int UnkType_109cd360::Unk_109cd360(int Arg0, int Arg1, UnkType_109cd360_Vector Start,
                                   UnkType_109cd360_Vector End, int Arg4)
{
    return VirtualSlot34()->VirtualSlot24(Arg0, Arg1, Start, End, Arg4);
}

// Method at VA 0x109cd3c0 taking twelve argument words: calls virtual slot 34 (vtable offset 0x88),
// then passes every argument unchanged to virtual slot 25 (vtable offset 0x64) of the object it
// returns and returns that call's result. The class, structure and method names are invented; the
// slots are the binary's.

struct UnkType_109cd3c0_Vector
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_109cd3c0_Target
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
    virtual int VirtualSlot25(int Arg0, int Arg1, UnkType_109cd3c0_Vector Start,
                              UnkType_109cd3c0_Vector End,
                              UnkType_109cd3c0_Vector Extent, int Arg4);
};

class UnkType_109cd3c0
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
    virtual UnkType_109cd3c0_Target* VirtualSlot34();

    int Unk_109cd3c0(int Arg0, int Arg1, UnkType_109cd3c0_Vector Start,
                     UnkType_109cd3c0_Vector End, UnkType_109cd3c0_Vector Extent, int Arg4);
};

// UnkType_109cd3c0::Unk_109cd3c0
int UnkType_109cd3c0::Unk_109cd3c0(int Arg0, int Arg1, UnkType_109cd3c0_Vector Start,
                                   UnkType_109cd3c0_Vector End, UnkType_109cd3c0_Vector Extent,
                                   int Arg4)
{
    return VirtualSlot34()->VirtualSlot25(Arg0, Arg1, Start, End, Extent, Arg4);
}

// Method at VA 0x109cd430: calls virtual slot 34 (vtable offset 0x88), then virtual slot 26 (vtable
// offset 0x68) of the object it returns with its argument, and returns the 12-byte value that call
// returns. The class, structure and method names are invented; the slots are the binary's.

struct UnkType_109cd430_Value
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_109cd430_Target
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
    virtual UnkType_109cd430_Value VirtualSlot26(int Arg);
};

class UnkType_109cd430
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
    virtual UnkType_109cd430_Target* VirtualSlot34();

    UnkType_109cd430_Value Unk_109cd430(int Arg);
};

// UnkType_109cd430::Unk_109cd430
UnkType_109cd430_Value UnkType_109cd430::Unk_109cd430(int Arg)
{
    return VirtualSlot34()->VirtualSlot26(Arg);
}

// Method at VA 0x109cd450: calls virtual slot 34 (vtable offset 0x88), then virtual slot 27 (vtable
// offset 0x6c) of the object it returns with its argument, and returns the 12-byte value that call
// returns. The class, structure and method names are invented; the slots are the binary's.

struct UnkType_109cd450_Value
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_109cd450_Target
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
    virtual UnkType_109cd450_Value VirtualSlot27(int Arg);
};

class UnkType_109cd450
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
    virtual UnkType_109cd450_Target* VirtualSlot34();

    UnkType_109cd450_Value Unk_109cd450(int Arg);
};

// UnkType_109cd450::Unk_109cd450
UnkType_109cd450_Value UnkType_109cd450::Unk_109cd450(int Arg)
{
    return VirtualSlot34()->VirtualSlot27(Arg);
}

// Method at VA 0x109cd470: calls virtual slot 34 (vtable offset 0x88), then virtual slot 28 (vtable
// offset 0x70) of the object it returns with its argument, and returns the 12-byte value that call
// returns. The class, structure and method names are invented; the slots are the binary's.

struct UnkType_109cd470_Value
{
    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_109cd470_Target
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
    virtual UnkType_109cd470_Value VirtualSlot28(int Arg);
};

class UnkType_109cd470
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
    virtual UnkType_109cd470_Target* VirtualSlot34();

    UnkType_109cd470_Value Unk_109cd470(int Arg);
};

// UnkType_109cd470::Unk_109cd470
UnkType_109cd470_Value UnkType_109cd470::Unk_109cd470(int Arg)
{
    return VirtualSlot34()->VirtualSlot28(Arg);
}
