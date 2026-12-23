// hk_steering_component.cpp -- functions at file offsets 0x5a1320 to 0x5a4500.

// Thiscall method at VA 0x10ea1320: passes its argument to the method at VA 0x10ea4500, then to the
// method at VA 0x10ea1210, both on the same object. The class and method names are invented.

class UnkType_10ea1320
{
public:
    void Unk_10ea4500(int Value);
    void Unk_10ea1210(int Value);
    void Unk_10ea1320(int Value);
};

// UnkType_10ea1320::Unk_10ea1320
void UnkType_10ea1320::Unk_10ea1320(int Value)
{
    Unk_10ea4500(Value);
    Unk_10ea1210(Value);
}

// Free function at VA 0x10ea14d0: when its argument is not null, calls the method at VA 0x10e9a2a0
// on it and clears its first byte. All names are invented.

class UnkType_10e9a2a0
{
public:
    void Unk_10e9a2a0();

    char unk_00;
};

// Unk_10ea14d0
void Unk_10ea14d0(UnkType_10e9a2a0* Object)
{
    if ( Object )
    {
        Object->Unk_10e9a2a0();
        Object->unk_00 = 0;
    }
}

// Thiscall method at VA 0x10ea4500: passes its argument to the method at VA 0x10ea4470 on the same
// object, then clears the member at 0x10. The class and method names are invented.

class UnkType_10ea4500
{
public:
    void Unk_10ea4470(int Value);
    void Unk_10ea4500(int Value);

private:
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

// UnkType_10ea4500::Unk_10ea4500
void UnkType_10ea4500::Unk_10ea4500(int Value)
{
    Unk_10ea4470(Value);
    unk_10 = 0;
}
