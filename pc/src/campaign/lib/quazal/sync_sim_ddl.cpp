// sync_sim_ddl.cpp -- functions at file offsets 0x4f5020 to 0x4f5750.

// Method at VA 0x10df5020: reads the word at 0x00 (method at VA 0x10d9df90) and the sixteen-bit
// value at 0x04 (method at VA 0x10d9dd50) of its second argument from the stream that is its fourth
// argument. It does not use this object. The class, method, member and parameter names are
// invented; the offsets and the addresses are the binary's.

class UnkType_10df5020_Reader
{
public:
    void Unk_10d9dd50(unsigned short* Value);
    void Unk_10d9df90(int* Value);
};

class UnkType_10df5020_Object
{
public:
    int unk_00;
    unsigned short unk_04;
};

class UnkType_10df5020
{
public:
    void Unk_10df5020(int Arg0, UnkType_10df5020_Object* Object, int Arg2,
                 UnkType_10df5020_Reader* Reader, int Arg4);
};

// UnkType_10df5020::Unk_10df5020
void UnkType_10df5020::Unk_10df5020(int Arg0, UnkType_10df5020_Object* Object, int Arg2,
                          UnkType_10df5020_Reader* Reader, int Arg4)
{
    Reader->Unk_10d9df90(&Object->unk_00);
    Reader->Unk_10d9dd50(&Object->unk_04);
}

// Stdcall function at VA 0x10df5140: for the object it is given, calls the method at VA 0x10d9d5c0
// of the object's member at 0x44 when the target is null, then again and returns when the target is
// that member, else passes the target and the last argument to the object's method at VA
// 0x10da0990. The class, function and member names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10df5140_Target
{
public:
    void Unk_10d9d5c0(int Arg);
};

class UnkType_10df5140
{
public:
    void Unk_10da0990(UnkType_10df5140_Target* Target, int Arg);

    unsigned char unk_00[0x44];
    UnkType_10df5140_Target unk_44;
};

// Unk_10df5140
void __stdcall Unk_10df5140(UnkType_10df5140* Object, UnkType_10df5140_Target* Target, int Arg)
{
    if ( Target == 0 )
    {
        Object->unk_44.Unk_10d9d5c0(Arg);
    }
    if ( Target == &Object->unk_44 )
    {
        Object->unk_44.Unk_10d9d5c0(Arg);
        return;
    }
    Object->Unk_10da0990(Target, Arg);
}

// Method at VA 0x10df56b0: when the member at 0x08 of its first argument matches the name
// L"m_uiRNGSeed" or L"m_uiSimulationID" (method at VA 0x10d7d020), formats the word at 0x00 or the
// sixteen-bit value at 0x04 with L"%d" into its second argument (function at VA 0x10d7d200) and
// returns true; otherwise returns false. The class, method and member names are invented; the
// strings and addresses are the binary's.

class UnkType_10df56b0_Name
{
public:
    UnkType_10df56b0_Name(const unsigned short* Text);
    ~UnkType_10df56b0_Name();

    int unk_00;
};

class UnkType_10df56b0_Key
{
public:
    bool Unk_10d7d020(const UnkType_10df56b0_Name& Name);
};

class UnkType_10df56b0_Arg
{
public:
    unsigned char unk_00[0x08];
    UnkType_10df56b0_Key unk_08;
};

int Unk_10d7d200(unsigned short* Out, const unsigned short* Format, ...);

class UnkType_10df56b0
{
public:
    bool Unk_10df56b0(UnkType_10df56b0_Arg* Arg, unsigned short* Out);

    unsigned int unk_00;
    unsigned short unk_04;
};

// UnkType_10df56b0::Unk_10df56b0
bool UnkType_10df56b0::Unk_10df56b0(UnkType_10df56b0_Arg* Arg, unsigned short* Out)
{
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df56b0_Name(L"m_uiRNGSeed")) )
    {
        Unk_10d7d200(Out, L"%d", unk_00);
        return true;
    }
    if ( Arg->unk_08.Unk_10d7d020(UnkType_10df56b0_Name(L"m_uiSimulationID")) )
    {
        Unk_10d7d200(Out, L"%d", unk_04);
        return true;
    }
    return false;
}

// Method at VA 0x10df5750: writes the word at 0x00 (method at VA 0x10d9e850) and the sixteen-bit
// value at 0x04 (method at VA 0x10d9e810) to the stream that is its first argument. The class,
// method, member and parameter names are invented; the offsets and the addresses are the binary's.

class UnkType_10df5750_Writer
{
public:
    void Unk_10d9e810(unsigned short Value);
    void Unk_10d9e850(int Value);
};

class UnkType_10df5750
{
public:
    void Unk_10df5750(UnkType_10df5750_Writer* Writer, int Arg1, int Arg2, int Arg3);

    int unk_00;
    unsigned short unk_04;
};

// UnkType_10df5750::Unk_10df5750
void UnkType_10df5750::Unk_10df5750(UnkType_10df5750_Writer* Writer, int Arg1, int Arg2, int Arg3)
{
    Writer->Unk_10d9e850(unk_00);
    Writer->Unk_10d9e810(unk_04);
}
