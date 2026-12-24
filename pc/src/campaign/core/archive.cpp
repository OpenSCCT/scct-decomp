// archive.cpp -- FArchive: what an archive does that overrides nothing
#include "archive.h"
#include "containers.h"

// FArchive::Serialize: ignores the data
void FArchive::Serialize(void *, INT)
{
}

// FArchive::SerializeBits: whole bytes, the unused bits of the last one cleared after reading. Vtable slot 2.
void FArchive::SerializeBits(void *Data, INT NumBits)
{
    Serialize(Data, (NumBits + 7) / 8);
    if (ArIsLoading)
        ((BYTE *)Data)[NumBits / 8] &= (1 << (NumBits & 7)) - 1;
}

// FArchive::SerializeInt: a whole word, whatever the largest value. Vtable slot 3.
void FArchive::SerializeInt(DWORD &Value, DWORD Max)
{
    ByteOrderSerialize(&Value, sizeof(Value));
}

// FArchive::AtEnd: whether the position is known and at the end. Vtable slot 12.
UBOOL FArchive::AtEnd()
{
    INT Pos = Tell();
    return Pos != -1 && Pos >= TotalSize();
}

// FArchive::AtLimit: whether the position has reached the limit. Vtable slot 13; the name is invented.
UBOOL FArchive::AtLimit()
{
    INT Pos = Tell();
    return Pos != -1 && Limit != -1 && Pos >= Limit;
}

// FArchive::SetLimit: vtable slot 14; the name is invented
void FArchive::SetLimit(INT Position)
{
    Limit = Position;
}

// FArchive::Close: whether everything went well. Vtable slot 21.
UBOOL FArchive::Close()
{
    return !ArIsError;
}

// FArchive::GetError: vtable slot 22
UBOOL FArchive::GetError()
{
    return ArIsError;
}

// The default constructor and the deleting destructor of FArchive, which the compiler emits for this class
class FArchiveNull : public FArchive {
public:
    FArchiveNull();
};
FArchiveNull::FArchiveNull()
{
}
