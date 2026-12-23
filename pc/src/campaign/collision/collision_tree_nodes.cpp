// collision_tree_nodes.cpp -- functions at file offsets 0x1decf0 to 0x1e1cc0.

#include "../core/allocator_global.h"

// Thiscall method at VA 0x10adecf0. With three arguments, the second and third pointing at floats:
// when the object at 0x04 is set and the second argument's float is below the float at 0x0c, it
// calls slot 1 of that object with the three arguments; when the object at 0x08 is set and the
// third argument's float is not below the float at 0x0c, it calls slot 1 of that object with them.
// The class, method and member names are invented.

class UnkType_10adecf0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int Value, const float* First, const float* Second);
};

class UnkType_10adecf0
{
public:
    void Unk_10adecf0(int Value, const float* First, const float* Second);

private:
    int unk_00;
    UnkType_10adecf0_Target* unk_04;
    UnkType_10adecf0_Target* unk_08;
    float unk_0c;
};

// UnkType_10adecf0::Unk_10adecf0
void UnkType_10adecf0::Unk_10adecf0(int Value, const float* First, const float* Second)
{
    if ( unk_04 != 0 && *First < unk_0c )
    {
        unk_04->VirtualSlot1(Value, First, Second);
    }
    if ( unk_08 != 0 && *Second >= unk_0c )
    {
        unk_08->VirtualSlot1(Value, First, Second);
    }
}

// Thiscall method at VA 0x10aded50. With three arguments, the second and third pointing at
// three-float vectors: when the object at 0x04 is set and the second argument's float at 0x4 is
// below the float at 0x0c, it calls slot 1 of that object with the three arguments; when the object
// at 0x08 is set and the third argument's float at 0x4 is not below the float at 0x0c, it calls
// slot 1 of that object with them. The class, method and member names are invented.

struct UnkType_10aded50_Vector
{
    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10aded50_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int Value, const UnkType_10aded50_Vector* First,
                              const UnkType_10aded50_Vector* Second);
};

class UnkType_10aded50
{
public:
    void Unk_10aded50(int Value, const UnkType_10aded50_Vector* First,
                 const UnkType_10aded50_Vector* Second);

private:
    int unk_00;
    UnkType_10aded50_Target* unk_04;
    UnkType_10aded50_Target* unk_08;
    float unk_0c;
};

// UnkType_10aded50::Unk_10aded50
void UnkType_10aded50::Unk_10aded50(int Value, const UnkType_10aded50_Vector* First,
                                const UnkType_10aded50_Vector* Second)
{
    if ( unk_04 != 0 && First->unk_4 < unk_0c )
    {
        unk_04->VirtualSlot1(Value, First, Second);
    }
    if ( unk_08 != 0 && Second->unk_4 >= unk_0c )
    {
        unk_08->VirtualSlot1(Value, First, Second);
    }
}

// Thiscall method at VA 0x10adedb0. With three arguments, the second and third pointing at
// three-float vectors: when the object at 0x04 is set and the second argument's float at 0x8 is
// below the float at 0x0c, it calls slot 1 of that object with the three arguments; when the object
// at 0x08 is set and the third argument's float at 0x8 is not below the float at 0x0c, it calls
// slot 1 of that object with them. The class, method and member names are invented.

struct UnkType_10adedb0_Vector
{
    float unk_0;
    float unk_4;
    float unk_8;
};

class UnkType_10adedb0_Target
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(int Value, const UnkType_10adedb0_Vector* First,
                              const UnkType_10adedb0_Vector* Second);
};

class UnkType_10adedb0
{
public:
    void Unk_10adedb0(int Value, const UnkType_10adedb0_Vector* First,
                 const UnkType_10adedb0_Vector* Second);

private:
    int unk_00;
    UnkType_10adedb0_Target* unk_04;
    UnkType_10adedb0_Target* unk_08;
    float unk_0c;
};

// UnkType_10adedb0::Unk_10adedb0
void UnkType_10adedb0::Unk_10adedb0(int Value, const UnkType_10adedb0_Vector* First,
                                const UnkType_10adedb0_Vector* Second)
{
    if ( unk_04 != 0 && First->unk_8 < unk_0c )
    {
        unk_04->VirtualSlot1(Value, First, Second);
    }
    if ( unk_08 != 0 && Second->unk_8 >= unk_0c )
    {
        unk_08->VirtualSlot1(Value, First, Second);
    }
}

// Method at VA 0x10ae1490: calls the free function at VA 0x10ae0d50 with its argument and the
// address of the member at 0x04. The class, member and function names are invented; the offsets and
// the addresses are the binary's.

class UnkType_10ae1490_04
{
public:
    int unk_00;
};

void Unk_10ae0d50(int Value, UnkType_10ae1490_04* Member);

class UnkType_10ae1490
{
public:
    void Unk_10ae1490(int Value);

private:
    int unk_00;
    UnkType_10ae1490_04 unk_04;
};

// UnkType_10ae1490::Unk_10ae1490
void UnkType_10ae1490::Unk_10ae1490(int Value)
{
    Unk_10ae0d50(Value, &unk_04);
}

// Destructor at VA 0x10ae1cc0 of a tree node. It deletes the child nodes at 0x20 and 0x24 (each
// destroyed by this destructor, its memory released through the function at VA 0x109014a0) and the
// array object at 0x1c: its method at VA 0x10ae0a90 removes all its 4-byte elements, its data and
// then the object itself are freed through slot 2 of the allocator at VA 0x111c88a0, and its three
// words are cleared in between. The class, method and member names are invented.

void operator delete(void* Original);

class UnkType_10ae1cc0_Array
{
public:
    // UnkType_10ae1cc0_Array::~UnkType_10ae1cc0_Array
    ~UnkType_10ae1cc0_Array()
    {
        Unk_10ae0a90(0, unk_4, 4);
        if ( unk_0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_4 = unk_8 = 0;
    }

    // UnkType_10ae1cc0_Array::operator delete
    void operator delete(void* Original)
    {
        GUnk_111c88a0->Free(Original);
    }

    void Unk_10ae0a90(int Index, int Count, int ElementSize);

private:
    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10ae1cc0
{
public:
    ~UnkType_10ae1cc0();

private:
    char unk_00[0x1c];
    UnkType_10ae1cc0_Array* unk_1c;
    UnkType_10ae1cc0* unk_20;
    UnkType_10ae1cc0* unk_24;
};

// UnkType_10ae1cc0::~UnkType_10ae1cc0
UnkType_10ae1cc0::~UnkType_10ae1cc0()
{
    delete unk_20;
    delete unk_24;
    delete unk_1c;
}
