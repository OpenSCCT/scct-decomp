// message_owner.cpp -- functions at file offsets 0x4a2370 to 0x4a23a0.

// File offset 0x4a2370, VA 0x10da2370: it stores at offset 0x38 the result of the method at
// 0x10da8d80, called with this object on the object the function at 0x10da9120 returns. The class,
// function, method and member names are invented; the offset and the bytes are the binary's.

class UnkType_10da2370;

class UnkType_10da2370_Callee
{
public:
    int Unk_10da8d80(UnkType_10da2370* Item);
};

UnkType_10da2370_Callee* Unk_10da9120();

class UnkType_10da2370
{
public:
    unsigned char unk_0[0x38];
    int unk_38;

    void Unk_10da2370();
};

// UnkType_10da2370::Unk_10da2370
void UnkType_10da2370::Unk_10da2370()
{
    unk_38 = Unk_10da9120()->Unk_10da8d80(this);
}

// File offset 0x4a23a0, VA 0x10da23a0: it deletes the object at offset 0x38 through its destructor
// at 0x10d9d610 and the operator delete at 0x10d87b90 and clears the pointer. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10da23a0_Item
{
public:
    int unk_0;

    ~UnkType_10da23a0_Item();
};

class UnkType_10da23a0
{
public:
    unsigned char unk_0[0x38];
    UnkType_10da23a0_Item* unk_38;

    void Unk_10da23a0();
};

// UnkType_10da23a0::Unk_10da23a0
void UnkType_10da23a0::Unk_10da23a0()
{
    delete unk_38;
    unk_38 = 0;
}
