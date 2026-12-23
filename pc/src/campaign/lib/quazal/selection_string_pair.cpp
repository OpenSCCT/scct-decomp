// selection_string_pair.cpp -- functions at file offsets 0x4d53a0 to 0x4d53c0.

// File offset 0x4d53a0, VA 0x10dd53a0: the constructor builds the members at offsets 0 and 4 with
// the constructor at 0x10d7ce90. The class and member names are invented; the offset and the bytes
// are the binary's.

class UnkType_10d7ce90
{
public:
    int unk_0;

    UnkType_10d7ce90();
};

class UnkType_10dd53a0
{
public:
    UnkType_10d7ce90 unk_0;
    UnkType_10d7ce90 unk_4;

    UnkType_10dd53a0();
};

// UnkType_10dd53a0::UnkType_10dd53a0
UnkType_10dd53a0::UnkType_10dd53a0()
{
}

// Destructor at VA 0x10dd53c0 of a class with two members at 0 and 0x04, each destroyed by the
// destructor at VA 0x10d7cf40. All names are invented.

class UnkType_10d7cf40
{
public:
    ~UnkType_10d7cf40();

private:
    int unk_00;
};

class UnkType_10dd53c0
{
public:
    ~UnkType_10dd53c0();

private:
    UnkType_10d7cf40 unk_00;
    UnkType_10d7cf40 unk_04;
};

// UnkType_10dd53c0::~UnkType_10dd53c0
UnkType_10dd53c0::~UnkType_10dd53c0()
{
}
