// save_list_page.cpp -- functions at file offsets 0x255ed0 to 0x256ab0.

#include "menus_globals.h"

// A member function at VA 0x10b55ed0: when the byte at 0x3c is already set it returns true;
// otherwise, when the member at VA 0x10b65b30 accepts its argument, it calls the member at VA
// 0x10d2a530 of the object the pointer at 0x40 refers to with 1 and 1, sets that object's byte at
// 0xb5, stores in the bytes at 0x60 and 0x61 what that object's member at VA 0x10d2c120 returns for
// the globals at VA 0x1122e02c and 0x1122e030, and clears the int at 0x2c of the object the pointer
// at 0x44 refers to, when there is one. It stores and returns whether that happened. The class,
// method, member and global names are invented; the offsets and addresses are the binary's.

class UnkType_10b55ed0_Target
{
public:
    bool Unk_10d2c120(int Name);
    void Unk_10d2a530(int First, int Second);

    unsigned char unk_00[0xb5];
    bool unk_b5;
};

class UnkType_10b55ed0_Other
{
public:
    unsigned char unk_00[0x2c];
    int unk_2c;
};

class UnkType_10b55ed0
{
public:
    bool Unk_10b65b30(int Value);
    bool Unk_10b55ed0(int Value);

private:
    unsigned char unk_00[0x3c];
    bool unk_3c;
    unsigned char unk_3d[0x40 - 0x3d];
    UnkType_10b55ed0_Target* unk_40;
    UnkType_10b55ed0_Other* unk_44;
    unsigned char unk_48[0x60 - 0x48];
    bool unk_60;
    bool unk_61;
};

// UnkType_10b55ed0::Unk_10b55ed0
bool UnkType_10b55ed0::Unk_10b55ed0(int Value)
{
    if ( unk_3c )
    {
        return true;
    }
    bool Result = false;
    if ( Unk_10b65b30(Value) )
    {
        Result = true;
        unk_40->Unk_10d2a530(1, 1);
        unk_40->unk_b5 = true;
        unk_60 = unk_40->Unk_10d2c120(GUnk_1122e02c);
        unk_61 = unk_40->Unk_10d2c120(GUnk_1122e030);
        if ( unk_44 )
        {
            unk_44->unk_2c = 0;
        }
    }
    unk_3c = Result;
    return Result;
}

// The constructor at VA 0x10b562d0 taking two ints: it runs the base constructor at VA 0x10b65a90
// with the first, clears the ints at 0x40 to 0x58 and the bytes at 0x60 and 0x61, installs the
// class's virtual tables at 0x00, 0x08 and 0x10, stores the second int at 0x5c and clears the ints
// at 0x64 to 0x6c. The class and member names are invented; the offsets and addresses are the
// binary's.

class UnkType_10b562d0_Face0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b562d0_Face8
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b562d0_Face10
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10b562d0_Base : public UnkType_10b562d0_Face0,
                             public UnkType_10b562d0_Face8,
                             public UnkType_10b562d0_Face10
{
public:
    UnkType_10b562d0_Base(int Value);

private:
    unsigned char unk_14[0x40 - 0x14];
};

class UnkType_10b562d0 : public UnkType_10b562d0_Base
{
public:
    UnkType_10b562d0(int Value, int Second);

private:
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4c;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5c;
    bool unk_60;
    bool unk_61;
    int unk_64[3];
};

// UnkType_10b562d0::UnkType_10b562d0
UnkType_10b562d0::UnkType_10b562d0(int Value, int Second)
    : UnkType_10b562d0_Base(Value),
      unk_40(0),
      unk_44(0),
      unk_48(0),
      unk_4c(0),
      unk_50(0),
      unk_54(0),
      unk_58(0),
      unk_60(false),
      unk_61(false)
{
    unk_5c = Second;
    for ( int i = 0; i < 3; i++ )
    {
        unk_64[i] = 0;
    }
}

// A member function at VA 0x10b56ab0: it clears the text of the objects the pointers at 0x48 and
// 0x4c refer to, when set (each one's label at 0x38 takes L"" and the length the free function at
// VA 0x10f32740 gives for it, and its virtual slot 5 of its base at 0x08 is called when its int at
// 0x34 is set). When the pointer at 0x44 is set, it clears that object's pointer at 0x2c, first
// passing the int at 0x34 and a copy of the int at 0x04 of what that pointer refers to (when set)
// to the member at VA 0x10a0f320 of the object the pointer at 0x04 of the object the pointer at
// 0x14 refers to. The class, method and member names are invented; the offsets, addresses, string
// and slot are the binary's.

int __cdecl Unk_10f32740(const unsigned short* Text);

class UnkType_10b56ab0_Label
{
public:
    void Unk_10ad8220(const unsigned short* Text, int Length);

private:
    int unk_00;
};

class UnkType_10b56ab0_Base0
{
public:
    virtual void VirtualSlot0();

private:
    int unk_04;
};

class UnkType_10b56ab0_Base8
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();

private:
    unsigned char unk_04[0x34 - 0x0c];
};

class UnkType_10b56ab0_Text : public UnkType_10b56ab0_Base0, public UnkType_10b56ab0_Base8
{
public:
    // guess: sets the displayed text (an inline helper; name invented)
    void SetUnk38(const unsigned short* Text)
    {
        unk_38.Unk_10ad8220(Text, Unk_10f32740(Text));
        if ( unk_34 )
        {
            VirtualSlot5();
        }
    }

    int unk_34;
    UnkType_10b56ab0_Label unk_38;
};

class UnkType_10b56ab0_Ref
{
public:
    int unk_00;
    int unk_04;
};

class UnkType_10b56ab0_Slot
{
public:
    unsigned char unk_00[0x2c];
    UnkType_10b56ab0_Ref* unk_2c;
};

class UnkType_10b56ab0_Registry
{
public:
    void Unk_10a0f320(int Owner, int* Id);
};

class UnkType_10b56ab0_Owner
{
public:
    int unk_00;
    UnkType_10b56ab0_Registry* unk_04;
};

class UnkType_10b56ab0
{
public:
    void Unk_10b56ab0();

private:
    unsigned char unk_00[0x14];
    UnkType_10b56ab0_Owner* unk_14;
    unsigned char unk_18[0x34 - 0x18];
    int unk_34;
    unsigned char unk_38[0x44 - 0x38];
    UnkType_10b56ab0_Slot* unk_44;
    UnkType_10b56ab0_Text* unk_48;
    UnkType_10b56ab0_Text* unk_4c;
};

// UnkType_10b56ab0::Unk_10b56ab0
void UnkType_10b56ab0::Unk_10b56ab0()
{
    if ( unk_48 )
    {
        unk_48->SetUnk38(L"");
    }
    if ( unk_4c )
    {
        unk_4c->SetUnk38(L"");
    }
    if ( unk_44 )
    {
        if ( unk_44->unk_2c )
        {
            int Id = unk_44->unk_2c->unk_04;
            unk_14->unk_04->Unk_10a0f320(unk_34, &Id);
        }
        unk_44->unk_2c = 0;
    }
}
