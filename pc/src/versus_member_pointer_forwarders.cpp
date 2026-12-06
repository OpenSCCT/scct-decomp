// versus_member_pointer_forwarders.cpp -- members that pass the call on to an object they point to.
// Every class and member name here is an invented placeholder.

class UnkTarget_10b08ff0
{
public:
    void UnkTarget();
};

class UnkTarget_10b647f0
{
public:
    void UnkTarget();
};

class UnkTarget_10b69400
{
public:
    void UnkTarget();
};

class UnkTarget_10b6bcc0
{
public:
    void UnkTarget();
};

class UnkType_10b084c0
{
public:
    unsigned char unk_0[0x150];
    UnkTarget_10b08ff0* unk_150;

    void Unk_10b084c0();
};

// UnkType_10b084c0::Unk_10b084c0: calls the method at VA 0x10b08ff0 on the object at +0x150.
void UnkType_10b084c0::Unk_10b084c0()
{
    unk_150->UnkTarget();
}

class UnkType_10b62c00
{
public:
    unsigned char unk_0[0xc];
    UnkTarget_10b647f0* unk_c;

    void Unk_10b62c00();
};

// UnkType_10b62c00::Unk_10b62c00: calls the method at VA 0x10b647f0 on the object at +0xc.
void UnkType_10b62c00::Unk_10b62c00()
{
    unk_c->UnkTarget();
}

class UnkType_10b656d0
{
public:
    unsigned char unk_0[0xc];
    UnkTarget_10b69400* unk_c;

    void Unk_10b656d0();
};

// UnkType_10b656d0::Unk_10b656d0: calls the method at VA 0x10b69400 on the object at +0xc.
void UnkType_10b656d0::Unk_10b656d0()
{
    unk_c->UnkTarget();
}

class UnkType_10b6aab0
{
public:
    unsigned char unk_0[0x4];
    UnkTarget_10b6bcc0* unk_4;

    void Unk_10b6aab0();
};

// UnkType_10b6aab0::Unk_10b6aab0: calls the method at VA 0x10b6bcc0 on the object at +0x4.
void UnkType_10b6aab0::Unk_10b6aab0()
{
    unk_4->UnkTarget();
}
