// humanik_bridge.cpp -- functions at file offsets 0x211430 to 0x211d60.

// A member function at VA 0x10b11430 that passes the int at 0x00 and the address of the function at
// VA 0x10ad0c00 to the free function at VA 0x10eaab80, then clears the int. The class, method and
// member names are invented; the offsets and addresses are the binary's.

void Unk_10ad0c00();

void Unk_10eaab80(int Value, void (*Callback)());

class UnkType_10b11430
{
public:
    void Unk_10b11430();

private:
    int unk_00;
};

// UnkType_10b11430::Unk_10b11430
void UnkType_10b11430::Unk_10b11430()
{
    Unk_10eaab80(unk_00, Unk_10ad0c00);
    unk_00 = 0;
}

// A member function at VA 0x10b11740 that calls the free function at VA 0x10ea8b44 with its first
// argument, the result of the member at VA 0x10b11450 given its second argument, and its third
// argument. The class, method and parameter names are invented; the addresses are the binary's.

int Unk_10ea8b44(int First, int Second, int Third);

class UnkType_10b11740
{
public:
    int Unk_10b11450(int Value);
    void Unk_10b11740(int First, int Second, int Third);
};

// UnkType_10b11740::Unk_10b11740
void UnkType_10b11740::Unk_10b11740(int First, int Second, int Third)
{
    Unk_10ea8b44(First, Unk_10b11450(Second), Third);
}

// A member function at VA 0x10b11780 that calls the free function at VA 0x10ea9884 with the int at
// 0x24 of the object its argument points to, the int at 0x00 of this, and the int at 0x20 of the
// argument's object. The class, method and member names are invented; the offsets and addresses are
// the binary's.

void Unk_10ea9884(int First, int Second, int Third);

class UnkType_10b11780_Item
{
public:
    unsigned char unk_00[0x20];
    int unk_20;
    int unk_24;
};

class UnkType_10b11780
{
public:
    void Unk_10b11780(UnkType_10b11780_Item* Item);

private:
    int unk_00;
};

// UnkType_10b11780::Unk_10b11780
void UnkType_10b11780::Unk_10b11780(UnkType_10b11780_Item* Item)
{
    Unk_10ea9884(Item->unk_24, unk_00, Item->unk_20);
}

// A member function at VA 0x10b11d60 that stores in the int at 0x00 the result of the free function
// at VA 0x10eaad24, given the address of the function at VA 0x10ad0be0, and passes it to the member
// at VA 0x10b11700. The class, method and member names are invented; the offsets and addresses are
// the binary's.

void Unk_10ad0be0();

int Unk_10eaad24(void (*Callback)());

class UnkType_10b11d60
{
public:
    void Unk_10b11700(int Value);
    void Unk_10b11d60();

private:
    int unk_00;
};

// UnkType_10b11d60::Unk_10b11d60
void UnkType_10b11d60::Unk_10b11d60()
{
    unk_00 = Unk_10eaad24(Unk_10ad0be0);
    Unk_10b11700(unk_00);
}
