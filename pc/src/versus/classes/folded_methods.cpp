// folded_methods.cpp -- one-line member functions that many classes share
//
// The linker kept one copy of functions with equal code, so each body here stands for member
// functions of several classes. Most are virtual functions a base class leaves empty. The classes
// and names below are invented: they say what the shared body does.
#include "../build.h"
#include "../../unreal_types.h"

// Bodies that use nothing of their object. The number is the count of arguments they ignore.
class FSharedMethods {
public:
    void DoNothing();
    void DoNothing1(DWORD);
    void DoNothing2(DWORD, DWORD);
    void DoNothing3(DWORD, DWORD, DWORD);
    void DoNothing4(DWORD, DWORD, DWORD, DWORD);
    void DoNothing5(DWORD, DWORD, DWORD, DWORD, DWORD);
    void DoNothing6(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
    void DoNothing7(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
    void DoNothing9(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);

    INT ReturnZero();
    INT ReturnZero1(DWORD);
    INT ReturnZero2(DWORD, DWORD);
    INT ReturnZero3(DWORD, DWORD, DWORD);
    INT ReturnZero4(DWORD, DWORD, DWORD, DWORD);
    INT ReturnZero6(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
    INT ReturnZero9(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);

    INT ReturnOne();
    INT ReturnOne1(DWORD);
    INT ReturnOne2(DWORD, DWORD);
    INT ReturnOne3(DWORD, DWORD, DWORD);
    INT ReturnMinusOne();

    BYTE ReturnByteZero();
    BYTE ReturnByteOne();
    BYTE ReturnByteFive();

    void *ReturnThis3(DWORD, DWORD, DWORD);
};

// An object with one four-byte value at a given offset.
template<INT Offset> class TValueAt {
public:
    DWORD GetValue() const;
    void SetValue(DWORD NewValue);

private:
    BYTE unk_0[Offset];
    DWORD Value;
};

template<INT Offset> DWORD TValueAt<Offset>::GetValue() const
{
    return Value;
}

template<INT Offset> void TValueAt<Offset>::SetValue(DWORD NewValue)
{
    Value = NewValue;
}

// FSharedMethods::DoNothing
void FSharedMethods::DoNothing()
{
}

// FSharedMethods::DoNothing1
void FSharedMethods::DoNothing1(DWORD)
{
}

// FSharedMethods::DoNothing2
void FSharedMethods::DoNothing2(DWORD, DWORD)
{
}

// FSharedMethods::DoNothing3
void FSharedMethods::DoNothing3(DWORD, DWORD, DWORD)
{
}

// FSharedMethods::DoNothing4
void FSharedMethods::DoNothing4(DWORD, DWORD, DWORD, DWORD)
{
}

// FSharedMethods::DoNothing5
void FSharedMethods::DoNothing5(DWORD, DWORD, DWORD, DWORD, DWORD)
{
}

// FSharedMethods::DoNothing6
void FSharedMethods::DoNothing6(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD)
{
}

// FSharedMethods::DoNothing7
void FSharedMethods::DoNothing7(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD)
{
}

// FSharedMethods::DoNothing9
void FSharedMethods::DoNothing9(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD)
{
}

// FSharedMethods::ReturnZero
INT FSharedMethods::ReturnZero()
{
    return 0;
}

// FSharedMethods::ReturnZero1
INT FSharedMethods::ReturnZero1(DWORD)
{
    return 0;
}

// FSharedMethods::ReturnZero2
INT FSharedMethods::ReturnZero2(DWORD, DWORD)
{
    return 0;
}

// FSharedMethods::ReturnZero3
INT FSharedMethods::ReturnZero3(DWORD, DWORD, DWORD)
{
    return 0;
}

// FSharedMethods::ReturnZero4
INT FSharedMethods::ReturnZero4(DWORD, DWORD, DWORD, DWORD)
{
    return 0;
}

// FSharedMethods::ReturnZero6
INT FSharedMethods::ReturnZero6(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD)
{
    return 0;
}

// FSharedMethods::ReturnZero9
INT FSharedMethods::ReturnZero9(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD)
{
    return 0;
}

// FSharedMethods::ReturnOne
INT FSharedMethods::ReturnOne()
{
    return 1;
}

// FSharedMethods::ReturnOne1
INT FSharedMethods::ReturnOne1(DWORD)
{
    return 1;
}

// FSharedMethods::ReturnOne2
INT FSharedMethods::ReturnOne2(DWORD, DWORD)
{
    return 1;
}

// FSharedMethods::ReturnOne3
INT FSharedMethods::ReturnOne3(DWORD, DWORD, DWORD)
{
    return 1;
}

// FSharedMethods::ReturnMinusOne
INT FSharedMethods::ReturnMinusOne()
{
    return -1;
}

// FSharedMethods::ReturnByteZero
BYTE FSharedMethods::ReturnByteZero()
{
    return 0;
}

// FSharedMethods::ReturnByteOne
BYTE FSharedMethods::ReturnByteOne()
{
    return 1;
}

// FSharedMethods::ReturnByteFive
BYTE FSharedMethods::ReturnByteFive()
{
    return 5;
}

// FSharedMethods::ReturnThis3
void *FSharedMethods::ReturnThis3(DWORD, DWORD, DWORD)
{
    return this;
}

// Functions that return the value
template DWORD TValueAt<0x8>::GetValue() const;
template DWORD TValueAt<0xc>::GetValue() const;
template DWORD TValueAt<0x14>::GetValue() const;
template DWORD TValueAt<0x28>::GetValue() const;
template DWORD TValueAt<0x34>::GetValue() const;
template DWORD TValueAt<0x38>::GetValue() const;
template DWORD TValueAt<0xec>::GetValue() const;
template DWORD TValueAt<0x1a4>::GetValue() const;

// Functions that set it
template void TValueAt<0x10>::SetValue(DWORD NewValue);
template void TValueAt<0x20>::SetValue(DWORD NewValue);
template void TValueAt<0x58>::SetValue(DWORD NewValue);
template void TValueAt<0xc8>::SetValue(DWORD NewValue);
template void TValueAt<0xcc>::SetValue(DWORD NewValue);
template void TValueAt<0xd0>::SetValue(DWORD NewValue);
template void TValueAt<0xd4>::SetValue(DWORD NewValue);
