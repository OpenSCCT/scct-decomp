// duplicated_object.cpp -- functions at file offsets 0x483750 to 0x48f430.

#include "quazal_globals.h"

// Thiscall at VA 0x10d83750: calls the method at VA 0x10d8ee40 on the same object when the pointer
// at offset 0 is null, then returns whether it is set. All names are invented.

class UnkType_10d83750
{
public:
    void Unk_10d8ee40();
    int Unk_10d83750();

private:
    void* unk_00;
};

// UnkType_10d83750::Unk_10d83750
int UnkType_10d83750::Unk_10d83750()
{
    if (!unk_00) {
        Unk_10d8ee40();
    }
    return unk_00 != 0;
}

// Thiscall at VA 0x10d83a10: calls the method at VA 0x10d8ed00 of the member at offset 8, then the
// method at VA 0x10d98ff0 of the member at offset 0x18 with 1. All names are invented.

class UnkType_10d8ed00
{
public:
    void Unk_10d8ed00();

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
};

class UnkType_10d98ff0
{
public:
    void Unk_10d98ff0(int Value);
};

class UnkType_10d83a10
{
public:
    void Unk_10d83a10();

private:
    int unk_00;
    int unk_04;
    UnkType_10d8ed00 unk_08;
    UnkType_10d98ff0 unk_18;
};

// UnkType_10d83a10::Unk_10d83a10
void UnkType_10d83a10::Unk_10d83a10()
{
    unk_08.Unk_10d8ed00();
    unk_18.Unk_10d98ff0(1);
}

// Thiscall method at VA 0x10d83b40. When the second virtual method of the given object returns 2,
// it passes this object's key (its word at 0x2c, or 0 after reporting the code 0xe000000e through
// 0x10d977f0 when the low 22 bits are zero) and 0x80010006 to the method at 0x10da6440 of the
// object returned by 0x10da5460. The class, method and parameter names are invented.

struct UnkType_10d83b40_Key
{
    UnkType_10d83b40_Key(unsigned int Value) : unk_0(Value) {}
    UnkType_10d83b40_Key(const UnkType_10d83b40_Key& Other) : unk_0(Other.unk_0) {}

    unsigned int unk_0;
};

class UnkType_10d83b40_Object
{
public:
    virtual void VirtualSlot0();
    virtual int VirtualSlot1();
};

class UnkType_10d83b40_Target
{
public:
    void Unk_10da6440(UnkType_10d83b40_Key Key, unsigned int Code);
};

void Unk_10d977f0(int First, int Second, unsigned int Code, int Fourth);

UnkType_10d83b40_Target* Unk_10da5460();

class UnkType_10d83b40
{
public:
    void Unk_10d83b40(UnkType_10d83b40_Object* Object);

    UnkType_10d83b40_Key GetKey()
    {
        if ( ( unk_2c & 0x3fffff ) == 0 )
        {
            Unk_10d977f0(0, 0, 0xe000000e, 0);
            return UnkType_10d83b40_Key(0);
        }
        return UnkType_10d83b40_Key(unk_2c);
    }

private:
    unsigned char unk_0[0x2c];
    unsigned int unk_2c;
};

// UnkType_10d83b40::Unk_10d83b40
void UnkType_10d83b40::Unk_10d83b40(UnkType_10d83b40_Object* Object)
{
    if ( Object->VirtualSlot1() == 2 )
    {
        Unk_10da5460()->Unk_10da6440(GetKey(), 0x80010006);
    }
}

// Free function at VA 0x10d83bb0: passes its four-byte by-value second argument to the method at VA
// 0x10db7f30 of its first argument and returns the result. All names are invented.

class UnkType_10d83bb0_Param
{
public:
    UnkType_10d83bb0_Param(const UnkType_10d83bb0_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

class UnkType_10db7f30
{
public:
    int Unk_10db7f30(UnkType_10d83bb0_Param Value);
};

// Unk_10d83bb0
int Unk_10d83bb0(UnkType_10db7f30* Object, UnkType_10d83bb0_Param Value)
{
    return Object->Unk_10db7f30(Value);
}

// Thiscall at VA 0x10d83f20: passes its four-byte by-value argument to the method at VA 0x10d99ed0
// of the member at offset 0x30 and returns the result. All names are invented.

class UnkType_10d99ed0_Param
{
public:
    UnkType_10d99ed0_Param(const UnkType_10d99ed0_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

class UnkType_10d99ed0
{
public:
    int Unk_10d99ed0(UnkType_10d99ed0_Param Value);
};

class UnkType_10d83f20
{
public:
    int Unk_10d83f20(UnkType_10d99ed0_Param Value);

private:
    unsigned char unk_00[0x30];
    UnkType_10d99ed0 unk_30;
};

// UnkType_10d83f20::Unk_10d83f20
int UnkType_10d83f20::Unk_10d83f20(UnkType_10d99ed0_Param Value)
{
    return unk_30.Unk_10d99ed0(Value);
}

// Thiscall at VA 0x10d83f40: passes its four-byte by-value argument to the method at VA 0x10d99750
// of the member at offset 0x18 and returns the result. All names are invented.

class UnkType_10d83f40_Param
{
public:
    UnkType_10d83f40_Param(const UnkType_10d83f40_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

class UnkType_10d99750
{
public:
    int Unk_10d99750(UnkType_10d83f40_Param Value);
};

class UnkType_10d83f40
{
public:
    int Unk_10d83f40(UnkType_10d83f40_Param Value);

private:
    unsigned char unk_00[0x18];
    UnkType_10d99750 unk_18;
};

// UnkType_10d83f40::Unk_10d83f40
int UnkType_10d83f40::Unk_10d83f40(UnkType_10d83f40_Param Value)
{
    return unk_18.Unk_10d99750(Value);
}

// Destructor at VA 0x10d84280. It resets the reference at 0x08 by assigning it a temporary
// reference built from key 0 (constructor at 0x10d8ef70, assignment at 0x10d8ef20, destructor at
// 0x10d8edb0); the members at 0x30, 0x18 (destructor at 0x10d9a410) and 0x08 are then destroyed.
// The class and member names are invented.

struct UnkType_10d84280_Key
{
    UnkType_10d84280_Key(unsigned int Value) : unk_0(Value) {}
    UnkType_10d84280_Key(const UnkType_10d84280_Key& Other) : unk_0(Other.unk_0) {}

    unsigned int unk_0;
};

class UnkType_10d84280_Ref
{
public:
    UnkType_10d84280_Ref(UnkType_10d84280_Key Key);
    ~UnkType_10d84280_Ref();
    UnkType_10d84280_Ref& operator=(const UnkType_10d84280_Ref& Other);

private:
    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d84280_Table
{
public:
    ~UnkType_10d84280_Table();

private:
    unsigned char unk_0[0x18];
};

class UnkType_10d84280
{
public:
    virtual ~UnkType_10d84280();

private:
    int unk_4;
    UnkType_10d84280_Ref unk_8;
    int unk_14;
    UnkType_10d84280_Table unk_18;
    UnkType_10d84280_Table unk_30;
};

// UnkType_10d84280::~UnkType_10d84280
UnkType_10d84280::~UnkType_10d84280()
{
    unk_8 = UnkType_10d84280_Key(0);
}

// Thiscall at VA 0x10d84580: passes the four-byte object at offset 0x0c by value to the free
// function at VA 0x10d7d9f0 and returns its result. All names are invented.

class UnkType_10d7d9f0_Param
{
public:
    UnkType_10d7d9f0_Param(const UnkType_10d7d9f0_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

int Unk_10d7d9f0(UnkType_10d7d9f0_Param Value);

class UnkType_10d84580
{
public:
    int Unk_10d84580();

private:
    unsigned char unk_00[0x0c];
    UnkType_10d7d9f0_Param unk_0c;
};

// UnkType_10d84580::Unk_10d84580
int UnkType_10d84580::Unk_10d84580()
{
    return Unk_10d7d9f0(unk_0c);
}

// Thiscall at VA 0x10d84920: returns the pointer at offset 0 when the boolean method at VA
// 0x10d7dbf0 on the same object returns true, else null. All names are invented.

class UnkType_10d84920
{
public:
    bool Unk_10d7dbf0();
    void* Unk_10d84920();

private:
    void* unk_00;
};

// UnkType_10d84920::Unk_10d84920
void* UnkType_10d84920::Unk_10d84920()
{
    if (!Unk_10d7dbf0()) {
        return 0;
    }
    return unk_00;
}

// Thiscall at VA 0x10d84940: returns the pointer at offset 0 when the boolean method at VA
// 0x10d845f0 on the same object returns true, else null. All names are invented.

class UnkType_10d84940
{
public:
    bool Unk_10d845f0();
    void* Unk_10d84940();

private:
    void* unk_00;
};

// UnkType_10d84940::Unk_10d84940
void* UnkType_10d84940::Unk_10d84940()
{
    if (!Unk_10d845f0()) {
        return 0;
    }
    return unk_00;
}

// Thiscall at VA 0x10d84960: returns the pointer at offset 0 when the boolean method at VA
// 0x10d845f0 on the same object returns true, else null. All names are invented.

class UnkType_10d84960
{
public:
    bool Unk_10d845f0();
    void* Unk_10d84960();

private:
    void* unk_00;
};

// UnkType_10d84960::Unk_10d84960
void* UnkType_10d84960::Unk_10d84960()
{
    if (!Unk_10d845f0()) {
        return 0;
    }
    return unk_00;
}

// File offset 0x484be0, VA 0x10d84be0: it returns 1 when the circular difference of the eight-bit
// values at 0x0, Other's value less this one's, is positive; the inline helper brings a difference
// into range by adding or removing 0x100. The class, method and member names are invented; the
// offsets and the bytes are the binary's.

extern "C" int __cdecl abs(int Value);
#pragma intrinsic(abs)

class UnkType_10d84be0
{
public:
    int UnkDelta(const UnkType_10d84be0& Other) const
    {
        int Mine = unk_0;
        int Theirs = Other.unk_0;
        int Delta = Mine - Theirs;

        if ( abs(Delta) < 0x80 )
        {
            return Delta;
        }
        return Mine < Theirs ? Delta + 0x100 : Delta - 0x100;
    }

    int Unk_10d84be0(const UnkType_10d84be0& Other) const;

    unsigned char unk_0;
};

// UnkType_10d84be0::Unk_10d84be0
int UnkType_10d84be0::Unk_10d84be0(const UnkType_10d84be0& Other) const
{
    return Other.UnkDelta(*this) > 0;
}

// Thiscall method at VA 0x10d84d40. Its log message names it SetMasterStation. Unless the given
// 8-bit number is higher than its own at 0x14 (counting modulo 256), it calls its twelfth virtual
// method with 1 and logs, at level 4, "Incorrect call to SetMasterStation: %d (%x) is not higher
// than %d (%x)" with both numbers and keys. It then assigns its reference at 0x8 one built from the
// given key (constructor at 0x10d8ef70, assignment at 0x10d8ef20, destructor at 0x10d8edb0) and
// keeps the number at 0x14. The class, method and parameter names are invented.

void Unk_10d97ba0(int Level, const unsigned short* Format, ...);

// guess: the inline that tells how far the current 8-bit number is ahead of the given one,
// counting modulo 256
inline int NumberDifference(int Number, int Current)
{
    int Difference = Current - Number;

    if ( abs(Difference) < 0x80 )
    {
        return Difference;
    }
    if ( Current < Number )
    {
        return Difference + 0x100;
    }
    return Difference - 0x100;
}

struct UnkType_10d84d40_Key
{
    UnkType_10d84d40_Key(const UnkType_10d84d40_Key& Other) : unk_0(Other.unk_0) {}

    int unk_0;
};

class UnkType_10d84d40_Ref
{
public:
    UnkType_10d84d40_Ref(UnkType_10d84d40_Key Key);
    ~UnkType_10d84d40_Ref();
    UnkType_10d84d40_Ref& operator=(const UnkType_10d84d40_Ref& Other);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10d84d40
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
    virtual void VirtualSlot11(int Value);

    void Unk_10d84d40(UnkType_10d84d40_Key Station, unsigned char Number);

private:
    int unk_4;
    UnkType_10d84d40_Ref unk_8;
    unsigned char unk_14;
};

// UnkType_10d84d40::Unk_10d84d40
void UnkType_10d84d40::Unk_10d84d40(UnkType_10d84d40_Key Station, unsigned char Number)
{
    if ( unk_14 == Number || NumberDifference(Number, unk_14) > 0 )
    {
        VirtualSlot11(1);
        Unk_10d97ba0(4, L"Incorrect call to SetMasterStation: %d (%x) is not higher than %d (%x)",
                     Number, Station.unk_0, unk_14, unk_8.unk_4);
    }
    unk_8 = Station;
    unk_14 = Number;
}

// Thiscall at VA 0x10d85e70: calls the method at VA 0x10d85750 on the same object with the address
// of the member at offset 0x18 and its two arguments. All names are invented.

class UnkType_10d85e70
{
public:
    void Unk_10d85750(void* Member, int First, int Second);
    void Unk_10d85e70(int First, int Second);

private:
    unsigned char unk_00[0x18];
    int unk_18;
};

// UnkType_10d85e70::Unk_10d85e70
void UnkType_10d85e70::Unk_10d85e70(int First, int Second)
{
    Unk_10d85750(&unk_18, First, Second);
}

// Thiscall method at VA 0x10d86130. Between the two calls on the object at 0x1131a678 (each skipped
// while the flag at 0x1131a67c is set) it decrements the 16-bit count at 0x04; when the count
// reaches zero it stores 1 back and, after the second call, tail-calls the method at 0x10d86030.
// The class and method names are invented.

class UnkType_10d86130
{
public:
    void Unk_10d86130();
    void Unk_10d86030();

private:
    int unk_0;
    short unk_4;
};

// UnkType_10d86130::Unk_10d86130
void UnkType_10d86130::Unk_10d86130()
{
    bool bAlive = true;

    if ( !GUnk_1131a67c )
    {
        GUnk_1131a678.Unk_10d8b2f0();
    }
    if ( --unk_4 == 0 )
    {
        unk_4 = 1;
        bAlive = false;
    }
    if ( !GUnk_1131a67c )
    {
        GUnk_1131a678.Unk_10d8b300();
    }
    if ( !bAlive )
    {
        Unk_10d86030();
    }
}

// Free function at VA 0x10d86ab0: calls the free function at VA 0x10d86600 with its first argument,
// its four-byte by-value second argument and 0, and returns the result. All names are invented.

class UnkType_10d86ab0_Param
{
public:
    UnkType_10d86ab0_Param(const UnkType_10d86ab0_Param& Other) : unk_00(Other.unk_00) {}

private:
    int unk_00;
};

int Unk_10d86600(int Value, UnkType_10d86ab0_Param Param, int Flags);

// Unk_10d86ab0
int Unk_10d86ab0(int Value, UnkType_10d86ab0_Param Param)
{
    return Unk_10d86600(Value, Param, 0);
}

// Free function at VA 0x10d8f430: calls the free function at VA 0x10d86a90 with the global at VA
// 0x1131a698 and its argument, and returns the result. All names are invented.

int Unk_10d86a90(int Global, int Value);

// Unk_10d8f430
int Unk_10d8f430(int Value)
{
    return Unk_10d86a90(GUnk_1131a698, Value);
}
