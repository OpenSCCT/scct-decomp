// main_gun.cpp -- virtual function 81 of AEMainGun.

// Method at VA 0x10bf6b40: calls the method at VA 0x10bf8d90; then, when the object at 0x48c is
// set, stores 0.1 at its 0x2b8, the three floats (2, 0.5, 0.5) at its 0x2c0 and clears bit 0 of its
// word at 0x2d0. The class, member and method names are invented; the offsets and the address are
// the binary's.

class UnkType_10bf6b40_Vector
{
public:
    UnkType_10bf6b40_Vector(float First, float Second, float Third)
        : unk_00(First), unk_04(Second), unk_08(Third)
    {
    }

    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_10bf6b40_48c
{
public:
    unsigned char unk_00[0x2b8];
    float unk_2b8;
    unsigned char unk_2bc[0x2c0 - 0x2bc];
    UnkType_10bf6b40_Vector unk_2c0;
    unsigned char unk_2cc[0x2d0 - 0x2cc];
    unsigned int unk_2d0 : 1;
};

class UnkType_10bf6b40
{
public:
    void Unk_10bf6b40();
    void Unk_10bf8d90();

private:
    unsigned char unk_00[0x48c];
    UnkType_10bf6b40_48c* unk_48c;
};

// UnkType_10bf6b40::Unk_10bf6b40
void UnkType_10bf6b40::Unk_10bf6b40()
{
    Unk_10bf8d90();
    if ( unk_48c )
    {
        unk_48c->unk_2b8 = 0.1f;
        unk_48c->unk_2c0 = UnkType_10bf6b40_Vector(2.0f, 0.5f, 0.5f);
        unk_48c->unk_2d0 = 0;
    }
}

// Method at VA 0x10bf6fa0 taking a flag: through the object at 0x554, calls its method at VA
// 0x10990270 with its own three floats at 0x404 when the flag is set, or with a copy of them whose
// first float is raised by 7.3 otherwise. The class, member and method names are invented; the
// offsets and the address are the binary's.

class UnkType_10bf6fa0_Vector
{
public:
    UnkType_10bf6fa0_Vector()
    {
    }

    UnkType_10bf6fa0_Vector(float First, float Second, float Third)
        : unk_00(First), unk_04(Second), unk_08(Third)
    {
    }

    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_10bf6fa0_554
{
public:
    void Unk_10990270(const UnkType_10bf6fa0_Vector& Location);

    unsigned char unk_00[0x404];
    UnkType_10bf6fa0_Vector unk_404;
};

class UnkType_10bf6fa0
{
public:
    void Unk_10bf6fa0(int Flag);

private:
    unsigned char unk_00[0x554];
    UnkType_10bf6fa0_554* unk_554;
};

// UnkType_10bf6fa0::Unk_10bf6fa0
void UnkType_10bf6fa0::Unk_10bf6fa0(int Flag)
{
    if ( Flag )
    {
        unk_554->Unk_10990270(unk_554->unk_404);
    }
    else
    {
        unk_554->Unk_10990270(UnkType_10bf6fa0_Vector(unk_554->unk_404.unk_00 + 7.3f,
                                                      unk_554->unk_404.unk_04,
                                                      unk_554->unk_404.unk_08));
    }
}

// Method at VA 0x10bf7070 taking two pointers to words: passes them to the method at VA 0x10bf80a0;
// then, through the object at 0x554, calls its method at VA 0x10990270 with its own three floats at
// 0x404 when the first word is 1 and the second is zero, or with a copy of them whose first float
// is raised by 7.3 when the first word is 2 and the second is nonzero. The class, member and method
// names are invented; the offsets and the addresses are the binary's.

class UnkType_10bf7070_Vector
{
public:
    UnkType_10bf7070_Vector()
    {
    }

    UnkType_10bf7070_Vector(float First, float Second, float Third)
        : unk_00(First), unk_04(Second), unk_08(Third)
    {
    }

    float unk_00;
    float unk_04;
    float unk_08;
};

class UnkType_10bf7070_554
{
public:
    void Unk_10990270(const UnkType_10bf7070_Vector& Location);

    unsigned char unk_00[0x404];
    UnkType_10bf7070_Vector unk_404;
};

class UnkType_10bf7070
{
public:
    void Unk_10bf7070(int* Kind, int* Value);
    void Unk_10bf80a0(int* Kind, int* Value);

private:
    unsigned char unk_00[0x554];
    UnkType_10bf7070_554* unk_554;
};

// UnkType_10bf7070::Unk_10bf7070
void UnkType_10bf7070::Unk_10bf7070(int* Kind, int* Value)
{
    Unk_10bf80a0(Kind, Value);
    switch ( *Kind )
    {
    case 1:
        if ( !*Value )
        {
            unk_554->Unk_10990270(unk_554->unk_404);
        }
        break;
    case 2:
        if ( *Value )
        {
            unk_554->Unk_10990270(UnkType_10bf7070_Vector(unk_554->unk_404.unk_00 + 7.3f,
                                                          unk_554->unk_404.unk_04,
                                                          unk_554->unk_404.unk_08));
        }
        break;
    }
}
