// clients.cpp -- functions at file offsets 0x5ff9a0 to 0x601440.

// Thiscall method at VA 0x10eff9a0: passes its argument to the method at VA 0x10f146c0 on the
// object at 0x150 and returns true. The class and method names are invented.

class UnkType_10f146c0
{
public:
    void Unk_10f146c0(int Value);
};

class UnkType_10eff9a0
{
public:
    bool Unk_10eff9a0(int Value);

private:
    int unk_00[84];
    UnkType_10f146c0* unk_150;
};

// UnkType_10eff9a0::Unk_10eff9a0
bool UnkType_10eff9a0::Unk_10eff9a0(int Value)
{
    unk_150->Unk_10f146c0(Value);
    return true;
}

// Thiscall method at VA 0x10effce0: returns false when the byte at 0x148 is clear; otherwise calls
// the method at VA 0x10f14750 on the object at 0x150 and returns true. The class and method names
// are invented.

class UnkType_10effce0_150
{
public:
    bool Unk_10f14750();
};

class UnkType_10effce0
{
public:
    bool Unk_10effce0();

private:
    int unk_00[82];
    unsigned char unk_148;
    unsigned char unk_149;
    unsigned char unk_14a;
    unsigned char unk_14b;
    int unk_14c;
    UnkType_10effce0_150* unk_150;
};

// UnkType_10effce0::Unk_10effce0
bool UnkType_10effce0::Unk_10effce0()
{
    if ( !unk_148 )
    {
        return false;
    }
    unk_150->Unk_10f14750();
    return true;
}

// Thiscall method at VA 0x10efff20: passes its argument to the method at VA 0x10f115c0 on the
// object at 0x154 and returns true. The class and method names are invented.

class UnkType_10f115c0
{
public:
    void Unk_10f115c0(int Value);
};

class UnkType_10efff20
{
public:
    bool Unk_10efff20(int Value);

private:
    int unk_00[85];
    UnkType_10f115c0* unk_154;
};

// UnkType_10efff20::Unk_10efff20
bool UnkType_10efff20::Unk_10efff20(int Value)
{
    unk_154->Unk_10f115c0(Value);
    return true;
}

// Thiscall method at VA 0x10f00410: passes its argument to the method at VA 0x10f0bf90 on the
// object at 0x158 and returns true. The class and method names are invented.

class UnkType_10f0bf90
{
public:
    void Unk_10f0bf90(int Value);
};

class UnkType_10f00410
{
public:
    bool Unk_10f00410(int Value);

private:
    int unk_00[86];
    UnkType_10f0bf90* unk_158;
};

// UnkType_10f00410::Unk_10f00410
bool UnkType_10f00410::Unk_10f00410(int Value)
{
    unk_158->Unk_10f0bf90(Value);
    return true;
}

// Thiscall method at VA 0x10f01440: passes its argument to the method at VA 0x10f1a5d0 on the
// object at 0x15c and returns true. The class and method names are invented.

class UnkType_10f1a5d0
{
public:
    void Unk_10f1a5d0(int Value);
};

class UnkType_10f01440
{
public:
    bool Unk_10f01440(int Value);

private:
    int unk_00[87];
    UnkType_10f1a5d0* unk_15c;
};

// UnkType_10f01440::Unk_10f01440
bool UnkType_10f01440::Unk_10f01440(int Value)
{
    unk_15c->Unk_10f1a5d0(Value);
    return true;
}
