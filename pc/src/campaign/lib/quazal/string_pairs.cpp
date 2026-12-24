// string_pairs.cpp -- functions at file offsets 0x47d5b0 to 0x47d600.

#include "root_object_partial.h"

// Constructor at VA 0x10d7d5b0: runs the empty base constructor at VA 0x10d9d560, then constructs
// the members at offsets 0 and 4 with the constructor at VA 0x10d7ce90. All names are invented.

class UnkType_10d7ce90
{
public:
    UnkType_10d7ce90();

private:
    int unk_00;
};

class UnkType_10d7d5b0 : public UnkType_10d9d560
{
public:
    UnkType_10d7d5b0();

private:
    UnkType_10d7ce90 unk_00;
    UnkType_10d7ce90 unk_04;
};

// UnkType_10d7d5b0::UnkType_10d7d5b0
UnkType_10d7d5b0::UnkType_10d7d5b0()
{
}

// Destructor at VA 0x10d7d600: destroys the members at offsets 4 and 0 with the destructor at VA
// 0x10d7cf40, then runs the empty base destructor at VA 0x10d9d570. All names are invented.

class UnkType_10d9d570
{
public:
    ~UnkType_10d9d570();
};

class UnkType_10d7cf40
{
public:
    ~UnkType_10d7cf40();

private:
    int unk_00;
};

class UnkType_10d7d600 : public UnkType_10d9d570
{
public:
    ~UnkType_10d7d600();

private:
    UnkType_10d7cf40 unk_00;
    UnkType_10d7cf40 unk_04;
};

// UnkType_10d7d600::~UnkType_10d7d600
UnkType_10d7d600::~UnkType_10d7d600()
{
}
