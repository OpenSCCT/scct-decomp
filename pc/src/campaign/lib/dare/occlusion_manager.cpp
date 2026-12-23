// occlusion_manager.cpp -- functions at file offsets 0x46c6b0 to 0x472880.

// Method at VA 0x10d6c6b0: stores 65536 over Rate, truncated, at 0xec (a 16.16 fixed-point value)
// and returns the reciprocal of the value it replaced. The class, member, method and parameter
// names are invented; the offset and the constants are the binary's.

class UnkType_10d6c6b0
{
public:
    float Unk_10d6c6b0(float Rate);

private:
    char unk_0[0xec];
    int unk_ec;
};

// UnkType_10d6c6b0::Unk_10d6c6b0
float UnkType_10d6c6b0::Unk_10d6c6b0(float Rate)
{
    float Old = unk_ec / 65536.0f;
    float Inverse = 1.0f / Rate;

    unk_ec = (int)( Inverse * 65536.0f );
    return 1.0f / Old;
}

// Thiscall at VA 0x10d6c830: passes the dword at offset 8 to the stdcall function at VA 0x1103c870,
// then clears the dwords at offsets 4 and 0. All names are invented.

void __stdcall Unk_1103c870(int Value);

class UnkType_10d6c830
{
public:
    void Unk_10d6c830();

private:
    int unk_00;
    int unk_04;
    int unk_08;
};

// UnkType_10d6c830::Unk_10d6c830
void UnkType_10d6c830::Unk_10d6c830()
{
    Unk_1103c870(unk_08);
    unk_04 = 0;
    unk_00 = 0;
}

// File offset 0x46d670, VA 0x10d6d670: it walks the singly linked list at 0x138 and returns the
// first node's object (at 0x8) whose words at 0x78 and 0x74 equal the two arguments, or null. The
// class, method, structure and member names are invented; the offsets and the bytes are the
// binary's.

struct UnkType_10d6d670_Item
{
    unsigned char unk_0[0x74];
    int unk_74;
    int unk_78;
};

struct UnkType_10d6d670_Node
{
    UnkType_10d6d670_Node* unk_0;
    int unk_4;
    UnkType_10d6d670_Item* unk_8;
};

class UnkType_10d6d670
{
public:
    UnkType_10d6d670_Item* Unk_10d6d670(int First, int Second) const;

    unsigned char unk_0[0x138];
    UnkType_10d6d670_Node* unk_138;
};

// UnkType_10d6d670::Unk_10d6d670
UnkType_10d6d670_Item* UnkType_10d6d670::Unk_10d6d670(int First, int Second) const
{
    UnkType_10d6d670_Node* Node = unk_138;

    while ( Node != 0 )
    {
        UnkType_10d6d670_Node* Current = Node;
        UnkType_10d6d670_Item* Item;

        Node = Node->unk_0;
        Item = Current->unk_8;
        if ( Item->unk_78 == First && Item->unk_74 == Second )
        {
            return Item;
        }
    }
    return 0;
}

// File offset 0x46dfc0, VA 0x10d6dfc0: it walks the singly linked list at 0x150 and, inside each
// node's object (at 0x8), its 0x18-byte entries (data at 0x28, count at 0x30) for one whose word at
// 0x10 equals Key; it stores that object through Owner and returns the entry's index. Key -2, and a
// failed search, return -2. The class, method, structure, member and parameter names are invented;
// the offsets and the bytes are the binary's.

struct UnkType_10d6dfc0_Entry
{
    unsigned char unk_0[0x10];
    int unk_10;
    unsigned char unk_14[0x4];
};

struct UnkType_10d6dfc0_Item
{
    unsigned char unk_0[0x28];
    UnkType_10d6dfc0_Entry* unk_28;
    int unk_2c;
    unsigned int unk_30;
};

struct UnkType_10d6dfc0_Node
{
    UnkType_10d6dfc0_Node* unk_0;
    int unk_4;
    UnkType_10d6dfc0_Item* unk_8;
};

class UnkType_10d6dfc0
{
public:
    int Unk_10d6dfc0(int Key, UnkType_10d6dfc0_Item** Owner) const;

    unsigned char unk_0[0x150];
    UnkType_10d6dfc0_Node* unk_150;
};

// UnkType_10d6dfc0::Unk_10d6dfc0
int UnkType_10d6dfc0::Unk_10d6dfc0(int Key, UnkType_10d6dfc0_Item** Owner) const
{
    UnkType_10d6dfc0_Node* Node;

    if ( Key == -2 )
    {
        return Key;
    }
    Node = unk_150;
    while ( Node != 0 )
    {
        UnkType_10d6dfc0_Node* Current = Node;
        UnkType_10d6dfc0_Item* Item;
        unsigned int Index;

        Node = Node->unk_0;
        Item = Current->unk_8;
        for ( Index = 0; Index < Item->unk_30; Index++ )
        {
            if ( Item->unk_28[Index].unk_10 == Key )
            {
                *Owner = Item;
                return Index;
            }
        }
    }
    return -2;
}

// Thiscall method at VA 0x10d727f0. It walks its list of entries (head at 0x138, tail at 0x13c,
// count at 0x140). Each entry whose object has a zero word at 0x70 and for which 0x11043bf0 returns
// zero with the word at 0xd8 is unlinked and released through the stdcall function at 0x1103c870,
// after which its object goes through its method at 0x10d723d0 and is released the same way. The
// class, method and member names are invented.

void __stdcall Unk_1103c870(void* Block);

class UnkType_10d727f0_Object
{
public:
    void Unk_10d723d0();

    unsigned char unk_0[0x70];
    int unk_70;
};

struct UnkType_10d727f0_Entry
{
    UnkType_10d727f0_Entry* unk_0;
    UnkType_10d727f0_Entry* unk_4;
    UnkType_10d727f0_Object* unk_8;
};

struct UnkType_10d727f0_Iterator
{
    UnkType_10d727f0_Object* operator*()
    {
        return unk_0->unk_8;
    }

    UnkType_10d727f0_Iterator operator++(int)
    {
        UnkType_10d727f0_Iterator Old = *this;
        unk_0 = unk_0->unk_0;
        return Old;
    }

    UnkType_10d727f0_Entry* unk_0;
};

int Unk_11043bf0(UnkType_10d727f0_Object* Object, int Value);

class UnkType_10d727f0
{
public:
    void Unk_10d727f0();

private:
    unsigned char unk_0[0xd8];
    int unk_d8;
    unsigned char unk_dc[0x5c];
    UnkType_10d727f0_Entry* unk_138;
    UnkType_10d727f0_Entry* unk_13c;
    int unk_140;
};

// UnkType_10d727f0::Unk_10d727f0
void UnkType_10d727f0::Unk_10d727f0()
{
    UnkType_10d727f0_Iterator Next;

    Next.unk_0 = unk_138;
    while ( Next.unk_0 )
    {
        UnkType_10d727f0_Entry* Entry = Next.unk_0;
        UnkType_10d727f0_Object* Object = *Next++;

        if ( Object->unk_70 == 0 && Unk_11043bf0(Object, unk_d8) == 0 )
        {
            if ( Entry == unk_138 )
            {
                unk_138 = Entry->unk_0;
            }
            else
            {
                Entry->unk_4->unk_0 = Entry->unk_0;
            }
            if ( Entry == unk_13c )
            {
                unk_13c = Entry->unk_4;
            }
            else
            {
                Entry->unk_0->unk_4 = Entry->unk_4;
            }
            Unk_1103c870(Entry);
            unk_140--;
            Object->Unk_10d723d0();
            Unk_1103c870(Object);
        }
    }
}

// Thiscall method at VA 0x10d72880. After its own method at 0x10d6c450 it walks the list whose
// first node is at 0x138; for each node's item it calls its own method at 0x10d6c510 when the
// item's word at 0x64 or 0x70 is set, the item's method at 0x10d6eea0 when both 0x9c and 0x70 are
// set, and the item's method at 0x10d6f050 when 0x64 is above 10. It then calls its own method at
// 0x10d727f0 and passes the word at 0xf0 to 0x110478c0. The class, method and member names are
// invented.

class UnkType_10d72880_Item
{
public:
    void Unk_10d6eea0();
    void Unk_10d6f050();

    unsigned char unk_0[0x64];
    unsigned int unk_64;
    unsigned char unk_68[0x8];
    int unk_70;
    unsigned char unk_74[0x28];
    int unk_9c;
};

struct UnkType_10d72880_Node
{
    UnkType_10d72880_Node* unk_0;
    int unk_4;
    UnkType_10d72880_Item* unk_8;
};

struct UnkType_10d72880_Iterator
{
    UnkType_10d72880_Item* operator*()
    {
        return unk_0->unk_8;
    }

    UnkType_10d72880_Iterator operator++(int)
    {
        UnkType_10d72880_Iterator Old = *this;
        unk_0 = unk_0->unk_0;
        return Old;
    }

    UnkType_10d72880_Node* unk_0;
};

void __stdcall Unk_110478c0(int Value);

class UnkType_10d72880
{
public:
    void Unk_10d72880();
    void Unk_10d6c450();
    void Unk_10d6c510(UnkType_10d72880_Item* Item);
    void Unk_10d727f0();

private:
    unsigned char unk_0[0xf0];
    int unk_f0;
    unsigned char unk_f4[0x44];
    UnkType_10d72880_Node* unk_138;
};

// UnkType_10d72880::Unk_10d72880
void UnkType_10d72880::Unk_10d72880()
{
    UnkType_10d72880_Iterator Next;
    UnkType_10d72880_Item* Item;

    Unk_10d6c450();
    Next.unk_0 = unk_138;
    while ( Next.unk_0 )
    {
        Item = *Next++;
        if ( Item->unk_64 || Item->unk_70 )
        {
            Unk_10d6c510(Item);
        }
        if ( Item->unk_9c && Item->unk_70 )
        {
            Item->Unk_10d6eea0();
        }
        if ( Item->unk_64 > 10 )
        {
            Item->Unk_10d6f050();
        }
    }
    Unk_10d727f0();
    Unk_110478c0(unk_f0);
}
