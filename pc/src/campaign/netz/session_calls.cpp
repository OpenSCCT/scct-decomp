// session_calls.cpp -- functions at file offsets 0x5c4d0 to 0x5c600.

// Method at VA 0x1095c4d0: passes 0 to the method at VA 0x10d87c80, then passes 0 to the method at
// VA 0x10d8eee0 of the member at 0x04 and calls that member's method at VA 0x10d8edb0. The class,
// member and method names are invented; the offset and the addresses are the binary's.

class UnkType_10d8eee0_05c4d0
{
public:
    void Unk_10d8eee0(const int& Value);
    void Unk_10d8edb0();
};

class UnkType_1095c4d0
{
public:
    void Unk_1095c4d0();
    void Unk_10d87c80(int Value);

private:
    int unk_00;
    UnkType_10d8eee0_05c4d0 unk_04;
};

// UnkType_1095c4d0::Unk_1095c4d0
void UnkType_1095c4d0::Unk_1095c4d0()
{
    Unk_10d87c80(0);
    unk_04.Unk_10d8eee0(0);
    unk_04.Unk_10d8edb0();
}

// Method at VA 0x1095c600: passes the 8-byte value the free function at VA 0x10d90d10 returns to
// the method at VA 0x10df3840. The class and function names are invented; the addresses are the
// binary's.

class UnkType_10d90d10_05c600
{
public:
    UnkType_10d90d10_05c600();

private:
    int unk_00;
    int unk_04;
};

UnkType_10d90d10_05c600 Unk_10d90d10();

class UnkType_1095c600
{
public:
    void Unk_1095c600();
    void Unk_10df3840(UnkType_10d90d10_05c600 Value);
};

// UnkType_1095c600::Unk_1095c600
void UnkType_1095c600::Unk_1095c600()
{
    Unk_10df3840(Unk_10d90d10());
}
