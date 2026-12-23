// state_datasets.cpp -- functions at file offsets 0x4c1ae0 to 0x4f9390.

// File offset 0x4c1ae0, VA 0x10dc1ae0: it passes the unsigned short at offset 0 of the object to
// the method at 0x10d9e810 of Target; the other three arguments are unused. The class, method and
// parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10d9e810
{
public:
    void Unk_10d9e810(unsigned short Value);
};

class UnkType_10dc1ae0
{
public:
    unsigned short unk_0;

    void Unk_10dc1ae0(UnkType_10d9e810* Target, int Unused1, int Unused2, int Unused3);
};

// UnkType_10dc1ae0::Unk_10dc1ae0
void UnkType_10dc1ae0::Unk_10dc1ae0(UnkType_10d9e810* Target, int Unused1, int Unused2,
                                    int Unused3)
{
    Target->Unk_10d9e810(unk_0);
}

// File offset 0x4c1be0, VA 0x10dc1be0: it passes the ints at offsets 0 and 4 to the method at
// 0x10d9e850 of Target; the other three arguments are unused. The class, method and parameter names
// are invented; the offset and the bytes are the binary's.

class UnkType_10dc1be0_Target
{
public:
    void Unk_10d9e850(int Value);
};

class UnkType_10dc1be0
{
public:
    int unk_0;
    int unk_4;

    void Unk_10dc1be0(UnkType_10dc1be0_Target* Target, int Unused1, int Unused2, int Unused3);
};

// UnkType_10dc1be0::Unk_10dc1be0
void UnkType_10dc1be0::Unk_10dc1be0(UnkType_10dc1be0_Target* Target, int Unused1, int Unused2,
                                    int Unused3)
{
    Target->Unk_10d9e850(unk_0);
    Target->Unk_10d9e850(unk_4);
}

// File offset 0x4daa90, VA 0x10ddaa90: it passes the byte at offset 0 of the object to the method
// at 0x10d9e7a0 of Target; the other three arguments are unused. The class, method and parameter
// names are invented; the offset and the bytes are the binary's.

class UnkType_10d9e7a0
{
public:
    void Unk_10d9e7a0(unsigned char Value);
};

class UnkType_10ddaa90
{
public:
    unsigned char unk_0;

    void Unk_10ddaa90(UnkType_10d9e7a0* Target, int Unused1, int Unused2, int Unused3);
};

// UnkType_10ddaa90::Unk_10ddaa90
void UnkType_10ddaa90::Unk_10ddaa90(UnkType_10d9e7a0* Target, int Unused1, int Unused2,
                                    int Unused3)
{
    Target->Unk_10d9e7a0(unk_0);
}

// Method at VA 0x10df9390: when the member at 0x08 of its first argument matches the name
// L"m_uiSimulationID" (method at VA 0x10d7d020), formats the word at 0x00 with L"%d" into its
// second argument (function at VA 0x10d7d200) and returns true; otherwise returns false. The class,
// method and member names are invented; the strings and addresses are the binary's.

class UnkType_10df9390_Name
{
public:
    UnkType_10df9390_Name(const unsigned short* Text);
    ~UnkType_10df9390_Name();

    int unk_00;
};

class UnkType_10df9390_Key
{
public:
    bool Unk_10d7d020(const UnkType_10df9390_Name& Name);
};

class UnkType_10df9390_Arg
{
public:
    unsigned char unk_00[0x08];
    UnkType_10df9390_Key unk_08;
};

int Unk_10d7d200(unsigned short* Out, const unsigned short* Format, ...);

class UnkType_10df9390
{
public:
    bool Unk_10df9390(UnkType_10df9390_Arg* Arg, unsigned short* Out);

    unsigned short unk_00;
};

// UnkType_10df9390::Unk_10df9390
bool UnkType_10df9390::Unk_10df9390(UnkType_10df9390_Arg* Arg, unsigned short* Out)
{
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df9390_Name(L"m_uiSimulationID")) )
    {
        Unk_10d7d200(Out, L"%d", unk_00);
        return true;
    }
    return false;
}
