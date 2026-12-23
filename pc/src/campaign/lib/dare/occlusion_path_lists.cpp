// occlusion_path_lists.cpp -- functions at file offsets 0x472620 to 0x478650.

// Destructor at VA 0x10d72620 of a class with two 12-byte members, each destroyed by the destructor
// at VA 0x10d6fff0. All names are invented.

class UnkType_10d6fff0
{
public:
    ~UnkType_10d6fff0();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10d72620
{
public:
    ~UnkType_10d72620();

private:
    UnkType_10d6fff0 unk_00;
    UnkType_10d6fff0 unk_0c;
};

// UnkType_10d72620::~UnkType_10d72620
UnkType_10d72620::~UnkType_10d72620()
{
}

// Destructor at VA 0x10d78650 of a class with two 12-byte members, each destroyed by the destructor
// at VA 0x10d77700. All names are invented.

class UnkType_10d77700
{
public:
    ~UnkType_10d77700();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10d78650
{
public:
    ~UnkType_10d78650();

private:
    UnkType_10d77700 unk_00;
    UnkType_10d77700 unk_0c;
};

// UnkType_10d78650::~UnkType_10d78650
UnkType_10d78650::~UnkType_10d78650()
{
}
