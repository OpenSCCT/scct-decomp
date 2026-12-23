// bank_loader.cpp -- functions at file offsets 0x75ad80 to 0x75c350.

// File offset 0x75ad80, VA 0x1105ad80: it calls the method at VA 0x1105acc0 with 0, clears the word
// at 0x0 and stores its argument at 0xc. The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

class UnkType_1105ad80
{
public:
    void Unk_1105acc0(int Value);
    void Unk_1105ad80(int Value);

    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

// UnkType_1105ad80::Unk_1105ad80
void UnkType_1105ad80::Unk_1105ad80(int Value)
{
    Unk_1105acc0(0);
    unk_0 = 0;
    unk_c = Value;
}

// File offset 0x75adb0, VA 0x1105adb0: it returns 0 when the word at 0x0 is set. Otherwise, for the
// values 0x14 and 0x15 of the word at 0x4 it sets the word at 0x0 to 1 and returns 2 or 3; for any
// other value it returns 1. The class, method and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_1105adb0
{
public:
    int Unk_1105adb0();

    int unk_0;
    int unk_4;
};

// UnkType_1105adb0::Unk_1105adb0
int UnkType_1105adb0::Unk_1105adb0()
{
    if ( unk_0 != 0 )
    {
        return 0;
    }
    switch ( unk_4 )
    {
    case 0x14:
        unk_0 = 1;
        return 2;
    case 0x15:
        unk_0 = 1;
        return 3;
    }
    return 1;
}

// File offset 0x75b230, VA 0x1105b230: for each 0x68-byte entry of the array at 0x34 of the object
// at 0xc, counted by the word at 0x4 of the object at 0x14, it stores at 0x48 of the entry whether
// the stdcall function at VA 0x11045e40 accepts the entry and the word at 0x40 of the object at
// 0xc; it then sets the state at 0x4 to 0x12. The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

struct UnkType_1105b230_Entry
{
    unsigned char unk_0[0x48];
    int unk_48;
    unsigned char unk_4c[0x68 - 0x4c];
};

struct UnkType_1105b230_Table
{
    unsigned char unk_0[0x34];
    UnkType_1105b230_Entry* unk_34;
    unsigned char unk_38[0x40 - 0x38];
    int unk_40;
};

struct UnkType_1105b230_Count
{
    int unk_0;
    int unk_4;
};

int __stdcall Unk_11045e40(UnkType_1105b230_Entry* Entry, int Value);

class UnkType_1105b230
{
public:
    void Unk_1105b230();

    int unk_0;
    int unk_4;
    unsigned char unk_8[0xc - 0x8];
    UnkType_1105b230_Table* unk_c;
    unsigned char unk_10[0x14 - 0x10];
    UnkType_1105b230_Count* unk_14;
};

// UnkType_1105b230::Unk_1105b230
void UnkType_1105b230::Unk_1105b230()
{
    int Index;

    for ( Index = 0; Index < unk_14->unk_4; Index++ )
    {
        if ( Unk_11045e40(&unk_c->unk_34[Index], unk_c->unk_40) == 0 )
        {
            unk_c->unk_34[Index].unk_48 = 0;
        }
        else
        {
            unk_c->unk_34[Index].unk_48 = 1;
        }
    }
    unk_4 = 0x12;
}

// File offset 0x75b290, VA 0x1105b290: for each 8-byte entry of the array at 0x3c of the object at
// 0xc, counted by the word at 0xc of that object's table at 0x30, whose first word the function at
// VA 0x1104ab10 accepts, it passes both words to the function at VA 0x1104a8f0 and clears the
// second; it then sets the state at 0x4 to 0x15. The class, method and member names are invented;
// the offsets and the addresses are the binary's.

int Unk_1104ab10(int Kind);

void Unk_1104a8f0(int Value, int Kind);

struct UnkType_1105b290_Entry
{
    int unk_0;
    int unk_4;
};

struct UnkType_1105b290_Table
{
    unsigned char unk_0[0xc];
    int unk_c;
};

struct UnkType_1105b290_Object
{
    unsigned char unk_0[0x30];
    UnkType_1105b290_Table* unk_30;
    unsigned char unk_34[0x3c - 0x34];
    UnkType_1105b290_Entry* unk_3c;
};

class UnkType_1105b290
{
public:
    void Unk_1105b290();

    int unk_0;
    int unk_4;
    int unk_8;
    UnkType_1105b290_Object* unk_c;
};

// UnkType_1105b290::Unk_1105b290
void UnkType_1105b290::Unk_1105b290()
{
    int Index;

    for ( Index = 0; Index < unk_c->unk_30->unk_c; Index++ )
    {
        if ( Unk_1104ab10(unk_c->unk_3c[Index].unk_0) != 0 )
        {
            Unk_1104a8f0(unk_c->unk_3c[Index].unk_4, unk_c->unk_3c[Index].unk_0);
            unk_c->unk_3c[Index].unk_4 = 0;
        }
    }
    unk_4 = 0x15;
}

// File offset 0x75b300, VA 0x1105b300: it releases the pointers at 0x44, 0x4c and 0x10 that are set
// through the stdcall function at VA 0x1103c870 (which forwards each to slot 2 of the object at VA
// 0x111c88a0), clearing them; when the handle at 0x18 is not -1 it passes it to the stdcall
// function at VA 0x110949b0 and sets it to -1; it then clears the word at 0xc. The class, method
// and member names are invented; the offsets and the addresses are the binary's.

void __stdcall Unk_1103c870(void* Pointer);

void __stdcall Unk_110949b0(int Handle);

class UnkType_1105b300
{
public:
    void Unk_1105b300();

    unsigned char unk_0[0xc];
    int unk_c;
    void* unk_10;
    int unk_14;
    int unk_18;
    unsigned char unk_1c[0x44 - 0x1c];
    void* unk_44;
    int unk_48;
    void* unk_4c;
};

// UnkType_1105b300::Unk_1105b300
void UnkType_1105b300::Unk_1105b300()
{
    if ( unk_44 != 0 )
    {
        Unk_1103c870(unk_44);
        unk_44 = 0;
    }
    if ( unk_4c != 0 )
    {
        Unk_1103c870(unk_4c);
        unk_4c = 0;
    }
    if ( unk_10 != 0 )
    {
        Unk_1103c870(unk_10);
        unk_10 = 0;
    }
    if ( unk_18 != -1 )
    {
        Unk_110949b0(unk_18);
        unk_18 = -1;
    }
    unk_c = 0;
}

// File offset 0x75b880, VA 0x1105b880: it runs the method at VA 0x1105b140 when the handle at 0x38
// is not -2 and the method at VA 0x1105b1a0 when the handle at 0x3c is not -2, stopping when either
// leaves the state at 0x4 at 0x13. When the words at 0x1c and 0x34 are both set it then sets the
// state to 0xd and runs the method at VA 0x1105b730 if both handles are -2, and otherwise sets the
// state to 0xe. The class, method and member names are invented; the offsets and the addresses are
// the binary's.

class UnkType_1105b880
{
public:
    void Unk_1105b140();
    void Unk_1105b1a0();
    void Unk_1105b730();
    void Unk_1105b880();

    int unk_0;
    int unk_4;
    unsigned char unk_8[0x1c - 0x8];
    int unk_1c;
    unsigned char unk_20[0x34 - 0x20];
    int unk_34;
    int unk_38;
    int unk_3c;
};

// UnkType_1105b880::Unk_1105b880
void UnkType_1105b880::Unk_1105b880()
{
    if ( unk_38 != -2 )
    {
        Unk_1105b140();
        if ( unk_4 == 0x13 )
        {
            return;
        }
    }
    if ( unk_3c != -2 )
    {
        Unk_1105b1a0();
        if ( unk_4 == 0x13 )
        {
            return;
        }
    }
    if ( unk_1c == 0 || unk_34 == 0 )
    {
        return;
    }
    if ( unk_38 == -2 && unk_3c == -2 )
    {
        unk_4 = 0xd;
        Unk_1105b730();
        return;
    }
    unk_4 = 0xe;
}

// File offset 0x75be80, VA 0x1105be80: it calls the method at VA 0x1105af50; then, when the word at
// 0x4 is not 0x13 and the word at 0x1c is set, it stores 4 at 0x4 and calls the method at VA
// 0x1105bdd0. The class, method and member names are invented; the offsets and the addresses are
// the binary's.

class UnkType_1105be80
{
public:
    void Unk_1105af50();
    void Unk_1105bdd0();
    void Unk_1105be80();

    int unk_0;
    int unk_4;
    unsigned char unk_8[0x1c - 0x8];
    int unk_1c;
};

// UnkType_1105be80::Unk_1105be80
void UnkType_1105be80::Unk_1105be80()
{
    Unk_1105af50();
    if ( unk_4 != 0x13 && unk_1c != 0 )
    {
        unk_4 = 4;
        Unk_1105bdd0();
    }
}

// File offset 0x75beb0, VA 0x1105beb0: it allocates a 0x1c-byte buffer at 0x14 through the stdcall
// function at VA 0x1103c830; when that fails it reports "Problem while Allocating memory." through
// the stdcall function at VA 0x1103c7f0 and sets the state at 0x4 to 0x13. Otherwise it stores the
// buffer at 0x2c and 0x30, its size at 0x24, clears the word at 0x1c, passes the words at 0x18 and
// 0x20 and the size to the stdcall function at VA 0x11094a50, sets the state to 3 and runs the
// method at VA 0x1105af50; when the state is then not 0x13 and the word at 0x1c is set, it sets the
// state to 4 and runs the method at VA 0x1105bdd0. The class and member names are invented; the
// offsets and the addresses are the binary's.

void* __stdcall Unk_1103c830(unsigned int Size);

void __stdcall Unk_1103c7f0(int Level, const char* Message, int Kind);

int __stdcall Unk_11094a50(int First, int Second, int Size);

class UnkType_1105beb0
{
public:
    void Unk_1105af50();
    void Unk_1105bdd0();
    void Unk_1105beb0();

    int unk_0;
    int unk_4;
    unsigned char unk_8[0x14 - 0x8];
    void* unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    unsigned char unk_28[0x2c - 0x28];
    void* unk_2c;
    void* unk_30;
};

// UnkType_1105beb0::Unk_1105beb0
void UnkType_1105beb0::Unk_1105beb0()
{
    unk_14 = Unk_1103c830(0x1c);
    if ( unk_14 == 0 )
    {
        Unk_1103c7f0(10, "Problem while Allocating memory.", 3);
        unk_4 = 0x13;
        return;
    }
    unk_30 = unk_14;
    unk_2c = unk_14;
    unk_24 = 0x1c;
    unk_1c = 0;
    Unk_11094a50(unk_18, unk_20, 0x1c);
    unk_4 = 3;
    Unk_1105af50();
    if ( unk_4 != 0x13 && unk_1c != 0 )
    {
        unk_4 = 4;
        Unk_1105bdd0();
    }
}

// File offset 0x75c2e0, VA 0x1105c2e0: While the index at 0xc is below the count at 0xc of the
// table at 0x30 of the object at 0x8, it takes the next 8-byte entry of that object's array at
// 0x3c: when the function at VA 0x1104ab10 rejects the entry's first word it passes both words to
// the function at VA 0x1104a8f0; the index is then advanced. Past the end it releases the array
// through the stdcall function at VA 0x1103c870, clears it, and sets the state at 0x4 to 4. The
// class, method and member names are invented; the offsets and the addresses are the binary's.

struct UnkType_1105c2e0_Entry
{
    int unk_0;
    int unk_4;
};

struct UnkType_1105c2e0_Table
{
    unsigned char unk_0[0xc];
    int unk_c;
};

struct UnkType_1105c2e0_Object
{
    unsigned char unk_0[0x30];
    UnkType_1105c2e0_Table* unk_30;
    unsigned char unk_34[0x3c - 0x34];
    UnkType_1105c2e0_Entry* unk_3c;
};

class UnkType_1105c2e0
{
public:
    void Unk_1105c2e0();

    int unk_0;
    int unk_4;
    UnkType_1105c2e0_Object* unk_8;
    int unk_c;
};

// UnkType_1105c2e0::Unk_1105c2e0
void UnkType_1105c2e0::Unk_1105c2e0()
{
    if ( unk_c < unk_8->unk_30->unk_c )
    {
        if ( Unk_1104ab10(unk_8->unk_3c[unk_c].unk_0) == 0 )
        {
            Unk_1104a8f0(unk_8->unk_3c[unk_c].unk_4, unk_8->unk_3c[unk_c].unk_0);
        }
        unk_c++;
        return;
    }
    if ( unk_8->unk_3c != 0 )
    {
        Unk_1103c870(unk_8->unk_3c);
        unk_8->unk_3c = 0;
    }
    unk_4 = 4;
}

// File offset 0x75c350, VA 0x1105c350: when the record at 0x8 holds a pointer at 0x30 it releases
// it through the stdcall function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA
// 0x111c88a0) and clears it; it then clears the record pointer. The class, method and member names
// are invented; the offsets and the callee's address are the binary's.

struct UnkType_1105c350_Record
{
    unsigned char unk_0[0x30];
    void* unk_30;
};

class UnkType_1105c350
{
public:
    void Unk_1105c350();

    int unk_0;
    int unk_4;
    UnkType_1105c350_Record* unk_8;
};

// UnkType_1105c350::Unk_1105c350
void UnkType_1105c350::Unk_1105c350()
{
    if ( unk_8->unk_30 != 0 )
    {
        Unk_1103c870(unk_8->unk_30);
        unk_8->unk_30 = 0;
    }
    unk_8 = 0;
}
