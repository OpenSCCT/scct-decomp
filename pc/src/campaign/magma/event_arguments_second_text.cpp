// event_arguments_second_text.cpp -- constructor at VA 0x10d3a440 of a polymorphic class whose
// vtable is at VA 0x1113a9d4; constructs the member at offset 4 with the constructor at VA
// 0x10d282a0. All names are invented.

class UnkType_10d282a0
{
public:
    UnkType_10d282a0();

private:
    int unk_00;
};

class UnkType_10d3a440
{
public:
    UnkType_10d3a440();
    virtual void VirtualSlot0();

private:
    UnkType_10d282a0 unk_04;
};

// UnkType_10d3a440::UnkType_10d3a440
UnkType_10d3a440::UnkType_10d3a440()
{
}
