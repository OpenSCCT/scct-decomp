// hk_generic_constraint.cpp -- functions at file offsets 0x71a690 to 0x71a6b0.

// File offset 0x71a690, VA 0x1101a690: it passes its argument to the method at VA 0x10e6d010 of the
// member at 0x0 and then to the method at VA 0x1101e510 of the member at 0x20. The class, method
// and member names are invented; the offsets and the addresses are the binary's.

class UnkType_10e6d010
{
public:
    void Unk_10e6d010(void* Arg);

    unsigned char unk_0[0x20];
};

class UnkType_1101e510
{
public:
    void Unk_1101e510(void* Arg);
};

class UnkType_1101a690
{
public:
    void Unk_1101a690(void* Arg);

    UnkType_10e6d010 unk_0;
    UnkType_1101e510 unk_20;
};

// UnkType_1101a690::Unk_1101a690
void UnkType_1101a690::Unk_1101a690(void* Arg)
{
    unk_0.Unk_10e6d010(Arg);
    unk_20.Unk_1101e510(Arg);
}

// File offset 0x71a6b0, VA 0x1101a6b0: it passes its argument to the method at VA 0x10e6d000 of the
// member at 0x0 and then to the method at VA 0x1101e7d0 of the member at 0x20. The class, method
// and member names are invented; the offsets and the addresses are the binary's.

class UnkType_10e6d000
{
public:
    void Unk_10e6d000(void* Arg);

    unsigned char unk_0[0x20];
};

class UnkType_1101e7d0
{
public:
    void Unk_1101e7d0(void* Arg);
};

class UnkType_1101a6b0
{
public:
    void Unk_1101a6b0(void* Arg);

    UnkType_10e6d000 unk_0;
    UnkType_1101e7d0 unk_20;
};

// UnkType_1101a6b0::Unk_1101a6b0
void UnkType_1101a6b0::Unk_1101a6b0(void* Arg)
{
    unk_0.Unk_10e6d000(Arg);
    unk_20.Unk_1101e7d0(Arg);
}
