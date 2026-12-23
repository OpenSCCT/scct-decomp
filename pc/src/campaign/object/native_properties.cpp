// native_properties.cpp -- functions at file offsets 0x3e9120 to 0x3ed7c0.

// File offset 0x3e9120, VA 0x10ce9120: it copies an element whose byte size is the halfword at 0x34
// from Source to Dest, a one-byte element by a single store. Its third parameter is unused. The
// class, method, member and parameter names are invented; the offsets and the bytes are the
// binary's.

extern "C" void* __cdecl memcpy(void* Dest, const void* Source, unsigned int Count);
#pragma intrinsic(memcpy)

class UnkType_10ce9120
{
public:
    void Unk_10ce9120(void* Dest, const void* Source, int) const;

    unsigned char unk_0[0x34];
    unsigned short unk_34;
};

// UnkType_10ce9120::Unk_10ce9120
void UnkType_10ce9120::Unk_10ce9120(void* Dest, const void* Source, int) const
{
    if ( unk_34 == 1 )
    {
        *(unsigned char*)Dest = *(const unsigned char*)Source;
    }
    else
    {
        memcpy(Dest, Source, unk_34);
    }
}

// A member function at VA 0x10ce9190 taking two arguments: it passes the wide string L"BYTE" to the
// member at VA 0x10ccdfb0 of the object its first argument refers to. It does not read this or its
// second argument. guess: a property class writing its C++ type name to an output device. The
// class, method and parameter names are invented; the addresses and the string are the binary's.

class UnkType_10ccdfb0
{
public:
    void Unk_10ccdfb0(const unsigned short* Text);
};

class UnkType_10ce9190
{
public:
    void Unk_10ce9190(UnkType_10ccdfb0& Out, int Flags);
};

// UnkType_10ce9190::Unk_10ce9190
void UnkType_10ce9190::Unk_10ce9190(UnkType_10ccdfb0& Out, int Flags)
{
    Out.Unk_10ccdfb0(L"BYTE");
}

// File offset 0x3e91c0, VA 0x10ce91c0: it copies as many words from Source to Dest as the halfword
// at 0x34 says, a single word by one store. Its third parameter is unused. The class, method,
// member and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10ce91c0
{
public:
    void Unk_10ce91c0(int* Dest, const int* Source, int) const;

    unsigned char unk_0[0x34];
    unsigned short unk_34;
};

// UnkType_10ce91c0::Unk_10ce91c0
void UnkType_10ce91c0::Unk_10ce91c0(int* Dest, const int* Source, int) const
{
    int Index;

    if ( unk_34 == 1 )
    {
        *Dest = *Source;
    }
    else
    {
        for ( Index = 0; Index < unk_34; Index++ )
        {
            Dest[Index] = Source[Index];
        }
    }
}

// File offset 0x3e9210, VA 0x10ce9210: it returns 1 when the word First points to equals the word
// Second points to, a null Second standing for 0. It never reads its this pointer. The class,
// method and parameter names are invented; the bytes are the binary's.

class UnkType_10ce9210
{
public:
    int Unk_10ce9210(const int* First, const int* Second) const;
};

// UnkType_10ce9210::Unk_10ce9210
int UnkType_10ce9210::Unk_10ce9210(const int* First, const int* Second) const
{
    return *First == ( Second != 0 ? *Second : 0 );
}

// A member function at VA 0x10ce9270 taking four arguments: it formats the int its second argument
// points to with L"%i" into the buffer its first argument points to, through the free function at
// VA 0x10ccb0d0. It does not read this or its last two arguments. guess: an integer property
// exporting its value as text. The class, method and parameter names are invented; the addresses
// and the format string are the binary's.

int Unk_10ccb0d0(unsigned short* Dest, const unsigned short* Format, ...);

class UnkType_10ce9270
{
public:
    void Unk_10ce9270(unsigned short* ValueText, int* Value, int* DefaultValue, int Flags);
};

// UnkType_10ce9270::Unk_10ce9270
void UnkType_10ce9270::Unk_10ce9270(unsigned short* ValueText, int* Value, int* DefaultValue,
    int Flags)
{
    Unk_10ccb0d0(ValueText, L"%i", *Value);
}

// File offset 0x3e9290, VA 0x10ce9290: when Text starts with '-' or a digit it stores the number
// parsed by the function at 0x10ccaea0 through Out; it then skips every '-' and digit and returns
// the rest of Text. It never reads its this pointer or its third argument. The class, method and
// parameter names are invented; the offsets and the bytes are the binary's.

int Unk_10ccaea0(const unsigned short* Text);

class UnkType_10ce9290
{
public:
    const unsigned short* Unk_10ce9290(const unsigned short* Text, int* Out, int Unused) const;
};

// UnkType_10ce9290::Unk_10ce9290
const unsigned short* UnkType_10ce9290::Unk_10ce9290(const unsigned short* Text, int* Out,
                                                     int Unused) const
{
    if ( *Text == '-' || (*Text >= '0' && *Text <= '9') )
    {
        *Out = Unk_10ccaea0(Text);
    }
    while ( *Text == '-' || (*Text >= '0' && *Text <= '9') )
    {
        Text++;
    }
    return Text;
}

// File offset 0x3e9350, VA 0x10ce9350: it returns 1 when the words First and Second point to agree
// in the bits of the mask at 0x54, a null Second standing for 0. The class, method, member and
// parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10ce9350
{
public:
    int Unk_10ce9350(const unsigned int* First, const unsigned int* Second) const;

    unsigned char unk_0[0x54];
    unsigned int unk_54;
};

// UnkType_10ce9350::Unk_10ce9350
int UnkType_10ce9350::Unk_10ce9350(const unsigned int* First, const unsigned int* Second) const
{
    return ( ( *First ^ ( Second != 0 ? *Second : 0 ) ) & unk_54 ) == 0;
}

// File offset 0x3e9410, VA 0x10ce9410: it copies as many words from Source to Dest as the halfword
// at 0x34 says, a single word by one store. Its third parameter is unused. The class, method,
// member and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10ce9410
{
public:
    void Unk_10ce9410(int* Dest, const int* Source, int) const;

    unsigned char unk_0[0x34];
    unsigned short unk_34;
};

// UnkType_10ce9410::Unk_10ce9410
void UnkType_10ce9410::Unk_10ce9410(int* Dest, const int* Source, int) const
{
    int Index;

    if ( unk_34 == 1 )
    {
        *Dest = *Source;
    }
    else
    {
        for ( Index = 0; Index < unk_34; Index++ )
        {
            Dest[Index] = Source[Index];
        }
    }
}

// Method at VA 0x10ce9460: returns whether the float First points to equals the float Second points
// to, or zero when Second is null. It does not read its this pointer. The class, method and
// parameter names are invented; the bytes are the binary's.

class UnkType_10ce9460
{
public:
    int Unk_10ce9460(float* First, float* Second);
};

// UnkType_10ce9460::Unk_10ce9460
int UnkType_10ce9460::Unk_10ce9460(float* First, float* Second)
{
    return *First == ( Second ? *Second : 0.0f );
}

// A member function at VA 0x10ce9490 taking three arguments: it calls virtual slot 1 of its first
// argument with the second argument and the length 4. It does not read this or its third argument.
// guess: a property class serializing a 4-byte value through an archive. The class, method and
// parameter names are invented; the addresses, the slot and the length are the binary's.

class UnkType_10ce9490_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void Unk_Slot1(void* Data, int Length);
};

class UnkType_10ce9490
{
public:
    void Unk_10ce9490(UnkType_10ce9490_Archive& Ar, void* Value, int MaxBytes);
};

// UnkType_10ce9490::Unk_10ce9490
void UnkType_10ce9490::Unk_10ce9490(UnkType_10ce9490_Archive& Ar, void* Value, int MaxBytes)
{
    Ar.Unk_Slot1(Value, 4);
}

// A member function at VA 0x10ce94d0 taking four arguments: it formats the float its second
// argument points to with L"%f" into the buffer its first argument points to, through the free
// function at VA 0x10ccb0d0. It does not read this or its last two arguments. guess: a float
// property exporting its value as text. The class, method and parameter names are invented; the
// addresses and the format string are the binary's.

class UnkType_10ce94d0
{
public:
    void Unk_10ce94d0(unsigned short* ValueText, float* Value, float* DefaultValue, int Flags);
};

// UnkType_10ce94d0::Unk_10ce94d0
void UnkType_10ce94d0::Unk_10ce94d0(unsigned short* ValueText, float* Value, float* DefaultValue,
    int Flags)
{
    Unk_10ccb0d0(ValueText, L"%f", *Value);
}

// File offset 0x3e95b0, VA 0x10ce95b0: it returns 1 when the word First points to equals the word
// Second points to, a null Second standing for 0. It never reads its this pointer. The class,
// method and parameter names are invented; the bytes are the binary's.

class UnkType_10ce95b0
{
public:
    int Unk_10ce95b0(const int* First, const int* Second) const;
};

// UnkType_10ce95b0::Unk_10ce95b0
int UnkType_10ce95b0::Unk_10ce95b0(const int* First, const int* Second) const
{
    return *First == ( Second != 0 ? *Second : 0 );
}

// A member function at VA 0x10ce95f0 taking three arguments: it calls virtual slot 6 of its first
// argument with the second argument. It does not read this or its third argument. The class, method
// and parameter names are invented; the addresses and the slot are the binary's.

class UnkType_10ce95f0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(void* Value);
};

class UnkType_10ce95f0
{
public:
    void Unk_10ce95f0(UnkType_10ce95f0_Archive& Ar, void* Value, int MaxBytes);
};

// UnkType_10ce95f0::Unk_10ce95f0
void UnkType_10ce95f0::Unk_10ce95f0(UnkType_10ce95f0_Archive& Ar, void* Value, int MaxBytes)
{
    Ar.VirtualSlot6(Value);
}

// A member function at VA 0x10ce9610 that passes the wide string L"class %s*" and the result of
// virtual slot 34 of the object the pointer at 0x54 refers to to the free function at VA
// 0x10cce100, together with its first argument. It does not read its second argument. guess: an
// object property writing its C++ type. The class, method and member names are invented; the
// offsets, addresses, slot and string are the binary's.

class UnkType_10cce100;

void Unk_10cce100(UnkType_10cce100& Out, const unsigned short* Format, ...);

class UnkType_10ce9610_Item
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
    virtual const unsigned short* VirtualSlot34();
};

class UnkType_10ce9610
{
public:
    void Unk_10ce9610(UnkType_10cce100& Out, int Flags);

private:
    unsigned char unk_00[0x54];
    UnkType_10ce9610_Item* unk_54;
};

// UnkType_10ce9610::Unk_10ce9610
void UnkType_10ce9610::Unk_10ce9610(UnkType_10cce100& Out, int Flags)
{
    Unk_10cce100(Out, L"class %s*", unk_54->VirtualSlot34());
}

// File offset 0x3e9690, VA 0x10ce9690: it copies as many words from Source to Dest as the halfword
// at 0x34 says, a single word by one store. Its third parameter is unused. The class, method,
// member and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10ce9690
{
public:
    void Unk_10ce9690(int* Dest, const int* Source, int) const;

    unsigned char unk_0[0x34];
    unsigned short unk_34;
};

// UnkType_10ce9690::Unk_10ce9690
void UnkType_10ce9690::Unk_10ce9690(int* Dest, const int* Source, int) const
{
    int Index;

    if ( unk_34 == 1 )
    {
        *Dest = *Source;
    }
    else
    {
        for ( Index = 0; Index < unk_34; Index++ )
        {
            Dest[Index] = Source[Index];
        }
    }
}

// A member function at VA 0x10ce96e0 taking three arguments: it calls virtual slot 7 of its first
// argument with the second argument. It does not read this or its third argument. The class, method
// and parameter names are invented; the addresses and the slot are the binary's.

class UnkType_10ce96e0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(void* Value);
    virtual void VirtualSlot7(void* Value);
};

class UnkType_10ce96e0
{
public:
    void Unk_10ce96e0(UnkType_10ce96e0_Archive& Ar, void* Value, int MaxBytes);
};

// UnkType_10ce96e0::Unk_10ce96e0
void UnkType_10ce96e0::Unk_10ce96e0(UnkType_10ce96e0_Archive& Ar, void* Value, int MaxBytes)
{
    Ar.VirtualSlot7(Value);
}

// A member function at VA 0x10ce9720 taking three arguments: it passes the first two to the free
// function at VA 0x10cce480. It does not read this or its third argument. The class, method and
// parameter names are invented; the addresses are the binary's.

class UnkType_10cce480;

void Unk_10cce480(UnkType_10cce480& Ar, void* Value);

class UnkType_10ce9720
{
public:
    void Unk_10ce9720(UnkType_10cce480& Ar, void* Value, int MaxBytes);
};

// UnkType_10ce9720::Unk_10ce9720
void UnkType_10ce9720::Unk_10ce9720(UnkType_10cce480& Ar, void* Value, int MaxBytes)
{
    Unk_10cce480(Ar, Value);
}

// File offset 0x3e9760, VA 0x10ce9760: for each of the word at 0x58 elements it passes the element
// of First and the element of Second (or null when Second is null), each the 16-bit size at 0x36 of
// the object at 0x54 apart, to virtual slot 30 of that object, and returns 0 at the first that
// fails; otherwise it returns 1. The class, method, member, local and parameter names are invented;
// the offsets, the slot and the bytes are the binary's.

class UnkType_10ce9760_Inner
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
    virtual int VirtualSlot30(unsigned char* First, unsigned char* Second);

    unsigned char unk_4[0x32];
    unsigned short unk_36;
};

class UnkType_10ce9760
{
public:
    int Unk_10ce9760(unsigned char* First, unsigned char* Second);

    unsigned char unk_0[0x54];
    UnkType_10ce9760_Inner* unk_54;
    int unk_58;
};

// UnkType_10ce9760::Unk_10ce9760
int UnkType_10ce9760::Unk_10ce9760(unsigned char* First, unsigned char* Second)
{
    int Index;

    for ( Index = 0; Index < unk_58; Index++ )
    {
        if ( !unk_54->VirtualSlot30(First + Index * unk_54->unk_36,
                                    Second ? Second + Index * unk_54->unk_36 : 0) )
        {
            return 0;
        }
    }
    return 1;
}

// File offset 0x3e99a0, VA 0x10ce99a0: for each of the word at 0x58 items it calls virtual slot 39
// of the object at 0x54 with the item's place in First and, when Second is set, in Second (stride:
// that object's halfword at 0x36), and 0. Its third argument is unused. The class, method, member
// and parameter names are invented; the offsets, the slot and the bytes are the binary's.

class UnkType_10ce99a0_Device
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
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39(unsigned char* First, unsigned char* Second, int Flags);

    unsigned char unk_4[0x32];
    unsigned short unk_36;
};

class UnkType_10ce99a0
{
public:
    void Unk_10ce99a0(unsigned char* First, unsigned char* Second, int Unused);

    unsigned char unk_0[0x54];
    UnkType_10ce99a0_Device* unk_54;
    int unk_58;
};

// UnkType_10ce99a0::Unk_10ce99a0
void UnkType_10ce99a0::Unk_10ce99a0(unsigned char* First, unsigned char* Second, int Unused)
{
    int Index;

    for ( Index = 0; Index < unk_58; Index++ )
    {
        unk_54->VirtualSlot39(First + unk_54->unk_36 * Index,
                              Second ? Second + unk_54->unk_36 * Index : 0, 0);
    }
}

// Constructor of the class at VA 0x10ce9f70: it passes 0 to the base constructor at VA 0x10ce3ad0,
// stores 1 in the 16-bit value at 0x34 and clears the int at 0x50. The class names are invented;
// the offsets and addresses are the binary's.

class UnkType_10ce3ad0
{
public:
    UnkType_10ce3ad0(int Value);
    virtual ~UnkType_10ce3ad0();

private:
    unsigned char unk_04[0x34 - 4];
};

class UnkType_10ce9f70 : public UnkType_10ce3ad0
{
public:
    UnkType_10ce9f70();
    virtual ~UnkType_10ce9f70();

private:
    short unk_34;
    unsigned char unk_36[0x50 - 0x36];
    int unk_50;
};

// UnkType_10ce9f70::UnkType_10ce9f70
UnkType_10ce9f70::UnkType_10ce9f70()
    : UnkType_10ce3ad0(0)
{
    unk_34 = 1;
    unk_50 = 0;
}

// File offset 0x3ea000, VA 0x10cea000: it serializes this object through Ar: the method at
// 0x10ce4280 first, then the halfword at 0x34 and the word at 0x38 through Ar's virtual slot 1, and
// the words at 0x3c and 0x40 through its chained slot 7. When Ar's word at 0x18 is set it clears
// the halfword at 0x44 and the word at 0x4c. The class, method, member and parameter names are
// invented; the offsets, the slots and the bytes are the binary's.

class UnkType_10cea000_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual UnkType_10cea000_Archive& VirtualSlot7(int& Value);

    unsigned char unk_4[0x14];
    int unk_18;
};

class UnkType_10cea000
{
public:
    void Unk_10ce4280(UnkType_10cea000_Archive& Ar);
    void Unk_10cea000(UnkType_10cea000_Archive& Ar);

    unsigned char unk_0[0x34];
    short unk_34;
    short unk_36;
    int unk_38;
    int unk_3c;
    int unk_40;
    short unk_44;
    short unk_46;
    int unk_48;
    int unk_4c;
};

// UnkType_10cea000::Unk_10cea000
void UnkType_10cea000::Unk_10cea000(UnkType_10cea000_Archive& Ar)
{
    Unk_10ce4280(Ar);
    Ar.VirtualSlot1(&unk_34, 2);
    Ar.VirtualSlot1(&unk_38, 4);
    Ar.VirtualSlot7(unk_3c).VirtualSlot7(unk_40);
    if ( Ar.unk_18 != 0 )
    {
        unk_44 = 0;
        unk_4c = 0;
    }
}

// File offset 0x3ea100, VA 0x10cea100: it returns 1 when the product of the halfwords at 0x36 and
// 0x34 is nonzero, the word at 0x3c is set or bits 0xc00 of the word at 0x38 are clear, and the
// word at 0x20 is not 0x2a5. The class, method and member names are invented; the offsets and the
// bytes are the binary's.

class UnkType_10cea100
{
public:
    int Unk_10cea100() const;

    unsigned char unk_0[0x20];
    int unk_20;
    unsigned char unk_24[0x10];
    unsigned short unk_34;
    unsigned short unk_36;
    unsigned int unk_38;
    int unk_3c;
};

// UnkType_10cea100::Unk_10cea100
int UnkType_10cea100::Unk_10cea100() const
{
    return unk_36 * unk_34 != 0
        && ( unk_3c != 0 || ( unk_38 & 0xc00 ) == 0 )
        && unk_20 != 0x2a5;
}

// A member function at VA 0x10cea2c0 taking two arguments it does not read: it stores 1 in the
// 16-bit value at 0x36 and the result of virtual slot 22 of the object the pointer at 0x18 refers
// to in the 16-bit value at 0x44. The class, method and member names are invented; the offsets and
// the slot are the binary's.

class UnkType_10cea2c0_Item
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
    virtual short VirtualSlot22();
};

class UnkType_10cea2c0
{
public:
    void Unk_10cea2c0(int First, int Second);

private:
    unsigned char unk_00[0x18];
    UnkType_10cea2c0_Item* unk_18;
    unsigned char unk_1c[0x36 - 0x1c];
    short unk_36;
    unsigned char unk_38[0x44 - 0x38];
    short unk_44;
};

// UnkType_10cea2c0::Unk_10cea2c0
void UnkType_10cea2c0::Unk_10cea2c0(int First, int Second)
{
    unk_36 = 1;
    unk_44 = unk_18->VirtualSlot22();
}

// A member function at VA 0x10cea2e0 taking three arguments: it calls virtual slot 1 of its first
// argument with the second argument and the length 1. It does not read this or its third argument.
// guess: a property class serializing a 1-byte value through an archive. The class, method and
// parameter names are invented; the addresses, the slot and the length are the binary's.

class UnkType_10cea2e0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void Unk_Slot1(void* Data, int Length);
};

class UnkType_10cea2e0
{
public:
    void Unk_10cea2e0(UnkType_10cea2e0_Archive& Ar, void* Value, int MaxBytes);
};

// UnkType_10cea2e0::Unk_10cea2e0
void UnkType_10cea2e0::Unk_10cea2e0(UnkType_10cea2e0_Archive& Ar, void* Value, int MaxBytes)
{
    Ar.Unk_Slot1(Value, 1);
}

// A member function at VA 0x10cea300 that passes its argument to the member at VA 0x10cea000 and
// then calls virtual slot 6 of the argument's object with the address of the member at 0x54. guess:
// serializes the object through an archive after its base class. The class, method and member names
// are invented; the offsets, addresses and slot are the binary's.

class UnkType_10cea300_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(int* Value);
};

class UnkType_10cea300
{
public:
    void Unk_10cea000(UnkType_10cea300_Archive& Ar);
    void Unk_10cea300(UnkType_10cea300_Archive& Ar);

private:
    unsigned char unk_00[0x54];
    int unk_54;
};

// UnkType_10cea300::Unk_10cea300
void UnkType_10cea300::Unk_10cea300(UnkType_10cea300_Archive& Ar)
{
    Unk_10cea000(Ar);
    Ar.VirtualSlot6(&unk_54);
}

// A member function at VA 0x10cea350 taking three arguments: it calls virtual slot 1 of its first
// argument with the second argument and the length 4. It does not read this or its third argument.
// guess: a property class serializing a 4-byte value through an archive. The class, method and
// parameter names are invented; the addresses, the slot and the length are the binary's.

class UnkType_10cea350_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void Unk_Slot1(void* Data, int Length);
};

class UnkType_10cea350
{
public:
    void Unk_10cea350(UnkType_10cea350_Archive& Ar, void* Value, int MaxBytes);
};

// UnkType_10cea350::Unk_10cea350
void UnkType_10cea350::Unk_10cea350(UnkType_10cea350_Archive& Ar, void* Value, int MaxBytes)
{
    Ar.Unk_Slot1(Value, 4);
}

// A member function at VA 0x10cea610 that passes its argument to the member at VA 0x10cea000 and
// then calls virtual slot 6 of the argument's object with the address of the member at 0x54. guess:
// serializes the object through an archive after its base class. The class, method and member names
// are invented; the offsets, addresses and slot are the binary's.

class UnkType_10cea610_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(int* Value);
};

class UnkType_10cea610
{
public:
    void Unk_10cea000(UnkType_10cea610_Archive& Ar);
    void Unk_10cea610(UnkType_10cea610_Archive& Ar);

private:
    unsigned char unk_00[0x54];
    int unk_54;
};

// UnkType_10cea610::Unk_10cea610
void UnkType_10cea610::Unk_10cea610(UnkType_10cea610_Archive& Ar)
{
    Unk_10cea000(Ar);
    Ar.VirtualSlot6(&unk_54);
}

// File offset 0x3ea7d0, VA 0x10cea7d0: it writes the text of Value (data at 0x0, count at 0x4, an
// empty string when the count is zero) to Out: copied through the function at 0x10ccae50, or, when
// bit 1 of Flags is set, formatted in quotes through the function at 0x10ccb0d0 with the retail
// format "\"%s\"". It never reads its this pointer. The class, function, structure, member and
// parameter names are invented; the offsets, the format and the bytes are the binary's.

unsigned short* Unk_10ccae50(unsigned short* Out, const unsigned short* Text);

int Unk_10ccb0d0(unsigned short* Out, const unsigned short* Format, ...);

struct UnkType_10cea7d0_String
{
    unsigned short* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10cea7d0
{
public:
    void Unk_10cea7d0(unsigned short* Out, const UnkType_10cea7d0_String* Value,
                      const UnkType_10cea7d0_String* Default, int Flags);
};

// UnkType_10cea7d0::Unk_10cea7d0
void UnkType_10cea7d0::Unk_10cea7d0(unsigned short* Out, const UnkType_10cea7d0_String* Value,
                                    const UnkType_10cea7d0_String* Default, int Flags)
{
    if ( !(Flags & 2) )
    {
        Unk_10ccae50(Out, Value->unk_4 ? Value->unk_0 : L"");
    }
    else
    {
        Unk_10ccb0d0(Out, L"\"%s\"", Value->unk_4 ? Value->unk_0 : L"");
    }
}

// File offset 0x3ea900, VA 0x10cea900: it passes the object at 0x54 to virtual slot 4 of Ar and Ar
// with null to virtual slot 29 of that object, sets the 16-bit size at 0x36 to that object's size
// times the word at 0x58, sets the 16-bit word at 0x44 to the result of virtual slot 22 of the
// object at 0x18 rounded up to a multiple of 4, and, unless bit 10 of the word at 0x38 is set,
// copies bit 17 of that object's word at 0x38 into it. It never reads Previous. The class, method,
// member and parameter names are invented; the offsets, the constants, the slots and the bytes are
// the binary's.

class UnkType_10cea900_Archive;

class UnkType_10cea900_Inner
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
    virtual void VirtualSlot29(UnkType_10cea900_Archive& Ar, UnkType_10cea900_Inner* Previous);

    unsigned char unk_4[0x32];
    unsigned short unk_36;
    unsigned int unk_38;
};

class UnkType_10cea900_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(UnkType_10cea900_Inner* Object);
};

class UnkType_10cea900_Outer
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
    virtual int VirtualSlot22();
};

class UnkType_10cea900
{
public:
    void Unk_10cea900(UnkType_10cea900_Archive& Ar, UnkType_10cea900_Inner* Previous);

    unsigned char unk_0[0x18];
    UnkType_10cea900_Outer* unk_18;
    unsigned char unk_1c[0x1a];
    unsigned short unk_36;
    unsigned int unk_38;
    unsigned char unk_3c[0x8];
    unsigned short unk_44;
    unsigned char unk_46[0xe];
    UnkType_10cea900_Inner* unk_54;
    int unk_58;
};

// UnkType_10cea900::Unk_10cea900
void UnkType_10cea900::Unk_10cea900(UnkType_10cea900_Archive& Ar,
                                    UnkType_10cea900_Inner* Previous)
{
    Ar.VirtualSlot4(unk_54);
    unk_54->VirtualSlot29(Ar, 0);
    unk_36 = unk_54->unk_36 * unk_58;
    unk_44 = (unk_18->VirtualSlot22() + 3) & ~3;
    if ( !(unk_38 & 0x400) )
    {
        unk_38 |= unk_54->unk_38 & 0x20000;
    }
}

// A member function at VA 0x10ceab10 that passes its argument to the member at VA 0x10cea000 and
// then calls virtual slot 6 of the argument's object with the address of the member at 0x54. guess:
// serializes the object through an archive after its base class. The class, method and member names
// are invented; the offsets, addresses and slot are the binary's.

class UnkType_10ceab10_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(int* Value);
};

class UnkType_10ceab10
{
public:
    void Unk_10cea000(UnkType_10ceab10_Archive& Ar);
    void Unk_10ceab10(UnkType_10ceab10_Archive& Ar);

private:
    unsigned char unk_00[0x54];
    int unk_54;
};

// UnkType_10ceab10::Unk_10ceab10
void UnkType_10ceab10::Unk_10ceab10(UnkType_10ceab10_Archive& Ar)
{
    Unk_10cea000(Ar);
    Ar.VirtualSlot6(&unk_54);
}

// File offset 0x3eac50, VA 0x10ceac50: for each of the objects at 0x54 and 0x58 it passes the
// object to virtual slot 4 of Ar and Ar with null to virtual slot 29 of the object; it then sets
// the 16-bit size at 0x36 to 20, sets the 16-bit word at 0x44 to the result of virtual slot 22 of
// the object at 0x18 rounded up to a multiple of 4, and, unless bit 10 of the word at 0x38 is set,
// sets bit 17 of it. It never reads Previous. The class, method, member and parameter names are
// invented; the offsets, the constants, the slots and the bytes are the binary's.

class UnkType_10ceac50_Archive;

class UnkType_10ceac50_Inner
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
    virtual void VirtualSlot29(UnkType_10ceac50_Archive& Ar, UnkType_10ceac50_Inner* Previous);
};

class UnkType_10ceac50_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(UnkType_10ceac50_Inner* Object);
};

class UnkType_10ceac50_Outer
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
    virtual int VirtualSlot22();
};

class UnkType_10ceac50
{
public:
    void Unk_10ceac50(UnkType_10ceac50_Archive& Ar, UnkType_10ceac50_Inner* Previous);

    unsigned char unk_0[0x18];
    UnkType_10ceac50_Outer* unk_18;
    unsigned char unk_1c[0x1a];
    unsigned short unk_36;
    unsigned int unk_38;
    unsigned char unk_3c[0x8];
    unsigned short unk_44;
    unsigned char unk_46[0xe];
    UnkType_10ceac50_Inner* unk_54;
    UnkType_10ceac50_Inner* unk_58;
};

// UnkType_10ceac50::Unk_10ceac50
void UnkType_10ceac50::Unk_10ceac50(UnkType_10ceac50_Archive& Ar,
                                    UnkType_10ceac50_Inner* Previous)
{
    Ar.VirtualSlot4(unk_54);
    unk_54->VirtualSlot29(Ar, 0);
    Ar.VirtualSlot4(unk_58);
    unk_58->VirtualSlot29(Ar, 0);
    unk_36 = 20;
    unk_44 = (unk_18->VirtualSlot22() + 3) & ~3;
    if ( !(unk_38 & 0x400) )
    {
        unk_38 |= 0x20000;
    }
}

// File offset 0x3eacf0, VA 0x10ceacf0: it passes the object at 0x54 to virtual slot 4 of Ar, copies
// that object's 16-bit size at 0x4c to 0x36, sets the 16-bit word at 0x44 to the result of virtual
// slot 22 of the object at 0x18 rounded up to the size's alignment (2 for a size of 2, 1 below 4,
// otherwise 4), and, when the word at 0x68 of the object at 0x54 is set and bit 10 of the word at
// 0x38 is clear, sets bit 17 of it. It never reads Previous. The class, method, member, local and
// parameter names are invented; the offsets, the constants, the slots and the bytes are the
// binary's.

class UnkType_10ceacf0_Inner
{
public:
    unsigned char unk_0[0x4c];
    unsigned short unk_4c;
    unsigned char unk_4e[0x1a];
    int unk_68;
};

class UnkType_10ceacf0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(UnkType_10ceacf0_Inner* Object);
};

class UnkType_10ceacf0_Outer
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
    virtual int VirtualSlot22();
};

class UnkType_10ceacf0
{
public:
    void Unk_10ceacf0(UnkType_10ceacf0_Archive& Ar, UnkType_10ceacf0_Inner* Previous);

    unsigned char unk_0[0x18];
    UnkType_10ceacf0_Outer* unk_18;
    unsigned char unk_1c[0x1a];
    unsigned short unk_36;
    unsigned int unk_38;
    unsigned char unk_3c[0x8];
    unsigned short unk_44;
    unsigned char unk_46[0xe];
    UnkType_10ceacf0_Inner* unk_54;
};

// UnkType_10ceacf0::Unk_10ceacf0
void UnkType_10ceacf0::Unk_10ceacf0(UnkType_10ceacf0_Archive& Ar,
                                    UnkType_10ceacf0_Inner* Previous)
{
    int Alignment;

    Ar.VirtualSlot4(unk_54);
    unk_36 = unk_54->unk_4c;
    Alignment = unk_36 == 2 ? 2 : unk_36 < 4 ? 1 : 4;
    unk_44 = (unk_18->VirtualSlot22() + Alignment - 1) & ~(Alignment - 1);
    if ( unk_54->unk_68 != 0 && !(unk_38 & 0x400) )
    {
        unk_38 |= 0x20000;
    }
}

// File offset 0x3ead60, VA 0x10cead60: when either word at 0x18 or 0x1c of Ar is set and the word
// at 0x20 of the object at 0x54 is none of 0x57, 0x58 and 0x5a, it passes Ar, Data and 0 to virtual
// slot 31 of that object; otherwise it passes the object to virtual slot 4 of Ar and Ar, Data and
// Third to virtual slot 30 of the object. The class, method, member and parameter names are
// invented; the offsets, the constants, the slots and the bytes are the binary's.

class UnkType_10cead60_Archive;

class UnkType_10cead60_Inner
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
    virtual void VirtualSlot30(UnkType_10cead60_Archive& Ar, unsigned char* Data, int Third);
    virtual void VirtualSlot31(UnkType_10cead60_Archive& Ar, unsigned char* Data, int Third);

    unsigned char unk_4[0x1c];
    int unk_20;
};

class UnkType_10cead60_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(UnkType_10cead60_Inner* Object);

    unsigned char unk_4[0x14];
    int unk_18;
    int unk_1c;
};

class UnkType_10cead60
{
public:
    void Unk_10cead60(UnkType_10cead60_Archive& Ar, unsigned char* Data, int Third);

    unsigned char unk_0[0x54];
    UnkType_10cead60_Inner* unk_54;
};

// UnkType_10cead60::Unk_10cead60
void UnkType_10cead60::Unk_10cead60(UnkType_10cead60_Archive& Ar, unsigned char* Data, int Third)
{
    if ( (Ar.unk_18 || Ar.unk_1c) && unk_54->unk_20 != 0x57 && unk_54->unk_20 != 0x58
        && unk_54->unk_20 != 0x5a )
    {
        unk_54->VirtualSlot31(Ar, Data, 0);
    }
    else
    {
        Ar.VirtualSlot4(unk_54);
        unk_54->VirtualSlot30(Ar, Data, Third);
    }
}

// A member function at VA 0x10ceadd0 that passes its argument to the member at VA 0x10cea000 and
// then calls virtual slot 6 of the argument's object with the address of the member at 0x54. guess:
// serializes the object through an archive after its base class. The class, method and member names
// are invented; the offsets, addresses and slot are the binary's.

class UnkType_10ceadd0_Archive
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(int* Value);
};

class UnkType_10ceadd0
{
public:
    void Unk_10cea000(UnkType_10ceadd0_Archive& Ar);
    void Unk_10ceadd0(UnkType_10ceadd0_Archive& Ar);

private:
    unsigned char unk_00[0x54];
    int unk_54;
};

// UnkType_10ceadd0::Unk_10ceadd0
void UnkType_10ceadd0::Unk_10ceadd0(UnkType_10ceadd0_Archive& Ar)
{
    Unk_10cea000(Ar);
    Ar.VirtualSlot6(&unk_54);
}

// File offset 0x3eb0b0, VA 0x10ceb0b0: it formats the byte Value to Out through the function at
// 0x10ccb0d0: with the object at 0x54 set, as the text of that object's name entry Value (names at
// 0x34, count at 0x38, text through the method at 0x10907e60) or the retail "(INVALID)" when Value
// is out of range, under "%s"; without it, as a number under "%i". It never reads Default or Flags.
// The class, function, method, member and parameter names are invented; the offsets, the strings
// and the bytes are the binary's.

class UnkType_10ceb0b0_Name
{
public:
    const unsigned short* Unk_10907e60() const;

    int unk_0;
};

class UnkType_10ceb0b0_Names
{
public:
    unsigned char unk_0[0x34];
    UnkType_10ceb0b0_Name* unk_34;
    int unk_38;
};

class UnkType_10ceb0b0
{
public:
    void Unk_10ceb0b0(unsigned short* Out, const unsigned char* Value, const unsigned char* Default,
                      int Flags);

    unsigned char unk_0[0x54];
    UnkType_10ceb0b0_Names* unk_54;
};

// UnkType_10ceb0b0::Unk_10ceb0b0
void UnkType_10ceb0b0::Unk_10ceb0b0(unsigned short* Out, const unsigned char* Value,
                                    const unsigned char* Default, int Flags)
{
    if ( unk_54 != 0 )
    {
        Unk_10ccb0d0(Out, L"%s", *Value < unk_54->unk_38 ? unk_54->unk_34[*Value].Unk_10907e60()
                                                         : L"(INVALID)");
    }
    else
    {
        Unk_10ccb0d0(Out, L"%i", *Value);
    }
}

// A member function at VA 0x10cebc30 taking three arguments: it passes the second to the member at
// VA 0x109097e0 of the object the first refers to. It does not read this or its third argument. The
// class, method and parameter names are invented; the addresses are the binary's.

class UnkType_109097e0
{
public:
    void Unk_109097e0(void* Value);
};

class UnkType_10cebc30
{
public:
    void Unk_10cebc30(UnkType_109097e0& Ar, void* Value, int MaxBytes);
};

// UnkType_10cebc30::Unk_10cebc30
void UnkType_10cebc30::Unk_10cebc30(UnkType_109097e0& Ar, void* Value, int MaxBytes)
{
    Ar.Unk_109097e0(Value);
}

// File offset 0x3ed7c0, VA 0x10ced7c0: it asks the function at 0x1091acb0 for the object behind
// Previous; when virtual slot 25 of the object at 0x18 succeeds and that object has any of bits 0
// to 30 set in its word at 0x54, it copies Previous's 16-bit word at 0x44 and doubles the found
// word into 0x54; otherwise it sets the 16-bit word at 0x44 to the result of virtual slot 22 of the
// object at 0x18 rounded up to a multiple of 4 and the word at 0x54 to 1. Either way the 16-bit
// size at 0x36 becomes 4. It never reads Ar. The class, function, member, local and parameter names
// are invented; the offsets, the constants, the slots and the bytes are the binary's.

class UnkType_10ced7c0_Found
{
public:
    unsigned char unk_0[0x54];
    unsigned int unk_54;
};

class UnkType_10ced7c0_Outer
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
    virtual int VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual int VirtualSlot25();
};

class UnkType_10ced7c0
{
public:
    void Unk_10ced7c0(void* Ar, UnkType_10ced7c0* Previous);

    unsigned char unk_0[0x18];
    UnkType_10ced7c0_Outer* unk_18;
    unsigned char unk_1c[0x1a];
    unsigned short unk_36;
    unsigned char unk_38[0xc];
    unsigned short unk_44;
    unsigned char unk_46[0xe];
    unsigned int unk_54;
};

UnkType_10ced7c0_Found* Unk_1091acb0(UnkType_10ced7c0* Object);

// UnkType_10ced7c0::Unk_10ced7c0
void UnkType_10ced7c0::Unk_10ced7c0(void* Ar, UnkType_10ced7c0* Previous)
{
    UnkType_10ced7c0_Found* Found = Unk_1091acb0(Previous);

    if ( unk_18->VirtualSlot25() && Found != 0 && (Found->unk_54 & 0x7fffffff) )
    {
        unk_44 = Previous->unk_44;
        unk_54 = Found->unk_54 << 1;
        unk_36 = 4;
    }
    else
    {
        unk_44 = (unk_18->VirtualSlot22() + 3) & ~3;
        unk_54 = 1;
        unk_36 = 4;
    }
}
