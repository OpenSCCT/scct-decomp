// crypto_calls.cpp -- functions at file offsets 0x5eb610 to 0x5eb7a0.

// Thiscall method at VA 0x10eeb610: returns the result of the method at VA 0x10eebc10 when its
// argument is zero, otherwise that of the method at VA 0x10eebbd0 given the argument. The class and
// method names are invented.

class UnkType_10eeb610
{
public:
    int Unk_10eebc10();
    int Unk_10eebbd0(int Value);
    int Unk_10eeb610(int Value);
};

// UnkType_10eeb610::Unk_10eeb610
int UnkType_10eeb610::Unk_10eeb610(int Value)
{
    if ( !Value )
    {
        return Unk_10eebc10();
    }
    return Unk_10eebbd0(Value);
}

// Thiscall method at VA 0x10eeb6a0: returns the result of the method at VA 0x10eebeb0 when its
// argument is zero, otherwise that of the method at VA 0x10eebe70 given the argument. The class and
// method names are invented.

class UnkType_10eeb6a0
{
public:
    int Unk_10eebeb0();
    int Unk_10eebe70(int Value);
    int Unk_10eeb6a0(int Value);
};

// UnkType_10eeb6a0::Unk_10eeb6a0
int UnkType_10eeb6a0::Unk_10eeb6a0(int Value)
{
    if ( !Value )
    {
        return Unk_10eebeb0();
    }
    return Unk_10eebe70(Value);
}

// Thiscall method at VA 0x10eeb700: returns the result of the method at VA 0x10eec0f0 when its
// argument is zero, otherwise that of the method at VA 0x10eec0b0 given the argument. The class and
// method names are invented.

class UnkType_10eeb700
{
public:
    int Unk_10eec0f0();
    int Unk_10eec0b0(int Value);
    int Unk_10eeb700(int Value);
};

// UnkType_10eeb700::Unk_10eeb700
int UnkType_10eeb700::Unk_10eeb700(int Value)
{
    if ( !Value )
    {
        return Unk_10eec0f0();
    }
    return Unk_10eec0b0(Value);
}

// Stdcall function at VA 0x10eeb7a0: passes its three arguments to the stdcall function at VA
// 0x10eec280 and returns the low byte of its result. All names are invented.

int __stdcall Unk_10eec280(int First, int Second, int Third);

// Unk_10eeb7a0
int __stdcall Unk_10eeb7a0(int First, int Second, int Third)
{
    return Unk_10eec280(First, Second, Third) & 0xff;
}
