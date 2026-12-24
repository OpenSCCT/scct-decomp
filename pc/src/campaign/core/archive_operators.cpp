// archive_operators.cpp -- storing plain values in an archive, functions that were not put in line
#include "archive.h"

// FArchive::ByteOrderSerialize: stores plain memory and returns the archive, so that calls can be
// chained. This program never swaps bytes.
FArchive &FArchive::ByteOrderSerialize(void *Data, INT Num)
{
    Serialize(Data, Num);
    return *this;
}

// Free function at VA 0x10967e20: calls virtual slot 1 (vtable offset 0x04) of the object its first
// argument refers to with the address of its second argument and the size 2, and returns the first
// argument. The class and function names are invented; the slot and the size are the binary's.

class UnkType_10967e20
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

// Unk_10967e20: stores two bytes (a _WORD) through FArchive::Serialize and returns the archive. Probably a copy of
// operator<< that was not put in line. The name is a placeholder.
UnkType_10967e20& Unk_10967e20(UnkType_10967e20& Target, unsigned short& Value)
{
    Target.VirtualSlot1(&Value, 2);
    return Target;
}

// Free function at VA 0x10967e40: calls virtual slot 1 (vtable offset 0x04) of the object its first
// argument refers to with the address of its second argument and the size 4, and returns the first
// argument. The class and function names are invented; the slot and the size are the binary's.

class UnkType_10967e40
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

// Unk_10967e40: stores four bytes (an INT, a DWORD or a FLOAT) through FArchive::Serialize and returns the archive. Probably a copy of
// operator<< that was not put in line. The name is a placeholder.
UnkType_10967e40& Unk_10967e40(UnkType_10967e40& Target, int& Value)
{
    Target.VirtualSlot1(&Value, 4);
    return Target;
}

// Free function at VA 0x10972360: calls virtual slot 1 (vtable offset 0x04) of the object its first
// argument refers to with the address of its second argument and the size 1, and returns the first
// argument. The class and function names are invented; the slot and the size are the binary's.

class UnkType_10972360
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

// Unk_10972360: stores one byte (a BYTE) through FArchive::Serialize and returns the archive. Probably a copy of
// operator<< that was not put in line. The name is a placeholder.
UnkType_10972360& Unk_10972360(UnkType_10972360& Target, unsigned char& Value)
{
    Target.VirtualSlot1(&Value, 1);
    return Target;
}

// Free function at VA 0x10972380: calls virtual slot 1 (vtable offset 0x04) of the object its first
// argument refers to with the address of its second argument and the size 4, and returns the first
// argument. The class and function names are invented; the slot and the size are the binary's.

class UnkType_10972380
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1(void* Data, int Size);
};

// Unk_10972380: stores four bytes (an INT, a DWORD or a FLOAT) through FArchive::Serialize and returns the archive. Probably a copy of
// operator<< that was not put in line. The name is a placeholder.
UnkType_10972380& Unk_10972380(UnkType_10972380& Target, int& Value)
{
    Target.VirtualSlot1(&Value, 4);
    return Target;
}
