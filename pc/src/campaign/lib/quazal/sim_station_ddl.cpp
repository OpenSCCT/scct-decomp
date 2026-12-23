// sim_station_ddl.cpp -- functions at file offsets 0x4f5c60 to 0x4f6070.

// Method at VA 0x10df5c60: passes its argument to the method at VA 0x10df9080 of its member at
// 0x844 and to the method at VA 0x10dfa760 of its member at 0x48, and returns true when both return
// true. The class, method and parameter names are invented; the offsets and the addresses are the
// binary's.

class UnkType_10df5c60;
class UnkType_10df5c60_Stream;

class UnkType_10df5c60_Part48
{
public:
    bool Unk_10dfa760(int Arg);
};

class UnkType_10df5c60_Part844
{
public:
    bool Unk_10df9080(int Arg);
};

class UnkType_10df5c60
{
public:
    bool Unk_10df5c60(int Arg);

    unsigned char unk_00[0x48];
    UnkType_10df5c60_Part48 unk_48;
    unsigned char unk_49[0x844 - 0x49];
    UnkType_10df5c60_Part844 unk_844;
};

// UnkType_10df5c60::Unk_10df5c60
bool UnkType_10df5c60::Unk_10df5c60(int Arg)
{
    bool Result = true;
    Result &= unk_844.Unk_10df9080(Arg);
    Result &= unk_48.Unk_10dfa760(Arg);
    return Result;
}

// Method at VA 0x10df5c90: passes itself to the method at VA 0x10df8a20 of its member at 0x844 and
// then to the method at VA 0x10df9c10 of its member at 0x48. The class, method and parameter names
// are invented; the offsets and the addresses are the binary's.

class UnkType_10df5c90;
class UnkType_10df5c90_Stream;

class UnkType_10df5c90_Part48
{
public:
    void Unk_10df9c10(UnkType_10df5c90* Owner);
};

class UnkType_10df5c90_Part844
{
public:
    void Unk_10df8a20(UnkType_10df5c90* Owner);
};

class UnkType_10df5c90
{
public:
    void Unk_10df5c90();

    unsigned char unk_00[0x48];
    UnkType_10df5c90_Part48 unk_48;
    unsigned char unk_49[0x844 - 0x49];
    UnkType_10df5c90_Part844 unk_844;
};

// UnkType_10df5c90::Unk_10df5c90
void UnkType_10df5c90::Unk_10df5c90()
{
    unk_844.Unk_10df8a20(this);
    unk_48.Unk_10df9c10(this);
}

// Method at VA 0x10df5cb0: for each index from its second argument to its third, writes to the
// stream that is its first argument the result of the method at VA 0x10dfa380 for the index and the
// marker 0xdeadbeef (method at VA 0x10d9e850), then passes the stream and the index to the method
// at VA 0x10dfa400. The class, method and parameter names are invented; the marker and the
// addresses are the binary's.

class UnkType_10df5cb0_Writer
{
public:
    void Unk_10d9e850(int Value);
};

class UnkType_10df5cb0
{
public:
    void Unk_10df5cb0(UnkType_10df5cb0_Writer* Writer, unsigned int First, unsigned int Last);
    int Unk_10dfa380(unsigned int Index);
    void Unk_10dfa400(UnkType_10df5cb0_Writer* Writer, unsigned int Index);
};

// UnkType_10df5cb0::Unk_10df5cb0
void UnkType_10df5cb0::Unk_10df5cb0(UnkType_10df5cb0_Writer* Writer,
                                    unsigned int First, unsigned int Last)
{
    for ( unsigned int i = First; i <= Last; i++ )
    {
        Writer->Unk_10d9e850(Unk_10dfa380(i));
        Writer->Unk_10d9e850(0xdeadbeef);
        Unk_10dfa400(Writer, i);
    }
}

// Method at VA 0x10df5d00: for each index from its second argument to its third, reads a value and
// a marker from the stream that is its first argument (method at VA 0x10d9df90), then passes the
// stream, the value and the index to the method at VA 0x10dfa5e0. The class, method and parameter
// names are invented; the addresses are the binary's.

class UnkType_10df5d00_Reader
{
public:
    void Unk_10d9df90(int* Value);
};

class UnkType_10df5d00
{
public:
    void Unk_10df5d00(UnkType_10df5d00_Reader* Reader, unsigned int First, unsigned int Last);
    void Unk_10dfa5e0(UnkType_10df5d00_Reader* Reader, int Value, unsigned int Index);
};

// UnkType_10df5d00::Unk_10df5d00
void UnkType_10df5d00::Unk_10df5d00(UnkType_10df5d00_Reader* Reader,
                                    unsigned int First, unsigned int Last)
{
    for ( unsigned int i = First; i <= Last; i++ )
    {
        int Value;
        int Marker;
        Reader->Unk_10d9df90(&Value);
        Reader->Unk_10d9df90(&Marker);
        Unk_10dfa5e0(Reader, Value, i);
    }
}

// Method at VA 0x10df5d60: for each index from its second argument to its third, writes to the
// stream that is its first argument the result of the method at VA 0x10df8f20 for the index and the
// marker 0xdeadbeef (method at VA 0x10d9e850), then passes the stream and the index to the method
// at VA 0x10df8f70. The class, method and parameter names are invented; the marker and the
// addresses are the binary's.

class UnkType_10df5d60_Writer
{
public:
    void Unk_10d9e850(int Value);
};

class UnkType_10df5d60
{
public:
    void Unk_10df5d60(UnkType_10df5d60_Writer* Writer, unsigned int First, unsigned int Last);
    int Unk_10df8f20(unsigned int Index);
    void Unk_10df8f70(UnkType_10df5d60_Writer* Writer, unsigned int Index);
};

// UnkType_10df5d60::Unk_10df5d60
void UnkType_10df5d60::Unk_10df5d60(UnkType_10df5d60_Writer* Writer,
                                    unsigned int First, unsigned int Last)
{
    for ( unsigned int i = First; i <= Last; i++ )
    {
        Writer->Unk_10d9e850(Unk_10df8f20(i));
        Writer->Unk_10d9e850(0xdeadbeef);
        Unk_10df8f70(Writer, i);
    }
}

// Method at VA 0x10df5db0: for each index from its second argument to its third, reads a value and
// a marker from the stream that is its first argument (method at VA 0x10d9df90), then passes the
// stream, the value and the index to the method at VA 0x10df9000. The class, method and parameter
// names are invented; the addresses are the binary's.

class UnkType_10df5db0_Reader
{
public:
    void Unk_10d9df90(int* Value);
};

class UnkType_10df5db0
{
public:
    void Unk_10df5db0(UnkType_10df5db0_Reader* Reader, unsigned int First, unsigned int Last);
    void Unk_10df9000(UnkType_10df5db0_Reader* Reader, int Value, unsigned int Index);
};

// UnkType_10df5db0::Unk_10df5db0
void UnkType_10df5db0::Unk_10df5db0(UnkType_10df5db0_Reader* Reader,
                                    unsigned int First, unsigned int Last)
{
    for ( unsigned int i = First; i <= Last; i++ )
    {
        int Value;
        int Marker;
        Reader->Unk_10d9df90(&Value);
        Reader->Unk_10d9df90(&Marker);
        Unk_10df9000(Reader, Value, i);
    }
}

// Method at VA 0x10df5f50: passes its stream and index range to the method at VA 0x10df5d60 of its
// member at 0x844 and then to the method at VA 0x10df5cb0 of its member at 0x48. The class, method
// and parameter names are invented; the offsets and the addresses are the binary's.

class UnkType_10df5f50;
class UnkType_10df5f50_Stream;

class UnkType_10df5f50_Part48
{
public:
    void Unk_10df5cb0(UnkType_10df5f50_Stream* Stream, unsigned int First, unsigned int Last);
};

class UnkType_10df5f50_Part844
{
public:
    void Unk_10df5d60(UnkType_10df5f50_Stream* Stream, unsigned int First, unsigned int Last);
};

class UnkType_10df5f50
{
public:
    void Unk_10df5f50(UnkType_10df5f50_Stream* Stream, unsigned int First, unsigned int Last);

    unsigned char unk_00[0x48];
    UnkType_10df5f50_Part48 unk_48;
    unsigned char unk_49[0x844 - 0x49];
    UnkType_10df5f50_Part844 unk_844;
};

// UnkType_10df5f50::Unk_10df5f50
void UnkType_10df5f50::Unk_10df5f50(UnkType_10df5f50_Stream* Stream,
                                    unsigned int First, unsigned int Last)
{
    unk_844.Unk_10df5d60(Stream, First, Last);
    unk_48.Unk_10df5cb0(Stream, First, Last);
}

// Method at VA 0x10df5f90: passes its stream and index range to the method at VA 0x10df5db0 of its
// member at 0x844 and then to the method at VA 0x10df5d00 of its member at 0x48. The class, method
// and parameter names are invented; the offsets and the addresses are the binary's.

class UnkType_10df5f90;
class UnkType_10df5f90_Stream;

class UnkType_10df5f90_Part48
{
public:
    void Unk_10df5d00(UnkType_10df5f90_Stream* Stream, unsigned int First, unsigned int Last);
};

class UnkType_10df5f90_Part844
{
public:
    void Unk_10df5db0(UnkType_10df5f90_Stream* Stream, unsigned int First, unsigned int Last);
};

class UnkType_10df5f90
{
public:
    void Unk_10df5f90(UnkType_10df5f90_Stream* Stream, unsigned int First, unsigned int Last);

    unsigned char unk_00[0x48];
    UnkType_10df5f90_Part48 unk_48;
    unsigned char unk_49[0x844 - 0x49];
    UnkType_10df5f90_Part844 unk_844;
};

// UnkType_10df5f90::Unk_10df5f90
void UnkType_10df5f90::Unk_10df5f90(UnkType_10df5f90_Stream* Stream,
                                    unsigned int First, unsigned int Last)
{
    unk_844.Unk_10df5db0(Stream, First, Last);
    unk_48.Unk_10df5d00(Stream, First, Last);
}

// Method at VA 0x10df6000: calls the method at VA 0x10d9df90 on its first argument with the address
// of each of the six 0x154-byte entries at 0x04. The class, method and member names are invented;
// the offsets and the address are the binary's.

class UnkType_10df6000_Entry
{
public:
    int unk_00;
    unsigned char unk_04[0x150];
};

class UnkType_10df6000_Target
{
public:
    void Unk_10d9df90(UnkType_10df6000_Entry* Entry);
};

class UnkType_10df6000
{
public:
    void Unk_10df6000(UnkType_10df6000_Target* Target);

    int unk_00;
    UnkType_10df6000_Entry unk_04[6];
};

// UnkType_10df6000::Unk_10df6000
void UnkType_10df6000::Unk_10df6000(UnkType_10df6000_Target* Target)
{
    Target->Unk_10d9df90(&unk_04[0]);
    Target->Unk_10d9df90(&unk_04[1]);
    Target->Unk_10d9df90(&unk_04[2]);
    Target->Unk_10d9df90(&unk_04[3]);
    Target->Unk_10d9df90(&unk_04[4]);
    Target->Unk_10d9df90(&unk_04[5]);
}

// Method at VA 0x10df6070: reads the sixteen-bit value at 0x04, the word at 0xb0 and the
// sixteen-bit value at 0x204 of its second argument from the stream that is its last argument
// (methods at VA 0x10d9dd50 and 0x10d9df90). It does not use this object. The class, method, member
// and parameter names are invented; the offsets and the addresses are the binary's.

class UnkType_10df6070_Reader
{
public:
    void Unk_10d9dd50(unsigned short* Value);
    void Unk_10d9df90(int* Value);
};

class UnkType_10df6070_Object
{
public:
    unsigned char unk_00[0x04];
    unsigned short unk_04;
    unsigned char unk_06[0xb0 - 0x06];
    int unk_b0;
    unsigned char unk_b4[0x204 - 0xb4];
    unsigned short unk_204;
};

class UnkType_10df6070
{
public:
    void Unk_10df6070(int Arg0, UnkType_10df6070_Object* Object, int Arg2,
                 UnkType_10df6070_Reader* Reader, int Arg4);
};

// UnkType_10df6070::Unk_10df6070
void UnkType_10df6070::Unk_10df6070(int Arg0, UnkType_10df6070_Object* Object, int Arg2,
                          UnkType_10df6070_Reader* Reader, int Arg4)
{
    Reader->Unk_10d9dd50(&Object->unk_04);
    Reader->Unk_10d9df90(&Object->unk_b0);
    Reader->Unk_10d9dd50(&Object->unk_204);
}
