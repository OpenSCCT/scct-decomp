// friends_messages.cpp -- functions at file offsets 0x23a920 to 0x23c990.

#include "../core/allocator_global.h"

// A member function at VA 0x10b3a920 that returns whether the member at VA 0x10b3a7a0, given the
// same argument, returns zero or more. The class, method and parameter names are invented; the
// addresses are the binary's.

class UnkType_10b3a920
{
public:
    int Unk_10b3a7a0(int Value);
    bool Unk_10b3a920(int Value);
};

// UnkType_10b3a920::Unk_10b3a920
bool UnkType_10b3a920::Unk_10b3a920(int Value)
{
    return Unk_10b3a7a0(Value) >= 0;
}

// Destructor of the class at VA 0x10b3ab00, which destroys two 12-byte members at 0x00 and 0x10
// with the destructor at VA 0x1090ba70. The class names are invented; the offsets and the member
// destructor's address are the binary's.

class UnkType_1090ba70
{
public:
    ~UnkType_1090ba70();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b3ab00
{
public:
    ~UnkType_10b3ab00();

private:
    UnkType_1090ba70 unk_00;
    int unk_0c;
    UnkType_1090ba70 unk_10;
};

// UnkType_10b3ab00::~UnkType_10b3ab00
UnkType_10b3ab00::~UnkType_10b3ab00()
{
}

// Destructor of the class at VA 0x10b3ab20, which destroys two 12-byte members at 0x00 and 0x10
// with the destructor at VA 0x1090ba70. The class names are invented; the offsets and the member
// destructor's address are the binary's.

class UnkType_10b3ab20
{
public:
    ~UnkType_10b3ab20();

private:
    UnkType_1090ba70 unk_00;
    int unk_0c;
    UnkType_1090ba70 unk_10;
};

// UnkType_10b3ab20::~UnkType_10b3ab20
UnkType_10b3ab20::~UnkType_10b3ab20()
{
}

// A member function at VA 0x10b3c5c0 taking a flag: when it is set it passes this and the functions
// at VA 0x10b3c3b0, 0x10b3bbc0, 0x10b3bf90, 0x10b3c0a0 and 0x10b3c1b0 to the free functions at VA
// 0x10aa4740, 0x10aa4760, 0x10aa47c0, 0x10aa47e0 and 0x10aa4800 in turn; otherwise it passes 0 and
// 0 to each of them. guess: installs or removes callbacks. The class, function, method and
// parameter names are invented; the addresses are the binary's.

void Unk_10b3c3b0();

void Unk_10b3bbc0();

void Unk_10b3bf90();

void Unk_10b3c0a0();

void Unk_10b3c1b0();

void Unk_10aa4740(void* Owner, void (*Callback)());

void Unk_10aa4760(void* Owner, void (*Callback)());

void Unk_10aa47c0(void* Owner, void (*Callback)());

void Unk_10aa47e0(void* Owner, void (*Callback)());

void Unk_10aa4800(void* Owner, void (*Callback)());

class UnkType_10b3c5c0
{
public:
    void Unk_10b3c5c0(bool Enable);
};

// UnkType_10b3c5c0::Unk_10b3c5c0
void UnkType_10b3c5c0::Unk_10b3c5c0(bool Enable)
{
    if ( Enable )
    {
        Unk_10aa4740(this, Unk_10b3c3b0);
        Unk_10aa4760(this, Unk_10b3bbc0);
        Unk_10aa47c0(this, Unk_10b3bf90);
        Unk_10aa47e0(this, Unk_10b3c0a0);
        Unk_10aa4800(this, Unk_10b3c1b0);
    }
    else
    {
        Unk_10aa4740(0, 0);
        Unk_10aa4760(0, 0);
        Unk_10aa47c0(0, 0);
        Unk_10aa47e0(0, 0);
        Unk_10aa4800(0, 0);
    }
}

// A member function at VA 0x10b3c990 that calls the member at VA 0x10b3c870, passes the pointer at
// 0x04 to virtual slot 2 of the allocator object the global pointer at VA 0x111c88a0 refers to, and
// clears the pointer. guess: frees an owned block. The class, method, member and global names are
// invented; the offsets, addresses and slot are the binary's.

class UnkType_10b3c990
{
public:
    void Unk_10b3c870();
    void Unk_10b3c990();

private:
    int unk_00;
    void* unk_04;
};

// UnkType_10b3c990::Unk_10b3c990
void UnkType_10b3c990::Unk_10b3c990()
{
    Unk_10b3c870();
    GUnk_111c88a0->Free(unk_04);
    unk_04 = 0;
}
