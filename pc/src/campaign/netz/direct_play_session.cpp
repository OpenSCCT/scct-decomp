// direct_play_session.cpp -- functions at file offsets 0x336d80 to 0x3391a0.

#include "../lib/directx/directplay_guids.h"
#include "../lib/win32/ole32.h"
#include "../lib/win32/kernel32.h"
#include "../game/objects/objects_globals.h"

// A member function at VA 0x10c36d80 that passes its argument to the free function at VA 0x109014a0
// and returns 0. It does not read this. The class, method and function names are invented; the
// addresses are the binary's.

void Unk_109014a0(int Value);

class UnkType_10c36d80
{
public:
    int Unk_10c36d80(int Value);
};

// UnkType_10c36d80::Unk_10c36d80
int UnkType_10c36d80::Unk_10c36d80(int Value)
{
    Unk_109014a0(Value);
    return 0;
}

// File offset 0x336f00, VA 0x10c36f00: when no DirectPlay8 address is held at 0x48 it creates one
// and passes the GUID at 0x60 to its virtual slot 13; then it passes First, a cleared local and the
// word at 0x70 to the method at 0x10c36c30 and, on success, the local and two zeros to the method
// at 0x10c36cb0, returning the first failing result or the last one. The class, method, member,
// slot, local and parameter names are invented; the GUIDs are identified by their values, the
// import by the retail import table, and the offsets and the bytes are the binary's.

class IDirectPlay8Address
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual HRESULT __stdcall VirtualSlot13(const GUID* Id);
};

class UnkType_10c36f00
{
public:
    HRESULT Unk_10c36c30(int First, int* Out, int Value);
    HRESULT Unk_10c36cb0(int Value, int Second, int Third);
    HRESULT Unk_10c36f00(int First, int Second, int Third);

    unsigned char unk_0[0x48];
    IDirectPlay8Address* unk_48;
    unsigned char unk_4c[0x14];
    GUID unk_60;
    int unk_70;
};

// UnkType_10c36f00::Unk_10c36f00
HRESULT UnkType_10c36f00::Unk_10c36f00(int First, int Second, int Third)
{
    HRESULT Result;
    int Value;

    if ( unk_48 == 0 )
    {
        Result = CoCreateInstance(CLSID_DirectPlay8Address, 0, CLSCTX_INPROC_SERVER,
            IID_IDirectPlay8Address, (void**)&unk_48);
        if ( FAILED(Result) )
        {
            return Result;
        }
        Result = unk_48->VirtualSlot13(&unk_60);
        if ( FAILED(Result) )
        {
            return Result;
        }
    }
    Value = 0;
    Result = Unk_10c36c30(First, &Value, unk_70);
    if ( FAILED(Result) )
    {
        return Result;
    }
    return Unk_10c36cb0(Value, 0, 0);
}

// File offset 0x337050, VA 0x10c37050: when the word at 0x84 is set and the mutex at 0x88 is free
// within a millisecond, it passes the value the method at 0x10c37d90 returns for the member at 0x78
// to virtual slot 9, keeps its result and releases the mutex; in every case it stores the word at
// 0x74 through Out and returns the kept result, or 0. The class, method, member, local and
// parameter names are invented; the imports are named by the retail import table, and the slot,
// offsets and bytes are the binary's.

class UnkType_10c37d90
{
public:
    UnkType_10c37d90();

    int unk_0;
    int unk_4;
};

class UnkType_10c37050_Queue
{
public:
    UnkType_10c37d90 Unk_10c37d90();
};

class UnkType_10c37050
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual int VirtualSlot9(UnkType_10c37d90 Value);
    int Unk_10c37050(int* Out);

    unsigned char unk_4[0x70];
    int unk_74;
    UnkType_10c37050_Queue unk_78;
    unsigned char unk_79[0xb];
    int unk_84;
    HANDLE unk_88;
};

// UnkType_10c37050::Unk_10c37050
int UnkType_10c37050::Unk_10c37050(int* Out)
{
    int Result = 0;

    if ( unk_84 != 0 && WaitForSingleObject(unk_88, 1) == WAIT_OBJECT_0 )
    {
        UnkType_10c37d90 Value = unk_78.Unk_10c37d90();
        Result = VirtualSlot9(Value);
        ReleaseMutex(unk_88);
    }
    *Out = unk_74;
    return Result;
}

// File offset 0x337150, VA 0x10c37150: for each node of the list at 0x8c (head at 0x4; each node
// has its next node at 0x4 and its entry at 0x8) it releases the entry's interfaces at 0x8 and 0x4
// through stdcall virtual slot 2, frees the blocks at 0x10, 0x54, 0x50 and 0x60 and the entry
// itself through the function at 0x109014a0; it ends with the list's method at 0x10c37e70. The
// class, function, method, structure, member and local names are invented; the offsets, the slot
// and the bytes are the binary's.

void Unk_109014a0(void* Block);

class UnkType_10c37150_Interface
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual unsigned long __stdcall VirtualSlot2();
};

struct UnkType_10c37150_Entry
{
    int unk_0;
    UnkType_10c37150_Interface* unk_4;
    UnkType_10c37150_Interface* unk_8;
    int unk_c;
    void* unk_10;
    unsigned char unk_14[0x3c];
    void* unk_50;
    void* unk_54;
    unsigned char unk_58[0x8];
    void* unk_60;
};

struct UnkType_10c37150_Node
{
    UnkType_10c37150_Node* unk_0;
    UnkType_10c37150_Node* unk_4;
    UnkType_10c37150_Entry* unk_8;
};

class UnkType_10c37150_List
{
public:
    virtual void VirtualSlot0();
    void Unk_10c37e70();

    UnkType_10c37150_Node* unk_4;
    UnkType_10c37150_Node* unk_8;
};

class UnkType_10c37150
{
public:
    void Unk_10c37150();

    unsigned char unk_0[0x8c];
    UnkType_10c37150_List unk_8c;
};

// UnkType_10c37150::Unk_10c37150
void UnkType_10c37150::Unk_10c37150()
{
    UnkType_10c37150_Node* Node;

    for ( Node = unk_8c.unk_4; Node != 0; Node = Node->unk_4 )
    {
        UnkType_10c37150_Entry* Entry = Node->unk_8;

        if ( Entry != 0 )
        {
            Entry->unk_8->VirtualSlot2();
            Entry->unk_4->VirtualSlot2();
            Unk_109014a0(Entry->unk_10);
            Unk_109014a0(Entry->unk_54);
            Unk_109014a0(Entry->unk_50);
            Unk_109014a0(Entry->unk_60);
            Unk_109014a0(Entry);
        }
    }
    unk_8c.Unk_10c37e70();
}

// File offset 0x337320, VA 0x10c37320: when Message is set and its word at 0xc is negative, it
// clears the words at 0x9c and 0x74, passes Message to the function at 0x109014a0 and returns that
// word. Otherwise, when the word at 0x74 is 1, it sets it to 2 and calls virtual slot 0 of the
// listener of each node of the list at 0x34 (next at 0x4, listener at 0x8); then it clears the word
// at 0x9c, passes Message to the function at 0x109014a0 and returns 0. The class, function, member,
// slot, local and parameter names are invented; the offsets and the bytes are the binary's.

class UnkType_10c37320_Listener
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10c37320_Node
{
public:
    int unk_0;
    UnkType_10c37320_Node* unk_4;
    UnkType_10c37320_Listener* unk_8;
};

class UnkType_10c37320_Message
{
public:
    unsigned char unk_0[0xc];
    int unk_c;
};

class UnkType_10c37320
{
public:
    int Unk_10c37320(UnkType_10c37320_Message* Message);

    unsigned char unk_0[0x34];
    UnkType_10c37320_Node* unk_34;
    unsigned char unk_38[0x3c];
    int unk_74;
    unsigned char unk_78[0x24];
    int unk_9c;
};

// UnkType_10c37320::Unk_10c37320
int UnkType_10c37320::Unk_10c37320(UnkType_10c37320_Message* Message)
{
    UnkType_10c37320_Node* Node;

    if ( Message != 0 && Message->unk_c < 0 )
    {
        unk_9c = 0;
        unk_74 = 0;
        Unk_109014a0(Message);
        return Message->unk_c;
    }
    switch ( unk_74 )
    {
    case 1:
        unk_74 = 2;
        for ( Node = unk_34; Node != 0; Node = Node->unk_4 )
        {
            Node->unk_8->VirtualSlot0();
        }
        break;
    }
    unk_9c = 0;
    Unk_109014a0(Message);
    return 0;
}

// File offset 0x3373f0, VA 0x10c373f0: it clears the word at 0x74 and walks the list at 0x34 (next
// at 0x4, listener at 0x8): when the word at 0xc of Message is clear it sets the byte at 0x4e and
// passes Message's words at 0x10 and 0x14 to each listener's virtual slot 2, otherwise its words at
// 0xc, 0x10 and 0x14 to slot 3. Then it passes Message's block at 0x10 and Message itself to the
// function at 0x109014a0 and returns 0. The class, function, member, slot, local and parameter
// names are invented; the offsets and the bytes are the binary's.

class UnkType_10c373f0_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2(void* Data, int Size);
    virtual void VirtualSlot3(int Kind, void* Data, int Size);
};

class UnkType_10c373f0_Node
{
public:
    int unk_0;
    UnkType_10c373f0_Node* unk_4;
    UnkType_10c373f0_Listener* unk_8;
};

class UnkType_10c373f0_Message
{
public:
    unsigned char unk_0[0xc];
    int unk_c;
    void* unk_10;
    int unk_14;
};

class UnkType_10c373f0
{
public:
    int Unk_10c373f0(UnkType_10c373f0_Message* Message);

    unsigned char unk_0[0x34];
    UnkType_10c373f0_Node* unk_34;
    unsigned char unk_38[0x16];
    unsigned char unk_4e;
    unsigned char unk_4f[0x25];
    int unk_74;
};

// UnkType_10c373f0::Unk_10c373f0
int UnkType_10c373f0::Unk_10c373f0(UnkType_10c373f0_Message* Message)
{
    UnkType_10c373f0_Node* Node;

    unk_74 = 0;
    if ( Message->unk_c == 0 )
    {
        unk_4e = 1;
        for ( Node = unk_34; Node != 0; Node = Node->unk_4 )
        {
            Node->unk_8->VirtualSlot2(Message->unk_10, Message->unk_14);
        }
    }
    else
    {
        for ( Node = unk_34; Node != 0; Node = Node->unk_4 )
        {
            Node->unk_8->VirtualSlot3(Message->unk_c, Message->unk_10, Message->unk_14);
        }
    }
    Unk_109014a0(Message->unk_10);
    Unk_109014a0(Message);
    return 0;
}

// File offset 0x3377e0, VA 0x10c377e0: it creates a DirectPlay8 peer into 0x44 and passes this
// object, the message handler at 0x10c37540 and 1 to its virtual slot 3; when both succeed it
// stores Value at 0x70 and the GUID Id at 0x50, sets the byte at 0x4c and returns S_OK, otherwise
// the failing result. The class, method, member, slot and parameter names are invented; the GUIDs
// are identified by their values, the import by the retail import table, and the offsets and the
// bytes are the binary's.

typedef HRESULT (__stdcall* UnkFn_10c37540)(void* Context, unsigned long Type, void* Message);

class IDirectPlay8Peer
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual HRESULT __stdcall VirtualSlot3(void* Context, UnkFn_10c37540 Handler,
        unsigned long Flags);
};

class UnkType_10c377e0
{
public:
    static HRESULT __stdcall Unk_10c37540(void* Context, unsigned long Type, void* Message);
    HRESULT Unk_10c377e0(const GUID& Id, int Value);

    unsigned char unk_0[0x44];
    IDirectPlay8Peer* unk_44;
    unsigned char unk_48[0x4];
    unsigned char unk_4c;
    GUID unk_50;
    unsigned char unk_60[0x10];
    int unk_70;
};

// UnkType_10c377e0::Unk_10c377e0
HRESULT UnkType_10c377e0::Unk_10c377e0(const GUID& Id, int Value)
{
    HRESULT Result;

    Result = CoCreateInstance(CLSID_DirectPlay8Peer, 0, CLSCTX_INPROC_SERVER,
        IID_IDirectPlay8Peer, (void**)&unk_44);
    if ( FAILED(Result) )
    {
        return Result;
    }
    Result = unk_44->VirtualSlot3(this, Unk_10c37540, 1);
    if ( FAILED(Result) )
    {
        return Result;
    }
    unk_70 = Value;
    unk_50 = Id;
    unk_4c = 1;
    return S_OK;
}

// A member function at VA 0x10c37ab0: when the pointer at 0x00 is not null it passes it to the free
// function at VA 0x109014a0 and clears it. guess: frees an owned block. The class, method and
// member names are invented; the offsets and addresses are the binary's.

void Unk_109014a0(void* Data);

class UnkType_10c37ab0
{
public:
    void Unk_10c37ab0();

private:
    void* unk_00;
};

// UnkType_10c37ab0::Unk_10c37ab0
void UnkType_10c37ab0::Unk_10c37ab0()
{
    if ( unk_00 )
    {
        Unk_109014a0(unk_00);
        unk_00 = 0;
    }
}

// A member function at VA 0x10c37d20: when the pointer at 0x00 is not null it passes it to the free
// function at VA 0x109014a0 and clears it. guess: frees an owned block. The class, method and
// member names are invented; the offsets and addresses are the binary's.

class UnkType_10c37d20
{
public:
    void Unk_10c37d20();

private:
    void* unk_00;
};

// UnkType_10c37d20::Unk_10c37d20
void UnkType_10c37d20::Unk_10c37d20()
{
    if ( unk_00 )
    {
        Unk_109014a0(unk_00);
        unk_00 = 0;
    }
}

// File offset 0x337f40, VA 0x10c37f40: for each node of Source's list (head at 0x4; each node has
// its next node at 0x4 and its value at 0x8) it allocates a 12-byte node through the function at
// 0x10901480, appends it with that value to this list (head at 0x4, tail at 0x8) and calls virtual
// slot 1; it returns this list. The class, function, structure, member, local and parameter names
// are invented; the offsets, the slot and the bytes are the binary's.

void* Unk_10901480(unsigned int Size);

struct UnkType_10c37f40_Node
{
    UnkType_10c37f40_Node* unk_0;
    UnkType_10c37f40_Node* unk_4;
    int unk_8;
};

class UnkType_10c37f40
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    UnkType_10c37f40& Unk_10c37f40(const UnkType_10c37f40& Source);

    UnkType_10c37f40_Node* unk_4;
    UnkType_10c37f40_Node* unk_8;
};

// UnkType_10c37f40::Unk_10c37f40
UnkType_10c37f40& UnkType_10c37f40::Unk_10c37f40(const UnkType_10c37f40& Source)
{
    UnkType_10c37f40_Node* Node;

    for ( Node = Source.unk_4; Node != 0; Node = Node->unk_4 )
    {
        int Value = Node->unk_8;
        UnkType_10c37f40_Node* Added = (UnkType_10c37f40_Node*)Unk_10901480(0xc);

        Added->unk_0 = 0;
        Added->unk_4 = 0;
        Added->unk_8 = Value;
        if ( unk_8 == 0 )
        {
            unk_4 = Added;
        }
        else
        {
            unk_8->unk_4 = Added;
            Added->unk_0 = unk_8;
        }
        unk_8 = Added;
        VirtualSlot1();
    }
    return *this;
}

// File offset 0x337fc0, VA 0x10c37fc0: it allocates a 0x10-byte node (function at 0x10901480)
// holding Value, links it at the tail of the doubly linked list whose head is at 0x4 and tail at
// 0x8, and calls its own virtual slot 1. The class, method, structure, member and parameter names
// are invented; the offsets, the slot and the bytes are the binary's.

struct UnkType_10c37fc0_Value
{
    int unk_0;
    int unk_4;
};

struct UnkType_10c37fc0_Node
{
    UnkType_10c37fc0_Node* unk_0;
    UnkType_10c37fc0_Node* unk_4;
    UnkType_10c37fc0_Value unk_8;
};

class UnkType_10c37fc0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    void Unk_10c37fc0(UnkType_10c37fc0_Value Value);

    UnkType_10c37fc0_Node* unk_4;
    UnkType_10c37fc0_Node* unk_8;
};

// UnkType_10c37fc0::Unk_10c37fc0
void UnkType_10c37fc0::Unk_10c37fc0(UnkType_10c37fc0_Value Value)
{
    UnkType_10c37fc0_Node* Node = (UnkType_10c37fc0_Node*)Unk_10901480(0x10);

    Node->unk_0 = 0;
    Node->unk_4 = 0;
    Node->unk_8 = Value;
    if ( unk_8 == 0 )
    {
        unk_4 = Node;
        unk_8 = Node;
    }
    else
    {
        unk_8->unk_4 = Node;
        Node->unk_0 = unk_8;
        unk_8 = Node;
    }
    VirtualSlot1();
}

// A free function at VA 0x10c38450 that deletes the object the global pointer at VA 0x1122f8a8
// refers to, through its virtual destructor, and clears the pointer. The class, function and global
// names are invented; the address is the binary's.

// Unk_10c38450
void Unk_10c38450()
{
    delete GUnk_1122f8a8;
    GUnk_1122f8a8 = 0;
}

// A member function at VA 0x10c38980 that calls two other members on the same object, at VA
// 0x10c38480 and VA 0x10c37470. The class and method names are invented; the addresses are the
// binary's.

class UnkType_10c38980
{
public:
    void Unk_10c38480();
    void Unk_10c37470();
    void Unk_10c38980();
};

// UnkType_10c38980::Unk_10c38980
void UnkType_10c38980::Unk_10c38980()
{
    Unk_10c38480();
    Unk_10c37470();
}

// File offset 0x338b80, VA 0x10c38b80: for a Message whose word at 0x4 is not negative it sets the
// byte at 0xaa and calls virtual slot 5 of the object at 0x8 of every node of the list at 0x34
// (next node at 0x4); otherwise it passes that word to virtual slot 6 of each of them and clears
// the bytes at 0xaa and 0xa9. It then clears the word at 0x74, frees Message through the function
// at 0x109014a0 and returns 0. The class, function, structure, member, local and parameter names
// are invented; the offsets, the slots and the bytes are the binary's.

class UnkType_10c38b80_Listener
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6(int Value);
};

struct UnkType_10c38b80_Node
{
    UnkType_10c38b80_Node* unk_0;
    UnkType_10c38b80_Node* unk_4;
    UnkType_10c38b80_Listener* unk_8;
};

struct UnkType_10c38b80_Message
{
    int unk_0;
    int unk_4;
};

class UnkType_10c38b80
{
public:
    int Unk_10c38b80(UnkType_10c38b80_Message* Message);

    unsigned char unk_0[0x34];
    UnkType_10c38b80_Node* unk_34;
    unsigned char unk_38[0x3c];
    int unk_74;
    unsigned char unk_78[0x31];
    unsigned char unk_a9;
    unsigned char unk_aa;
};

// UnkType_10c38b80::Unk_10c38b80
int UnkType_10c38b80::Unk_10c38b80(UnkType_10c38b80_Message* Message)
{
    UnkType_10c38b80_Node* Node = unk_34;

    if ( Message->unk_4 >= 0 )
    {
        unk_aa = 1;
        for ( ; Node != 0; Node = Node->unk_4 )
        {
            Node->unk_8->VirtualSlot5();
        }
    }
    else
    {
        for ( ; Node != 0; Node = Node->unk_4 )
        {
            Node->unk_8->VirtualSlot6(Message->unk_4);
        }
        unk_aa = 0;
        unk_a9 = 0;
    }
    unk_74 = 0;
    Unk_109014a0(Message);
    return 0;
}

// A member function at VA 0x10c39180: when the pointer at 0x00 is not null it passes it to the free
// function at VA 0x109014a0 and clears it. guess: frees an owned block. The class, method and
// member names are invented; the offsets and addresses are the binary's.

class UnkType_10c39180
{
public:
    void Unk_10c39180();

private:
    void* unk_00;
};

// UnkType_10c39180::Unk_10c39180
void UnkType_10c39180::Unk_10c39180()
{
    if ( unk_00 )
    {
        Unk_109014a0(unk_00);
        unk_00 = 0;
    }
}

// A member function at VA 0x10c391a0: when the pointer at 0x00 is not null it passes it to the free
// function at VA 0x109014a0 and clears it. guess: frees an owned block. The class, method and
// member names are invented; the offsets and addresses are the binary's.

class UnkType_10c391a0
{
public:
    void Unk_10c391a0();

private:
    void* unk_00;
};

// UnkType_10c391a0::Unk_10c391a0
void UnkType_10c391a0::Unk_10c391a0()
{
    if ( unk_00 )
    {
        Unk_109014a0(unk_00);
        unk_00 = 0;
    }
}
