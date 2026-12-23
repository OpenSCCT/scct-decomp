// eev_hud.cpp -- functions at file offsets 0x26df30 to 0x26e790.

// File offset 0x26df30, VA 0x10b6df30: for each of the objects at offsets 0x2c, 0x30 and 0x34 that
// exists and has a non-null object at its offset 0x8, it clears that object's word at offset 0x2c
// and bit 0x1 of its own byte at offset 0x18. The class, method and member names are invented; the
// offset and the bytes are the binary's.

class UnkType_10b6df30_Target
{
public:
    unsigned char unk_0[0x2c];
    int unk_2c;
};

class UnkType_10b6df30_Item
{
public:
    unsigned char unk_0[0x8];
    UnkType_10b6df30_Target* unk_8;
    unsigned char unk_c[0x18 - 0xc];
    unsigned char unk_18;
};

class UnkType_10b6df30
{
public:
    unsigned char unk_0[0x2c];
    UnkType_10b6df30_Item* unk_2c;
    UnkType_10b6df30_Item* unk_30;
    UnkType_10b6df30_Item* unk_34;

    void Unk_10b6df30();
};

// UnkType_10b6df30::Unk_10b6df30
void UnkType_10b6df30::Unk_10b6df30()
{
    if ( unk_2c )
    {
        UnkType_10b6df30_Target* Target = unk_2c->unk_8;
        if ( Target )
        {
            Target->unk_2c = 0;
            unk_2c->unk_18 &= ~1;
        }
    }
    if ( unk_30 )
    {
        UnkType_10b6df30_Target* Target = unk_30->unk_8;
        if ( Target )
        {
            Target->unk_2c = 0;
            unk_30->unk_18 &= ~1;
        }
    }
    if ( unk_34 )
    {
        UnkType_10b6df30_Target* Target = unk_34->unk_8;
        if ( Target )
        {
            Target->unk_2c = 0;
            unk_34->unk_18 &= ~1;
        }
    }
}

// A member function at VA 0x10b6e490 taking a flag: when the pointer at 0x1c is set and the flag is
// set, and the member at VA 0x10ad58d0 of the object the pointer at 0x10 refers to returns false
// for "P_EEV", it passes the pointer to the free function at VA 0x10d249e0 and passes it, 1, 1 and
// 0 to that object's member at VA 0x10ad5820; when the flag is clear and that member returns true
// for "P_EEV", it calls its own member at VA 0x10b6df30 and passes the pointer, 0, 0 and 0 to the
// member at VA 0x10ad5820. The class, method, member and parameter names are invented; the offsets,
// addresses and string are the binary's.

class UnkType_10b6e490_Page;

void __cdecl Unk_10d249e0(UnkType_10b6e490_Page* Page);

class UnkType_10b6e490_Menu
{
public:
    void Unk_10ad5820(UnkType_10b6e490_Page* Page, int First, int Second, int Third);
    bool Unk_10ad58d0(const char* Name);
};

class UnkType_10b6e490
{
public:
    void Unk_10b6df30();
    void Unk_10b6e490(bool Flag);

private:
    unsigned char unk_00[0x10];
    UnkType_10b6e490_Menu* unk_10;
    unsigned char unk_14[0x1c - 0x14];
    UnkType_10b6e490_Page* unk_1c;
};

// UnkType_10b6e490::Unk_10b6e490
void UnkType_10b6e490::Unk_10b6e490(bool Flag)
{
    if ( unk_1c )
    {
        if ( Flag )
        {
            if ( !unk_10->Unk_10ad58d0("P_EEV") )
            {
                Unk_10d249e0(unk_1c);
                unk_10->Unk_10ad5820(unk_1c, 1, 1, 0);
            }
        }
        else if ( unk_10->Unk_10ad58d0("P_EEV") )
        {
            Unk_10b6df30();
            unk_10->Unk_10ad5820(unk_1c, 0, 0, 0);
        }
    }
}

// A member function at VA 0x10b6e790 taking a pointer: when the free function at VA 0x10b71bf0
// returns non-zero for it and "P_EEV", it passes it, a string made from
// L"AL_clic,EEV_AL_clic,A,EEV_A" and 0, then it, a string made from
// L"DL,EEV_DL,DR,EEV_DR,DU,OpticCable_DU,AR_clic,EEV_AR_clic" and 1, to the member at VA 0x10ad93d0
// of the object the pointer at 0x10 refers to, and returns true; otherwise it returns false. The
// strings are made with the constructor at VA 0x1090ba00 and destroyed with the destructor at VA
// 0x1090ba70. The class, method, member and parameter names are invented; the offsets, addresses
// and strings are the binary's.

class UnkType_10b6e790_Page;

int __cdecl Unk_10b71bf0(UnkType_10b6e790_Page* Page, const char* Name);

class UnkType_10b6e790_String
{
public:
    UnkType_10b6e790_String(const unsigned short* Text);
    ~UnkType_10b6e790_String();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_10b6e790_Menu
{
public:
    void Unk_10ad93d0(UnkType_10b6e790_Page* Page, const UnkType_10b6e790_String& Text,
                      int Flags);
};

class UnkType_10b6e790
{
public:
    bool Unk_10b6e790(UnkType_10b6e790_Page* Page);

private:
    unsigned char unk_00[0x10];
    UnkType_10b6e790_Menu* unk_10;
};

// UnkType_10b6e790::Unk_10b6e790
bool UnkType_10b6e790::Unk_10b6e790(UnkType_10b6e790_Page* Page)
{
    if ( Unk_10b71bf0(Page, "P_EEV") )
    {
        {
            UnkType_10b6e790_String Text(L"AL_clic,EEV_AL_clic,A,EEV_A");
            unk_10->Unk_10ad93d0(Page, Text, 0);
        }
        UnkType_10b6e790_String Text(L"DL,EEV_DL,DR,EEV_DR,DU,OpticCable_DU,AR_clic,EEV_AR_clic");
        unk_10->Unk_10ad93d0(Page, Text, 1);
        return true;
    }
    return false;
}
