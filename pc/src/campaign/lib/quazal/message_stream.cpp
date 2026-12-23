// message_stream.cpp -- functions at file offsets 0x49d540 to 0x49ea40.

#include "quazal_globals.h"

// Free function at VA 0x10d9d540: calls the method at VA 0x10d9df90 of its first argument with the
// address of a local dword, stores that dword through its second argument and returns the first.
// All names are invented.

class UnkType_10d9df90
{
public:
    void Unk_10d9df90(int* Result);
};

// Unk_10d9d540
UnkType_10d9df90* Unk_10d9d540(UnkType_10d9df90* Object, int& Result)
{
    int Value;
    Object->Unk_10d9df90(&Value);
    Result = Value;
    return Object;
}

// Thiscall at VA 0x10d9d630: when its argument is not null, stores it at offset 0x2c and calls its
// first virtual method. All names are invented.

class UnkType_10d9d630_Obj
{
public:
    virtual void VirtualSlot0();
};

class UnkType_10d9d630
{
public:
    void Unk_10d9d630(UnkType_10d9d630_Obj* Object);

private:
    unsigned char unk_00[0x2c];
    UnkType_10d9d630_Obj* unk_2c;
};

// UnkType_10d9d630::Unk_10d9d630
void UnkType_10d9d630::Unk_10d9d630(UnkType_10d9d630_Obj* Object)
{
    if (Object) {
        unk_2c = Object;
        Object->VirtualSlot0();
    }
}

// Thiscall method at VA 0x10d9d6a0. It returns the 4-byte value at the current pointer (0x10dcdda0)
// of its stream at 0x0, converted through 0x10d98090 while the flag at 0x1131b150 is set. The class
// and method names are invented.

void Unk_10d98090(const void* Source, void* Dest);

class UnkType_10d9d6a0_Stream
{
public:
    int* Unk_10dcdda0();
};

class UnkType_10d9d6a0
{
public:
    int Unk_10d9d6a0();

private:
    UnkType_10d9d6a0_Stream* unk_0;
};

// UnkType_10d9d6a0::Unk_10d9d6a0
int UnkType_10d9d6a0::Unk_10d9d6a0()
{
    if ( GUnk_1131b150 )
    {
        int Value;

        Unk_10d98090(unk_0->Unk_10dcdda0(), &Value);
        return Value;
    }
    return *unk_0->Unk_10dcdda0();
}

// Thiscall at VA 0x10d9d9b0: calls the method at VA 0x10d9d700 on the same object with its two
// arguments and 1, and returns the result. All names are invented.

class UnkType_10d9d9b0
{
public:
    int Unk_10d9d700(int First, int Second, int Count);
    int Unk_10d9d9b0(int First, int Second);
};

// UnkType_10d9d9b0::Unk_10d9d9b0
int UnkType_10d9d9b0::Unk_10d9d9b0(int First, int Second)
{
    return Unk_10d9d700(First, Second, 1);
}

// Thiscall at VA 0x10d9da10: calls the method at VA 0x10d9d700 on the same object with its two
// arguments and 4, and returns the result. All names are invented.

class UnkType_10d9da10
{
public:
    int Unk_10d9d700(int First, int Second, int Count);
    int Unk_10d9da10(int First, int Second);
};

// UnkType_10d9da10::Unk_10d9da10
int UnkType_10d9da10::Unk_10d9da10(int First, int Second)
{
    return Unk_10d9d700(First, Second, 4);
}

// Thiscall at VA 0x10d9dd10: calls the method at VA 0x10d9d700 on the same object with its
// argument, 1 and 1, and returns the object. All names are invented.

class UnkType_10d9dd10
{
public:
    void Unk_10d9d700(int Value, int Count, int Size);
    UnkType_10d9dd10& Unk_10d9dd10(int Value);
};

// UnkType_10d9dd10::Unk_10d9dd10
UnkType_10d9dd10& UnkType_10d9dd10::Unk_10d9dd10(int Value)
{
    Unk_10d9d700(Value, 1, 1);
    return *this;
}

// Thiscall at VA 0x10d9dd30: calls the method at VA 0x10d9d700 on the same object with its
// argument, 1 and 1, and returns the object. All names are invented.

class UnkType_10d9dd30
{
public:
    void Unk_10d9d700(int Value, int Count, int Size);
    UnkType_10d9dd30& Unk_10d9dd30(int Value);
};

// UnkType_10d9dd30::Unk_10d9dd30
UnkType_10d9dd30& UnkType_10d9dd30::Unk_10d9dd30(int Value)
{
    Unk_10d9d700(Value, 1, 1);
    return *this;
}

// Thiscall at VA 0x10d9e130: calls the method at VA 0x10d9db40 on the same object with its argument
// and 1, and returns the object. All names are invented.

class UnkType_10d9e130
{
public:
    void Unk_10d9db40(int Value, int Count);
    UnkType_10d9e130& Unk_10d9e130(int Value);
};

// UnkType_10d9e130::Unk_10d9e130
UnkType_10d9e130& UnkType_10d9e130::Unk_10d9e130(int Value)
{
    Unk_10d9db40(Value, 1);
    return *this;
}

// Thiscall at VA 0x10d9e150: calls the method at VA 0x10d9dc10 on the same object with its argument
// and 1, and returns the object. All names are invented.

class UnkType_10d9e150
{
public:
    void Unk_10d9dc10(int Value, int Count);
    UnkType_10d9e150& Unk_10d9e150(int Value);
};

// UnkType_10d9e150::Unk_10d9e150
UnkType_10d9e150& UnkType_10d9e150::Unk_10d9e150(int Value)
{
    Unk_10d9dc10(Value, 1);
    return *this;
}

// Thiscall method at VA 0x10d9e1b0. It returns whether the value at the current pointer of its
// stream at 0x0 (the inline at 0x10d9d6a0) equals the stream's position (0x10dcddb0) less 4. The
// class and method names are invented.

class UnkType_10d9e1b0_Stream
{
public:
    int* Unk_10dcdda0();
    int Unk_10dcddb0();
};

class UnkType_10d9e1b0
{
public:
    bool Unk_10d9e1b0();

    int Unk_10d9d6a0()
    {
        if ( GUnk_1131b150 )
        {
            int Value;

            Unk_10d98090(unk_0->Unk_10dcdda0(), &Value);
            return Value;
        }
        return *unk_0->Unk_10dcdda0();
    }

private:
    UnkType_10d9e1b0_Stream* unk_0;
};

// UnkType_10d9e1b0::Unk_10d9e1b0
bool UnkType_10d9e1b0::Unk_10d9e1b0()
{
    return Unk_10d9d6a0() == unk_0->Unk_10dcddb0() - 4;
}

// Thiscall at VA 0x10d9e480: calls the method at VA 0x10d9e290 on the same object with its two
// arguments and 1, and returns the result. All names are invented.

class UnkType_10d9e480
{
public:
    int Unk_10d9e290(int First, int Second, int Count);
    int Unk_10d9e480(int First, int Second);
};

// UnkType_10d9e480::Unk_10d9e480
int UnkType_10d9e480::Unk_10d9e480(int First, int Second)
{
    return Unk_10d9e290(First, Second, 1);
}

// Thiscall at VA 0x10d9e4a0: calls the method at VA 0x10d9e290 on the same object with its two
// arguments and 1, and returns the result. All names are invented.

class UnkType_10d9e4a0
{
public:
    int Unk_10d9e290(int First, int Second, int Count);
    int Unk_10d9e4a0(int First, int Second);
};

// UnkType_10d9e4a0::Unk_10d9e4a0
int UnkType_10d9e4a0::Unk_10d9e4a0(int First, int Second)
{
    return Unk_10d9e290(First, Second, 1);
}

// Thiscall at VA 0x10d9e4c0: calls the method at VA 0x10d9e290 on the same object with its two
// arguments and 2, and returns the result. All names are invented.

class UnkType_10d9e4c0
{
public:
    int Unk_10d9e290(int First, int Second, int Count);
    int Unk_10d9e4c0(int First, int Second);
};

// UnkType_10d9e4c0::Unk_10d9e4c0
int UnkType_10d9e4c0::Unk_10d9e4c0(int First, int Second)
{
    return Unk_10d9e290(First, Second, 2);
}

// Thiscall at VA 0x10d9e500: calls the method at VA 0x10d9e290 on the same object with its two
// arguments and 4, and returns the result. All names are invented.

class UnkType_10d9e500
{
public:
    int Unk_10d9e290(int First, int Second, int Count);
    int Unk_10d9e500(int First, int Second);
};

// UnkType_10d9e500::Unk_10d9e500
int UnkType_10d9e500::Unk_10d9e500(int First, int Second)
{
    return Unk_10d9e290(First, Second, 4);
}

// Thiscall method at VA 0x10d9e6e0. It writes the given count of 8-byte values to its stream at 0x0
// (0x10dce120 with -1): one at a time through 0x10d98190 while the flag at 0x1131b150 is set, else
// all at once. Unless its flag at 0x14 is set, it then stores the stream's position (0x10dcddb0)
// less 4 at the stream's current pointer (0x10dcdda0), converted through 0x10d98170 while the flag
// is set. The value type is a guess. The class, method and parameter names are invented.

void Unk_10d98170(const void* Source, void* Dest);

void Unk_10d98190(const void* Source, void* Dest);

class UnkType_10d9e6e0_Stream
{
public:
    int* Unk_10dcdda0();
    int Unk_10dcddb0();
    void Unk_10dce120(const void* Data, int Size, int Flags);
};

class UnkType_10d9e6e0
{
public:
    void Unk_10d9e6e0(const __int64* Data, unsigned int Count);

private:
    UnkType_10d9e6e0_Stream* unk_0;
    unsigned char unk_4[0x10];
    bool unk_14;
};

// UnkType_10d9e6e0::Unk_10d9e6e0
void UnkType_10d9e6e0::Unk_10d9e6e0(const __int64* Data, unsigned int Count)
{
    const __int64* Item = Data;

    if ( GUnk_1131b150 )
    {
        unsigned int Index;

        for ( Index = 0; Index < Count; Index++ )
        {
            __int64 Converted;

            Unk_10d98190(Item, &Converted);
            unk_0->Unk_10dce120(&Converted, 8, -1);
            Item++;
        }
    }
    else
    {
        unk_0->Unk_10dce120(Item, Count * sizeof(__int64), -1);
    }
    if ( !unk_14 )
    {
        if ( GUnk_1131b150 )
        {
            int Position = unk_0->Unk_10dcddb0() - 4;

            Unk_10d98170(&Position, unk_0->Unk_10dcdda0());
        }
        else
        {
            *unk_0->Unk_10dcdda0() = unk_0->Unk_10dcddb0() - 4;
        }
    }
}

// Thiscall at VA 0x10d9e7a0: passes the address of its unsigned char argument, a count of 1 and a
// size of 1 to the method at VA 0x10d9e290 on the same object, and returns the object. All names
// are invented.

class UnkType_10d9e7a0
{
public:
    void Unk_10d9e290(const void* Data, int Count, int Size);
    UnkType_10d9e7a0& Unk_10d9e7a0(unsigned char Value);
};

// UnkType_10d9e7a0::Unk_10d9e7a0
UnkType_10d9e7a0& UnkType_10d9e7a0::Unk_10d9e7a0(unsigned char Value)
{
    Unk_10d9e290(&Value, 1, 1);
    return *this;
}

// Thiscall at VA 0x10d9e7f0: passes the address of its unsigned char argument, a count of 1 and a
// size of 1 to the method at VA 0x10d9e290 on the same object, and returns the object. All names
// are invented.

class UnkType_10d9e7f0
{
public:
    void Unk_10d9e290(const void* Data, int Count, int Size);
    UnkType_10d9e7f0& Unk_10d9e7f0(unsigned char Value);
};

// UnkType_10d9e7f0::Unk_10d9e7f0
UnkType_10d9e7f0& UnkType_10d9e7f0::Unk_10d9e7f0(unsigned char Value)
{
    Unk_10d9e290(&Value, 1, 1);
    return *this;
}

// Thiscall at VA 0x10d9e810: passes the address of its unsigned short argument, a count of 1 and a
// size of 2 to the method at VA 0x10d9e290 on the same object, and returns the object. All names
// are invented.

class UnkType_10d9e810
{
public:
    void Unk_10d9e290(const void* Data, int Count, int Size);
    UnkType_10d9e810& Unk_10d9e810(unsigned short Value);
};

// UnkType_10d9e810::Unk_10d9e810
UnkType_10d9e810& UnkType_10d9e810::Unk_10d9e810(unsigned short Value)
{
    Unk_10d9e290(&Value, 1, 2);
    return *this;
}

// Thiscall method at VA 0x10d9e850. It writes the given 4-byte value to its stream at 0x0
// (0x10dce120 with size 4 and -1), passed through 0x10d98170 first while the flag at 0x1131b150 is
// set. Unless its flag at 0x14 is set, it then stores the stream's position (0x10dcddb0) less 4 at
// the stream's current pointer (0x10dcdda0), converted the same way. It returns this object. The
// value's type is a guess; the methods at 0x10d9e8e0 and 0x10d9e970 compile to the same bytes. The
// class, method and parameter names are invented.

class UnkType_10d9e850_Stream
{
public:
    int* Unk_10dcdda0();
    int Unk_10dcddb0();
    void Unk_10dce120(const void* Data, int Size, int Flags);
};

class UnkType_10d9e850
{
public:
    UnkType_10d9e850& Unk_10d9e850(int Value);

private:
    UnkType_10d9e850_Stream* unk_0;
    unsigned char unk_4[0x10];
    bool unk_14;
};

// UnkType_10d9e850::Unk_10d9e850
UnkType_10d9e850& UnkType_10d9e850::Unk_10d9e850(int Value)
{
    if ( GUnk_1131b150 )
    {
        int Converted;

        Unk_10d98170(&Value, &Converted);
        unk_0->Unk_10dce120(&Converted, 4, -1);
    }
    else
    {
        unk_0->Unk_10dce120(&Value, 4, -1);
    }
    if ( !unk_14 )
    {
        if ( GUnk_1131b150 )
        {
            int Position = unk_0->Unk_10dcddb0() - 4;

            Unk_10d98170(&Position, unk_0->Unk_10dcdda0());
        }
        else
        {
            *unk_0->Unk_10dcdda0() = unk_0->Unk_10dcddb0() - 4;
        }
    }
    return *this;
}

// Thiscall method at VA 0x10d9e8e0. It writes the given 4-byte value to its stream at 0x0
// (0x10dce120 with size 4 and -1), passed through 0x10d98170 first while the flag at 0x1131b150 is
// set. Unless its flag at 0x14 is set, it then stores the stream's position (0x10dcddb0) less 4 at
// the stream's current pointer (0x10dcdda0), converted the same way. It returns this object. The
// value's type is a guess; the methods at 0x10d9e850 and 0x10d9e970 compile to the same bytes. The
// class, method and parameter names are invented.

class UnkType_10d9e8e0_Stream
{
public:
    int* Unk_10dcdda0();
    int Unk_10dcddb0();
    void Unk_10dce120(const void* Data, int Size, int Flags);
};

class UnkType_10d9e8e0
{
public:
    UnkType_10d9e8e0& Unk_10d9e8e0(unsigned int Value);

private:
    UnkType_10d9e8e0_Stream* unk_0;
    unsigned char unk_4[0x10];
    bool unk_14;
};

// UnkType_10d9e8e0::Unk_10d9e8e0
UnkType_10d9e8e0& UnkType_10d9e8e0::Unk_10d9e8e0(unsigned int Value)
{
    if ( GUnk_1131b150 )
    {
        unsigned int Converted;

        Unk_10d98170(&Value, &Converted);
        unk_0->Unk_10dce120(&Converted, 4, -1);
    }
    else
    {
        unk_0->Unk_10dce120(&Value, 4, -1);
    }
    if ( !unk_14 )
    {
        if ( GUnk_1131b150 )
        {
            int Position = unk_0->Unk_10dcddb0() - 4;

            Unk_10d98170(&Position, unk_0->Unk_10dcdda0());
        }
        else
        {
            *unk_0->Unk_10dcdda0() = unk_0->Unk_10dcddb0() - 4;
        }
    }
    return *this;
}

// Thiscall method at VA 0x10d9e970. It writes the given 4-byte value to its stream at 0x0
// (0x10dce120 with size 4 and -1), passed through 0x10d98170 first while the flag at 0x1131b150 is
// set. Unless its flag at 0x14 is set, it then stores the stream's position (0x10dcddb0) less 4 at
// the stream's current pointer (0x10dcdda0), converted the same way. It returns this object. The
// value's type is a guess; the methods at 0x10d9e850 and 0x10d9e8e0 compile to the same bytes. The
// class, method and parameter names are invented.

class UnkType_10d9e970_Stream
{
public:
    int* Unk_10dcdda0();
    int Unk_10dcddb0();
    void Unk_10dce120(const void* Data, int Size, int Flags);
};

class UnkType_10d9e970
{
public:
    UnkType_10d9e970& Unk_10d9e970(float Value);

private:
    UnkType_10d9e970_Stream* unk_0;
    unsigned char unk_4[0x10];
    bool unk_14;
};

// UnkType_10d9e970::Unk_10d9e970
UnkType_10d9e970& UnkType_10d9e970::Unk_10d9e970(float Value)
{
    if ( GUnk_1131b150 )
    {
        float Converted;

        Unk_10d98170(&Value, &Converted);
        unk_0->Unk_10dce120(&Converted, 4, -1);
    }
    else
    {
        unk_0->Unk_10dce120(&Value, 4, -1);
    }
    if ( !unk_14 )
    {
        if ( GUnk_1131b150 )
        {
            int Position = unk_0->Unk_10dcddb0() - 4;

            Unk_10d98170(&Position, unk_0->Unk_10dcdda0());
        }
        else
        {
            *unk_0->Unk_10dcdda0() = unk_0->Unk_10dcddb0() - 4;
        }
    }
    return *this;
}

// Thiscall at VA 0x10d9ea40: passes the address of its eight-byte argument and 1 to the method at
// VA 0x10d9e6e0 on the same object, and returns the object. All names are invented.

class UnkType_10d9ea40
{
public:
    void Unk_10d9e6e0(const __int64* Data, int Count);
    UnkType_10d9ea40& Unk_10d9ea40(__int64 Value);
};

// UnkType_10d9ea40::Unk_10d9ea40
UnkType_10d9ea40& UnkType_10d9ea40::Unk_10d9ea40(__int64 Value)
{
    Unk_10d9e6e0(&Value, 1);
    return *this;
}
