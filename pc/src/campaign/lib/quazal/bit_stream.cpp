// bit_stream.cpp -- functions at file offsets 0x4ef140 to 0x4ef650.

// Thiscall at VA 0x10def140: stores eight times the result of the method at VA 0x10dcddb0 of the
// object at offset 4 at offset 0x10. All names are invented.

class UnkType_10dcddb0
{
public:
    int Unk_10dcddb0();
};

class UnkType_10def140
{
public:
    void Unk_10def140();

private:
    int unk_00;
    UnkType_10dcddb0* unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

// UnkType_10def140::Unk_10def140
void UnkType_10def140::Unk_10def140()
{
    unk_10 = unk_04->Unk_10dcddb0() * 8;
}

// File offset 0x4ef160, VA 0x10def160: it calls the method at 0x10dcdd50 of the object at offset 4
// and clears the ints at offsets 0x10, 8 and 0xc. The class, method and member names are invented;
// the offset and the bytes are the binary's.

class UnkType_10def160_Callee
{
public:
    void Unk_10dcdd50();
};

class UnkType_10def160
{
public:
    int unk_0;
    UnkType_10def160_Callee* unk_4;
    int unk_8;
    int unk_c;
    int unk_10;

    void Unk_10def160();
};

// UnkType_10def160::Unk_10def160
void UnkType_10def160::Unk_10def160()
{
    unk_4->Unk_10dcdd50();
    unk_10 = 0;
    unk_8 = 0;
    unk_c = 0;
}

// Method at VA 0x10def1a0: writes a byte at the byte index at 0x08 and bit offset at 0x0c of the
// buffer at 0x04 (whose method at VA 0x10dce1a0 returns the address of a byte), splitting it over
// two bytes when the bit offset is not zero, then advances the byte index and adds eight to the bit
// count at 0x10. The class, method and member names are invented; the offsets and the address are
// the binary's.

class UnkType_10def1a0_Buffer
{
public:
    unsigned char* Unk_10dce1a0(int Index);
};

class UnkType_10def1a0
{
public:
    void Unk_10def1a0(unsigned char Value);

    int unk_00;
    UnkType_10def1a0_Buffer* unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

// UnkType_10def1a0::Unk_10def1a0
void UnkType_10def1a0::Unk_10def1a0(unsigned char Value)
{
    if ( unk_0c == 0 )
    {
        *unk_04->Unk_10dce1a0(unk_08) = Value;
    }
    else
    {
        unsigned char Shift = (unsigned char)( 8 - unk_0c );
        unsigned char Back = (unsigned char)( 8 - Shift );
        unsigned char High = (unsigned char)( Value >> Back );
        *unk_04->Unk_10dce1a0(unk_08) = *unk_04->Unk_10dce1a0(unk_08) | High;
        *unk_04->Unk_10dce1a0(unk_08 + 1) =
            (unsigned char)( (unsigned char)( (unsigned char)( High << Back ) ^ Value ) << Shift );
    }
    unk_08++;
    unk_10 += 8;
}

// Method at VA 0x10def240: writes one bit (most significant first) into the byte buffer at 0x04 at
// byte 0x08, bit 0x0c (setting the whole byte at bit 0), advances the position and counts the bit
// at 0x10. The class, method and member names are invented; the offsets and the address are the
// binary's.

class UnkType_10def240_Buffer
{
public:
    unsigned char& Unk_10dce1a0(int Index);
};

class UnkType_10def240
{
public:
    void Unk_10def240(bool Bit);

    bool unk_00;
    UnkType_10def240_Buffer* unk_04;
    unsigned int unk_08;
    unsigned int unk_0c;
    unsigned int unk_10;
};

// UnkType_10def240::Unk_10def240
void UnkType_10def240::Unk_10def240(bool Bit)
{
    if ( unk_0c == 0 )
    {
        unk_04->Unk_10dce1a0(unk_08) = Bit << 7;
    }
    else if ( Bit == 1 )
    {
        unk_04->Unk_10dce1a0(unk_08) =
            unk_04->Unk_10dce1a0(unk_08) | ( 1 << (unsigned char)( 7 - (unsigned char)unk_0c ) );
    }
    if ( ++unk_0c == 8 )
    {
        unk_0c = 0;
        unk_08++;
    }
    unk_10++;
}

// Method at VA 0x10def5e0: reads eight bits from the byte buffer at 0x04 at byte 0x08, bit 0x0c,
// into its argument and advances one byte; sets the flag at 0x00 instead when that would pass the
// bit limit at 0x10. The class, method and member names are invented; the offsets and the address
// are the binary's.

class UnkType_10def5e0_Buffer
{
public:
    unsigned char& Unk_10dce1a0(int Index);
};

class UnkType_10def5e0
{
public:
    void Unk_10def5e0(unsigned char* Out);

    bool unk_00;
    UnkType_10def5e0_Buffer* unk_04;
    unsigned int unk_08;
    unsigned int unk_0c;
    unsigned int unk_10;
};

// UnkType_10def5e0::Unk_10def5e0
void UnkType_10def5e0::Unk_10def5e0(unsigned char* Out)
{
    if ( unk_08 * 8 + unk_0c + 8 > unk_10 )
    {
        unk_00 = true;
        return;
    }
    unsigned char Remaining = 8 - (unsigned char)unk_0c;
    unsigned char High = unk_04->Unk_10dce1a0(unk_08) << (unsigned char)( 8 - Remaining );
    *Out = ( unk_04->Unk_10dce1a0(unk_08 + 1) >> Remaining ) | High;
    unk_08++;
}

// Method at VA 0x10def650: reads one bit (most significant first) from the byte buffer at 0x04 at
// byte 0x08, bit 0x0c, into its argument and advances the position; sets the flag at 0x00 instead
// when that would pass the bit limit at 0x10. The class, method and member names are invented; the
// offsets and the address are the binary's.

class UnkType_10def650_Buffer
{
public:
    unsigned char& Unk_10dce1a0(int Index);
};

class UnkType_10def650
{
public:
    void Unk_10def650(bool* Out);

    bool unk_00;
    UnkType_10def650_Buffer* unk_04;
    unsigned int unk_08;
    unsigned int unk_0c;
    unsigned int unk_10;
};

// UnkType_10def650::Unk_10def650
void UnkType_10def650::Unk_10def650(bool* Out)
{
    if ( unk_08 * 8 + unk_0c + 1 > unk_10 )
    {
        unk_00 = true;
        return;
    }
    unsigned char Mask = 1 << ( 7 - unk_0c );
    *Out = ( unk_04->Unk_10dce1a0(unk_08) & Mask ) == Mask;
    if ( ++unk_0c == 8 )
    {
        unk_0c = 0;
        unk_08++;
    }
}
