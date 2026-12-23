// rmc_context.cpp -- functions at file offsets 0x49be10 to 0x49beb0.

// Destructor at VA 0x10d9be10 of a polymorphic class whose vtable is at VA 0x1113e14c; destroys the
// member at offset 0x10 with the destructor at VA 0x10d8edb0, then runs the base destructor at VA
// 0x10dae3c0. All names are invented.

class UnkType_10dae3c0
{
public:
    virtual ~UnkType_10dae3c0();

private:
    unsigned char unk_04[0xc];
};

class UnkType_10d8edb0
{
public:
    ~UnkType_10d8edb0();

private:
    int unk_00;
};

class UnkType_10d9be10 : public UnkType_10dae3c0
{
public:
    virtual ~UnkType_10d9be10();

private:
    UnkType_10d8edb0 unk_10;
};

// UnkType_10d9be10::~UnkType_10d9be10
UnkType_10d9be10::~UnkType_10d9be10()
{
}

// Thiscall at VA 0x10d9be30: returns the pointer at offset 0 when the boolean method at VA
// 0x10d7dbf0 on the same object returns true, else null. All names are invented.

class UnkType_10d9be30
{
public:
    bool Unk_10d7dbf0();
    void* Unk_10d9be30();

private:
    void* unk_00;
};

// UnkType_10d9be30::Unk_10d9be30
void* UnkType_10d9be30::Unk_10d9be30()
{
    if (!Unk_10d7dbf0()) {
        return 0;
    }
    return unk_00;
}

// Thiscall at VA 0x10d9beb0: returns the pointer at offset 0 of the member at offset 0x10 when the
// boolean method at VA 0x10d7dbf0 of that member returns true, else null. All names are invented.

struct UnkType_10d7dbf0
{
    bool Unk_10d7dbf0();

    void* unk_00;
};

class UnkType_10d9beb0
{
public:
    void* Unk_10d9beb0();

private:
    unsigned char unk_00[0x10];
    UnkType_10d7dbf0 unk_10;
};

// UnkType_10d9beb0::Unk_10d9beb0
void* UnkType_10d9beb0::Unk_10d9beb0()
{
    if (!unk_10.Unk_10d7dbf0()) {
        return 0;
    }
    return unk_10.unk_00;
}
