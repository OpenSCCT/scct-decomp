// hk_transmission_component.cpp -- functions at file offsets 0x5a0980 to 0x5a0be0.

// Thiscall method at VA 0x10ea0980: passes its argument to the method at VA 0x10ea43d0, then to the
// method at VA 0x10ea0600, both on the same object. The class and method names are invented.

class UnkType_10ea0980
{
public:
    void Unk_10ea43d0(int Value);
    void Unk_10ea0600(int Value);
    void Unk_10ea0980(int Value);
};

// UnkType_10ea0980::Unk_10ea0980
void UnkType_10ea0980::Unk_10ea0980(int Value)
{
    Unk_10ea43d0(Value);
    Unk_10ea0600(Value);
}

// Free function at VA 0x10ea0be0: when its argument is not null, calls the method at VA 0x10e9a2a0
// on it and clears its first byte. All names are invented.

class UnkType_10e9a2a0
{
public:
    void Unk_10e9a2a0();

    char unk_00;
};

// Unk_10ea0be0
void Unk_10ea0be0(UnkType_10e9a2a0* Object)
{
    if ( Object )
    {
        Object->Unk_10e9a2a0();
        Object->unk_00 = 0;
    }
}
