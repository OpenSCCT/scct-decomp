// station_ddl.cpp -- functions at file offsets 0x48f580 to 0x48f880.

#include "quazal_globals.h"

// Thiscall method at VA 0x10d8f580. For each of its parts at 0x44, 0x68, 0x78 and 0x80 in turn:
// with no target it passes the value to the part's method at 0x10d9d5c0, and when the target is
// that part it passes the value to the target and returns. A target that is none of them goes to
// its own method at 0x10da0990 with the value. The class, method and parameter names are invented.

class UnkType_10d8f580_Part
{
public:
    void Unk_10d9d5c0(int Value);
};

class UnkType_10d8f580_Part44 : public UnkType_10d8f580_Part
{
    unsigned char unk_0[0x24];
};

class UnkType_10d8f580_Part68 : public UnkType_10d8f580_Part
{
    unsigned char unk_0[0x10];
};

class UnkType_10d8f580_Part78 : public UnkType_10d8f580_Part
{
    unsigned char unk_0[0x8];
};

class UnkType_10d8f580
{
public:
    void Unk_10d8f580(UnkType_10d8f580_Part* Target, int Value);
    void Unk_10da0990(UnkType_10d8f580_Part* Target, int Value);

private:
    unsigned char unk_0[0x44];
    UnkType_10d8f580_Part44 unk_44;
    UnkType_10d8f580_Part68 unk_68;
    UnkType_10d8f580_Part78 unk_78;
    UnkType_10d8f580_Part unk_80;
};

// UnkType_10d8f580::Unk_10d8f580
void UnkType_10d8f580::Unk_10d8f580(UnkType_10d8f580_Part* Target, int Value)
{
    if ( Target == 0 )
    {
        unk_44.Unk_10d9d5c0(Value);
    }
    if ( Target == &unk_44 )
    {
        unk_44.Unk_10d9d5c0(Value);
        return;
    }
    if ( Target == 0 )
    {
        unk_68.Unk_10d9d5c0(Value);
    }
    if ( Target == &unk_68 )
    {
        unk_68.Unk_10d9d5c0(Value);
        return;
    }
    if ( Target == 0 )
    {
        unk_78.Unk_10d9d5c0(Value);
    }
    if ( Target == &unk_78 )
    {
        unk_78.Unk_10d9d5c0(Value);
        return;
    }
    if ( Target == 0 )
    {
        unk_80.Unk_10d9d5c0(Value);
    }
    if ( Target == &unk_80 )
    {
        unk_80.Unk_10d9d5c0(Value);
        return;
    }
    Unk_10da0990(Target, Value);
}

// Thiscall method at VA 0x10d8f670. It passes the given stream and the addresses of the words at
// 0x00-0x10 to the function at 0x10da4570, then the addresses of the words at 0x14-0x20 to the
// stream's method at 0x10d9df90. The class, method and parameter names are invented.

class UnkType_10d8f670_Stream
{
public:
    void Unk_10d9df90(int* Value);
};

void Unk_10da4570(UnkType_10d8f670_Stream* Stream, int* Value);

class UnkType_10d8f670
{
public:
    void Unk_10d8f670(UnkType_10d8f670_Stream* Stream);

private:
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
};

// UnkType_10d8f670::Unk_10d8f670
void UnkType_10d8f670::Unk_10d8f670(UnkType_10d8f670_Stream* Stream)
{
    Unk_10da4570(Stream, &unk_0);
    Unk_10da4570(Stream, &unk_4);
    Unk_10da4570(Stream, &unk_8);
    Unk_10da4570(Stream, &unk_c);
    Unk_10da4570(Stream, &unk_10);
    Stream->Unk_10d9df90(&unk_14);
    Stream->Unk_10d9df90(&unk_18);
    Stream->Unk_10d9df90(&unk_1c);
    Stream->Unk_10d9df90(&unk_20);
}

// Constructor at VA 0x10d8f880. After the base constructor at 0x10da2720 it constructs its parts at
// 0x44 (0x10daafa0), 0x68 (an empty base at 0x10d9d560 and two words at 0x10d7ce90), 0x78
// (0x10da7450) and 0x80 (0x10dab3e0), then sets its key at 0x2c from the global at 0x1131a698
// (0x10d9d3c0). The class and member names are invented.

class UnkType_10d8f880_Base
{
public:
    UnkType_10d8f880_Base();
    virtual ~UnkType_10d8f880_Base();

private:
    unsigned char unk_4[0x28];
};

struct UnkType_10d8f880_Key
{
    void Unk_10d9d3c0(int Value);

    int unk_0;
};

class UnkType_10d8f880_Part44
{
public:
    UnkType_10d8f880_Part44();

private:
    unsigned char unk_0[0x24];
};

class UnkType_10d8f880_PartBase
{
public:
    UnkType_10d8f880_PartBase();
};

class UnkType_10d8f880_Word
{
public:
    UnkType_10d8f880_Word();

private:
    int unk_0;
};

class UnkType_10d8f880_Part68 : public UnkType_10d8f880_PartBase
{
private:
    UnkType_10d8f880_Word unk_0;
    UnkType_10d8f880_Word unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_10d8f880_Part78
{
public:
    UnkType_10d8f880_Part78();

private:
    unsigned char unk_0[0x8];
};

class UnkType_10d8f880_Part80
{
public:
    UnkType_10d8f880_Part80();

private:
    int unk_0;
};

class UnkType_10d8f880 : public UnkType_10d8f880_Base
{
public:
    UnkType_10d8f880();

private:
    UnkType_10d8f880_Key unk_2c;
    unsigned char unk_30[0x14];
    UnkType_10d8f880_Part44 unk_44;
    UnkType_10d8f880_Part68 unk_68;
    UnkType_10d8f880_Part78 unk_78;
    UnkType_10d8f880_Part80 unk_80;
};

// UnkType_10d8f880::UnkType_10d8f880
UnkType_10d8f880::UnkType_10d8f880()
{
    unk_2c.Unk_10d9d3c0(GUnk_1131a698);
}
