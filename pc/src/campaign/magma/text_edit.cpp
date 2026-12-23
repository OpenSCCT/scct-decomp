// text_edit.cpp -- functions at file offsets 0x462240 to 0x462280.

// Constructor at VA 0x10d62240 of a polymorphic class whose vtable is at VA 0x1113b6f8; runs the
// base constructor at VA 0x10d5af50, clears the dword at offset 0x50 and sets the byte at offset
// 0x54. All names are invented.

class UnkType_10d5af50
{
public:
    UnkType_10d5af50();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x4c];
};

class UnkType_10d62240 : public UnkType_10d5af50
{
public:
    UnkType_10d62240();
    virtual void VirtualSlot0();

private:
    int unk_50;
    bool unk_54;
};

// UnkType_10d62240::UnkType_10d62240
UnkType_10d62240::UnkType_10d62240()
{
    unk_50 = 0;
    unk_54 = true;
}

// Thiscall at VA 0x10d62280: when the pointer at offset 0x1c is set, calls its method at VA
// 0x10d308c0 with the dword at offset 0x50 and 0, then calls the method at VA 0x10d5a5f0. All names
// are invented.

class UnkType_10d308c0
{
public:
    void Unk_10d308c0(int Value, int Flags);
};

class UnkType_10d62280
{
public:
    void Unk_10d5a5f0();
    void Unk_10d62280();

private:
    unsigned char unk_00[0x1c];
    UnkType_10d308c0* unk_1c;
    unsigned char unk_20[0x30];
    int unk_50;
};

// UnkType_10d62280::Unk_10d62280
void UnkType_10d62280::Unk_10d62280()
{
    if (unk_1c) {
        unk_1c->Unk_10d308c0(unk_50, 0);
    }
    Unk_10d5a5f0();
}
