// menus_manager.cpp -- functions at file offsets 0x1da9c0 to 0x1dc870.

#include "menus_globals.h"

// Free function at VA 0x10ada9c0: returns whether the objects the globals at VA 0x1120b6b8 and
// 0x1120b6b4 point to differ in their integer at 0x48, their floats at 0x4c-0x58, their byte at
// 0x64 or bit 0 of 0x68. The function name is invented; the offsets and addresses are the binary's.

// Unk_10ada9c0
int Unk_10ada9c0()
{
    return GUnk_1120b6b8->unk_48 != GUnk_1120b6b4->unk_48
        || GUnk_1120b6b8->unk_4c != GUnk_1120b6b4->unk_4c
        || GUnk_1120b6b8->unk_50 != GUnk_1120b6b4->unk_50
        || GUnk_1120b6b8->unk_54 != GUnk_1120b6b4->unk_54
        || GUnk_1120b6b8->unk_58 != GUnk_1120b6b4->unk_58
        || GUnk_1120b6b8->unk_64 != GUnk_1120b6b4->unk_64
        || GUnk_1120b6b8->unk_68_0 != GUnk_1120b6b4->unk_68_0;
}

// Free function at VA 0x10adb350: passes the result of the free function at VA 0x10b12dd0 to the
// free function at VA 0x10d38eb0, then sets the flag at VA 0x1120b700. The function and global
// names are invented; the addresses are the binary's.

int Unk_10b12dd0();

void Unk_10d38eb0(int Value);

// Unk_10adb350
void Unk_10adb350()
{
    Unk_10d38eb0(Unk_10b12dd0());
    GUnk_1120b700 = true;
}

// Free function at VA 0x10adb370: if the flag at VA 0x1120b700 is set, calls the free function at
// VA 0x10d38ec0; then clears the flag. The function and global names are invented; the addresses
// are the binary's.

void Unk_10d38ec0();

// Unk_10adb370
void Unk_10adb370()
{
    if ( GUnk_1120b700 )
    {
        Unk_10d38ec0();
    }
    GUnk_1120b700 = false;
}

// Stores the pointer argument at offset 0x38 of this and returns true, when the pointer at offset
// 0x34 of this, its pointer at offset 0x44 and the argument are all set; otherwise returns false.
// File offset 0x1db470, VA 0x10adb470. The class and method names are invented; the offsets are the
// binary's. The types and the meanings are guesses.

class UnkType_10adb470Target
{
public:
    unsigned char unk_00[0x44];     // not read by this function
    void *unk_44;
};

class UnkType_10adb470
{
public:
    bool UnkMethod_10adb470(void *value);

private:
    unsigned char unk_00[0x34];     // not read by this function
    UnkType_10adb470Target *unk_34;
    void *unk_38;
};

// UnkType_10adb470::UnkMethod_10adb470
bool UnkType_10adb470::UnkMethod_10adb470(void *value)
{
    if (unk_34 == 0 || unk_34->unk_44 == 0 || value == 0)
        return false;
    unk_38 = value;
    return true;
}

// File offset 0x1db970, VA 0x10adb970: it searches the pointer array at offset 0x3c (count at 0x40)
// for a non-null entry whose word at offset 0x18 equals its argument and returns that entry's word
// at offset 0x14, or 0. The class, method and member names are invented; the offset and the bytes
// are the binary's.

class UnkType_10adb970_Item
{
public:
    unsigned char unk_0[0x14];
    int unk_14;
    int unk_18;
};

class UnkType_10adb970
{
public:
    unsigned char unk_0[0x3c];
    UnkType_10adb970_Item** unk_3c;
    int unk_40;

    int Unk_10adb970(int Key);
};

// UnkType_10adb970::Unk_10adb970
int UnkType_10adb970::Unk_10adb970(int Key)
{
    for ( int i = 0; i < unk_40; i++ )
    {
        UnkType_10adb970_Item* Item = unk_3c[i];
        if ( Item && Item->unk_18 == Key )
        {
            return Item->unk_14;
        }
    }
    return 0;
}

// Method at VA 0x10adbd10: passes the result of the method at VA 0x10adb9d0 to the method at VA
// 0x10adb970, both on the same object. The class and method names are invented; the addresses are
// the binary's.

class UnkType_10adbd10
{
public:
    void Unk_10adbd10();
    void Unk_10adb970(int Value);
    int Unk_10adb9d0();
};

// UnkType_10adbd10::Unk_10adbd10
void UnkType_10adbd10::Unk_10adbd10()
{
    Unk_10adb970(Unk_10adb9d0());
}

// Thiscall method at VA 0x10adc870. Given a key, it finds the first object in the pointer array at
// 0x3c whose word at 0x18 equals the key; when one is found it deletes it through its virtual
// destructor, removes the pointer from the array (method at VA 0x10adc520) and returns true;
// otherwise false. The class, method and member names are invented.

class UnkType_10adc870_Object
{
public:
    virtual ~UnkType_10adc870_Object();

private:
    char unk_04[0x18 - 0x04];

public:
    int unk_18;
};

class UnkType_10adc870_Array
{
public:
    void Unk_10adc520(UnkType_10adc870_Object* const& Item);

    UnkType_10adc870_Object** unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10adc870
{
public:
    bool Unk_10adc870(int Key);

    // UnkType_10adc870::Find
    UnkType_10adc870_Object* Find(int Key)
    {
        for ( int i = 0; i < unk_3c.unk_4; i++ )
        {
            UnkType_10adc870_Object* Object = unk_3c.unk_0[i];
            if ( Object != 0 && Object->unk_18 == Key )
            {
                return Object;
            }
        }
        return 0;
    }

private:
    char unk_00[0x3c];
    UnkType_10adc870_Array unk_3c;
};

// UnkType_10adc870::Unk_10adc870
bool UnkType_10adc870::Unk_10adc870(int Key)
{
    UnkType_10adc870_Object* Found = Find(Key);
    if ( Found != 0 )
    {
        delete Found;
        unk_3c.Unk_10adc520(Found);
        return true;
    }
    return false;
}
