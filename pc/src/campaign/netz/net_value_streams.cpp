// net_value_streams.cpp -- functions at file offsets 0x1fdbb0 to 0x2039e0.

// Stores its argument at offset 0x00 of this. File offset 0x1fdbb0, VA 0x10afdbb0. The class and
// method names are invented; the offsets are the binary's. The argument type is a guess.

class UnkType_10afdbb0
{
public:
    void UnkMethod_10afdbb0(int value);

private:
    int unk_00;
};

// UnkType_10afdbb0::UnkMethod_10afdbb0
void UnkType_10afdbb0::UnkMethod_10afdbb0(int value)
{
    unk_00 = value;
}

// Method at VA 0x10afdd00 taking four arguments: calls the free function at VA 0x10afea40 with its
// first argument and the address of the member at 0x04; the other three arguments are unused. The
// class, member and function names are invented; the offsets and the addresses are the binary's.

class UnkType_10afdd00_04
{
public:
    int unk_00;
};

void Unk_10afea40(int Value, UnkType_10afdd00_04* Member);

class UnkType_10afdd00
{
public:
    void Unk_10afdd00(int Value, int Arg1, int Arg2, int Arg3);

private:
    int unk_00;
    UnkType_10afdd00_04 unk_04;
};

// UnkType_10afdd00::Unk_10afdd00
void UnkType_10afdd00::Unk_10afdd00(int Value, int Arg1, int Arg2, int Arg3)
{
    Unk_10afea40(Value, &unk_04);
}

// Copies the byte at offset 0x04 of the argument to this and the 24 bytes at offset 0x05 of the
// argument to offset 0x05 of this, then returns this. File offset 0x1fe9a0, VA 0x10afe9a0. The
// class and method names are invented; the offsets are the binary's. The field types and the
// meaning of the copied block are guesses.

class UnkType_10afe9a0
{
public:
    UnkType_10afe9a0 *UnkMethod_10afe9a0(UnkType_10afe9a0 *src);

private:
    unsigned char unk_00[0x04];     // not read by this function
    unsigned char unk_04;
    unsigned char unk_05[0x18];
};

// UnkType_10afe9a0::UnkMethod_10afe9a0
UnkType_10afe9a0 *UnkType_10afe9a0::UnkMethod_10afe9a0(UnkType_10afe9a0 *src)
{
    int i;

    unk_04 = src->unk_04;
    for (i = 0; i < 0x18; i++)
        unk_05[i] = src->unk_05[i];
    return this;
}

// Method at VA 0x10affa90 taking four arguments: calls the method at VA 0x10d9e850 on the object
// its first argument points to, passing the value at 0x04 of this object; the other three arguments
// are unused. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10affa90_10d9e850
{
public:
    void Unk_10d9e850(int Value);
};

class UnkType_10affa90
{
public:
    void Unk_10affa90(UnkType_10affa90_10d9e850* Target, int Arg1, int Arg2, int Arg3);

private:
    int unk_00;
    int unk_04;
};

// UnkType_10affa90::Unk_10affa90
void UnkType_10affa90::Unk_10affa90(UnkType_10affa90_10d9e850* Target, int Arg1, int Arg2, int Arg3)
{
    Target->Unk_10d9e850(unk_04);
}

// Thiscall method at VA 0x10b00120 taking a stream, a flag byte and a word. For flag bit 1 it reads
// a value through the stream's method at VA 0x10d9e050 and passes it with the word to the method at
// VA 0x10affe70; for flag bit 2 it does the same with the method at VA 0x10afff60. The class,
// method and member names are invented.

class UnkType_10b00120_Stream
{
public:
    void Unk_10d9e050(int* Value);
};

class UnkType_10b00120
{
public:
    void Unk_10b00120(UnkType_10b00120_Stream* Stream, unsigned char Flags, int Extra);
    void Unk_10affe70(int* Value, int Extra);
    void Unk_10afff60(int* Value, int Extra);
};

// UnkType_10b00120::Unk_10b00120
void UnkType_10b00120::Unk_10b00120(UnkType_10b00120_Stream* Stream, unsigned char Flags,
                                    int Extra)
{
    int Value;

    if ( Flags & 1 )
    {
        Stream->Unk_10d9e050(&Value);
        Unk_10affe70(&Value, Extra);
    }
    if ( Flags & 2 )
    {
        Stream->Unk_10d9e050(&Value);
        Unk_10afff60(&Value, Extra);
    }
}

// Method at VA 0x10b00330 taking four arguments: calls the free function at VA 0x10b039c0 with its
// first argument and the address of the member at 0x04; the other three arguments are unused. The
// class, member and function names are invented; the offsets and the addresses are the binary's.

class UnkType_10b00330_10d9e850;

class UnkType_10b00330_10b039c0
{
public:
    int unk_00;
    int unk_04;
};

void Unk_10b039c0(UnkType_10b00330_10d9e850* Target, UnkType_10b00330_10b039c0* Source);

class UnkType_10b00330
{
public:
    void Unk_10b00330(UnkType_10b00330_10d9e850* Target, int Arg1, int Arg2, int Arg3);

private:
    int unk_00;
    UnkType_10b00330_10b039c0 unk_04;
};

// UnkType_10b00330::Unk_10b00330
void UnkType_10b00330::Unk_10b00330(UnkType_10b00330_10d9e850* Target, int Arg1, int Arg2, int Arg3)
{
    Unk_10b039c0(Target, &unk_04);
}

// Thiscall method at VA 0x10b02e50 taking four arguments, of which only the first is read. It
// passes the word at offset 0x04 of each of the six 0x154-byte entries starting at 0x00 to the
// first argument's method at VA 0x10d9e970. The class, method and member names are invented.

class UnkType_10b02e50_Target
{
public:
    void Unk_10d9e970(int Value);
};

struct UnkType_10b02e50_Entry
{
    int unk_000;
    int unk_004;
    char unk_008[0x154 - 0x008];
};

class UnkType_10b02e50
{
public:
    void Unk_10b02e50(UnkType_10b02e50_Target* Target, int First, int Second, int Third);

private:
    UnkType_10b02e50_Entry unk_000[6];
};

// UnkType_10b02e50::Unk_10b02e50
void UnkType_10b02e50::Unk_10b02e50(UnkType_10b02e50_Target* Target, int First, int Second,
                                    int Third)
{
    Target->Unk_10d9e970(unk_000[0].unk_004);
    Target->Unk_10d9e970(unk_000[1].unk_004);
    Target->Unk_10d9e970(unk_000[2].unk_004);
    Target->Unk_10d9e970(unk_000[3].unk_004);
    Target->Unk_10d9e970(unk_000[4].unk_004);
    Target->Unk_10d9e970(unk_000[5].unk_004);
}

// Free function at VA 0x10b039c0: calls the method at VA 0x10d9e850 on the object its first
// argument points to, passing the value at 0x04 of the object its second argument points to. The
// class, member and function names are invented; the offsets and the addresses are the binary's.

class UnkType_10b039c0_10d9e850
{
public:
    void Unk_10d9e850(int Value);
};

class UnkType_10b039c0
{
public:
    int unk_00;
    int unk_04;
};

// Unk_10b039c0
void Unk_10b039c0(UnkType_10b039c0_10d9e850* Target, UnkType_10b039c0* Source)
{
    Target->Unk_10d9e850(Source->unk_04);
}

// Free function at VA 0x10b039e0: calls the method at VA 0x10d9df90 on the object its first
// argument points to, passing the address of offset 0x04 in the object its second argument points
// to. The class, member and function names are invented; the offsets and the addresses are the
// binary's.

class UnkType_10b039e0_10d9df90
{
public:
    void Unk_10d9df90(int* Value);
};

class UnkType_10b039e0
{
public:
    int unk_00;
    int unk_04;
};

// Unk_10b039e0
void Unk_10b039e0(UnkType_10b039e0_10d9df90* Target, UnkType_10b039e0* Source)
{
    Target->Unk_10d9df90(&Source->unk_04);
}
