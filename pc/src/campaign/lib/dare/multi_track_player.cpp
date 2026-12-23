// multi_track_player.cpp -- functions at file offsets 0x76bd80 to 0x76c620.

// File offset 0x76bd80, VA 0x1106bd80: it returns 0 when the member at 0x64 is clear and the
// function at VA 0x11064fc0 fails to fill it from the block at 0x48 and its argument, or when the
// member at 0x6c is clear and the function at VA 0x11070cb0 fails to fill it from the word at 0xa4.
// Otherwise it stores at 0x88 the result of the first virtual method of the member at 0x6c on the
// member at 0x64 and returns 0 when that is -1 and 1 otherwise. The class, method and member names
// are invented; the offsets and the addresses are the binary's.

class UnkType_1106bd80_Opener
{
public:
    virtual int VirtualSlot0(void* Source);
};

int Unk_11064fc0(void** Object, void* Block, int Value);

int Unk_11070cb0(UnkType_1106bd80_Opener** Object, int Value);

class UnkType_1106bd80
{
public:
    int Unk_1106bd80(int Value);

    unsigned char unk_0[0x48];
    unsigned char unk_48[0x64 - 0x48];
    void* unk_64;
    unsigned char unk_68[0x6c - 0x68];
    UnkType_1106bd80_Opener* unk_6c;
    unsigned char unk_70[0x88 - 0x70];
    int unk_88;
    unsigned char unk_8c[0xa4 - 0x8c];
    int unk_a4;
};

// UnkType_1106bd80::Unk_1106bd80
int UnkType_1106bd80::Unk_1106bd80(int Value)
{
    if ( unk_64 != 0 || Unk_11064fc0(&unk_64, unk_48, Value) == 0 )
    {
        if ( unk_6c != 0 || Unk_11070cb0(&unk_6c, unk_a4) == 0 )
        {
            unk_88 = unk_6c->VirtualSlot0(unk_64);
            if ( unk_88 != -1 )
            {
                return 1;
            }
        }
    }
    return 0;
}

// File offset 0x76c490, VA 0x1106c490: when the object at 0x64 is set it passes that member's
// address to the function at VA 0x11070cf0 (which deletes the object and clears the pointer); it
// then stores its second argument at 0x4 and calls the method at VA 0x1106c400. The first argument
// is not read. The class, method and member names are invented; the offsets and the addresses are
// the binary's.

void Unk_11070cf0(void** Object);

class UnkType_1106c490
{
public:
    void Unk_1106c400();
    void Unk_1106c490(int First, int Second);

    int unk_0;
    int unk_4;
    unsigned char unk_8[0x64 - 0x8];
    void* unk_64;
};

// UnkType_1106c490::Unk_1106c490
void UnkType_1106c490::Unk_1106c490(int First, int Second)
{
    if ( unk_64 != 0 )
    {
        Unk_11070cf0(&unk_64);
    }
    unk_4 = Second;
    Unk_1106c400();
}

// File offset 0x76c620, VA 0x1106c620: a constructor: it runs the base constructor at VA
// 0x11062f40, zeroes the words at 0x64 and 0x4, installs the vtable at VA 0x11176ab8 and stores the
// address of the function at VA 0x1106c5e0 at 0x44. The class names are invented; the offsets and
// the addresses are the binary's.

void Unk_1106c5e0(void* Object);

class UnkType_1106c620_Base
{
public:
    UnkType_1106c620_Base();
    virtual ~UnkType_1106c620_Base();

    int unk_4;
    unsigned char unk_8[0x44 - 0x8];
    void (*unk_44)(void* Object);
    unsigned char unk_48[0x64 - 0x48];
};

class UnkType_1106c620 : public UnkType_1106c620_Base
{
public:
    UnkType_1106c620();
    virtual ~UnkType_1106c620();

    int unk_64;
};

// UnkType_1106c620::UnkType_1106c620
UnkType_1106c620::UnkType_1106c620()
{
    unk_64 = 0;
    unk_4 = 0;
    unk_44 = Unk_1106c5e0;
}
