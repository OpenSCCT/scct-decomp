// loop_buffers.cpp -- functions at file offsets 0x75d330 to 0x75d9a0.

// File offset 0x75d330, VA 0x1105d330: when the word at 0x0 is set it releases the pointer at 0x1c
// through the stdcall function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA
// 0x111c88a0), clearing it, and then clears the word at 0x0. The class, method and member names are
// invented; the offsets and the callee's address are the binary's.

void __stdcall Unk_1103c870(void* Pointer);

class UnkType_1105d330
{
public:
    void Unk_1105d330();

    int unk_0;
    unsigned char unk_4[0x1c - 0x4];
    void* unk_1c;
};

// UnkType_1105d330::Unk_1105d330
void UnkType_1105d330::Unk_1105d330()
{
    if ( unk_0 != 0 )
    {
        if ( unk_1c != 0 )
        {
            Unk_1103c870(unk_1c);
            unk_1c = 0;
        }
        unk_0 = 0;
    }
}

// File offset 0x75d360, VA 0x1105d360: it returns 0 when the count at 0xc is positive. Otherwise it
// releases the entries at 0x1c through the stdcall function at VA 0x1103c870, allocates room for
// the given number of 8-byte entries through the stdcall function at VA 0x1103c830 (returning 0
// when that fails), stores each given word in the first word of an entry, stores the number at 0x20
// and the first argument at 0x14, and returns 1. The class and member names are invented; the
// offsets and the addresses are the binary's.

void* __stdcall Unk_1103c830(unsigned int Size);

struct UnkType_1105d360_Entry
{
    int unk_0;
    int unk_4;
};

class UnkType_1105d360
{
public:
    int Unk_1105d360(int Value, int* Words, unsigned int Count);

    unsigned char unk_0[0xc];
    int unk_c;
    unsigned char unk_10[0x14 - 0x10];
    int unk_14;
    unsigned char unk_18[0x1c - 0x18];
    UnkType_1105d360_Entry* unk_1c;
    unsigned int unk_20;
};

// UnkType_1105d360::Unk_1105d360
int UnkType_1105d360::Unk_1105d360(int Value, int* Words, unsigned int Count)
{
    unsigned int Index;

    if ( unk_c > 0 )
    {
        return 0;
    }
    if ( unk_1c != 0 )
    {
        Unk_1103c870(unk_1c);
        unk_1c = 0;
        unk_20 = 0;
    }
    unk_1c = (UnkType_1105d360_Entry*)Unk_1103c830(Count * sizeof(UnkType_1105d360_Entry));
    if ( unk_1c == 0 )
    {
        return 0;
    }
    for ( Index = 0; Index < Count; Index++ )
    {
        unk_1c[Index].unk_0 = Words[Index];
    }
    unk_20 = Count;
    unk_14 = Value;
    return 1;
}

// File offset 0x75d3e0, VA 0x1105d3e0: it sets the word at 0x104 of the record to 1 and, when the
// word at 0x100 is 1, passes the record's words at 0x4 and 0x8 to the function pointer at 0xc of
// the table at 0x18. The class, method and member names are invented; the offsets are the binary's.

struct UnkType_1105d3e0_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
    unsigned char unk_c[0x100 - 0xc];
    int unk_100;
    int unk_104;
};

struct UnkType_1105d3e0_Table
{
    unsigned char unk_0[0xc];
    void (*unk_c)(int First, int Second);
};

class UnkType_1105d3e0
{
public:
    void Unk_1105d3e0(UnkType_1105d3e0_Record* Record);

    unsigned char unk_0[0x18];
    UnkType_1105d3e0_Table* unk_18;
};

// UnkType_1105d3e0::Unk_1105d3e0
void UnkType_1105d3e0::Unk_1105d3e0(UnkType_1105d3e0_Record* Record)
{
    Record->unk_104 = 1;
    if ( Record->unk_100 == 1 )
    {
        unk_18->unk_c(Record->unk_4, Record->unk_8);
    }
}

// File offset 0x75d410, VA 0x1105d410: it clears the word at 0x104 of the record and, when the word
// at 0x100 is 1, passes the record's words at 0x4 and 0x8 to the function pointer at 0x10 of the
// table at 0x18. The class, method and member names are invented; the offsets are the binary's.

struct UnkType_1105d410_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
    unsigned char unk_c[0x100 - 0xc];
    int unk_100;
    int unk_104;
};

struct UnkType_1105d410_Table
{
    unsigned char unk_0[0x10];
    void (*unk_10)(int First, int Second);
};

class UnkType_1105d410
{
public:
    void Unk_1105d410(UnkType_1105d410_Record* Record);

    unsigned char unk_0[0x18];
    UnkType_1105d410_Table* unk_18;
};

// UnkType_1105d410::Unk_1105d410
void UnkType_1105d410::Unk_1105d410(UnkType_1105d410_Record* Record)
{
    Record->unk_104 = 0;
    if ( Record->unk_100 == 1 )
    {
        unk_18->unk_10(Record->unk_4, Record->unk_8);
    }
}

// File offset 0x75d440, VA 0x1105d440: when the word at 0x100 of the record is 1 it passes the
// record's words at 0x4 and 0x8 to the function pointer at 0x14 of the table at 0x18 and returns
// its result; otherwise it returns 0xffff0000. The class, method and member names are invented; the
// offsets are the binary's.

struct UnkType_1105d440_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
    unsigned char unk_c[0x100 - 0xc];
    int unk_100;
};

struct UnkType_1105d440_Table
{
    unsigned char unk_0[0x14];
    int (*unk_14)(int First, int Second);
};

class UnkType_1105d440
{
public:
    int Unk_1105d440(UnkType_1105d440_Record* Record);

    unsigned char unk_0[0x18];
    UnkType_1105d440_Table* unk_18;
};

// UnkType_1105d440::Unk_1105d440
int UnkType_1105d440::Unk_1105d440(UnkType_1105d440_Record* Record)
{
    if ( Record->unk_100 == 1 )
    {
        return unk_18->unk_14(Record->unk_4, Record->unk_8);
    }
    return 0xffff0000;
}

// File offset 0x75d970, VA 0x1105d970, with the same body as the one at 0x75d330. When the word at
// 0x0 is set it releases the pointer at 0x1c through the stdcall function at VA 0x1103c870 (which
// forwards it to slot 2 of the object at VA 0x111c88a0), clearing it, and then clears the word at
// 0x0. The class, method and member names are invented; the offsets and the callee's address are
// the binary's.

class UnkType_1105d970
{
public:
    void Unk_1105d970();

    int unk_0;
    unsigned char unk_4[0x1c - 0x4];
    void* unk_1c;
};

// UnkType_1105d970::Unk_1105d970
void UnkType_1105d970::Unk_1105d970()
{
    if ( unk_0 != 0 )
    {
        if ( unk_1c != 0 )
        {
            Unk_1103c870(unk_1c);
            unk_1c = 0;
        }
        unk_0 = 0;
    }
}

// File offset 0x75d9a0, VA 0x1105d9a0: it returns 0 unless all eight words of the table it is given
// are set; it then stores the table at 0x18, sets the word at 0x0 to 1 and returns whether the
// method at VA 0x1105d360 accepts the other three arguments. The class, method and member names are
// invented; the offsets and the callee's address are the binary's.

struct UnkType_1105d9a0_Table
{
    void* unk_0;
    void* unk_4;
    void* unk_8;
    void* unk_c;
    void* unk_10;
    void* unk_14;
    void* unk_18;
    void* unk_1c;
};

class UnkType_1105d9a0
{
public:
    int Unk_1105d360(int First, int Second, int Third);
    int Unk_1105d9a0(UnkType_1105d9a0_Table* Table, int First, int Second, int Third);

    int unk_0;
    unsigned char unk_4[0x18 - 0x4];
    UnkType_1105d9a0_Table* unk_18;
};

// UnkType_1105d9a0::Unk_1105d9a0
int UnkType_1105d9a0::Unk_1105d9a0(UnkType_1105d9a0_Table* Table, int First, int Second,
                                   int Third)
{
    if ( Table->unk_0 == 0 || Table->unk_4 == 0 || Table->unk_8 == 0 || Table->unk_c == 0 ||
         Table->unk_10 == 0 || Table->unk_14 == 0 || Table->unk_18 == 0 || Table->unk_1c == 0 )
    {
        return 0;
    }
    unk_18 = Table;
    unk_0 = 1;
    return Unk_1105d360(First, Second, Third) != 0;
}
