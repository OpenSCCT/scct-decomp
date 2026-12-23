// archive.cpp -- virtual functions the archive base class does itself

#include "../build.h"
#include "../../unreal_types.h"
#include "archive.h"

// FArchive helpers (Unreal Engine 2 Core). Layout and vtable order follow UE2's FArchive: vtable[1]
// Serialize, vtable[10] Tell, vtable[11] TotalSize, ArIsLoading at +0x10.

enum { INDEX_NONE = -1 };

// FArchive::SerializeBits
void FArchive::SerializeBits(void* V, INT LengthBits)
{
    Serialize(V, (LengthBits + 7) / 8);
    if (ArIsLoading)
        ((BYTE*)V)[LengthBits / 8] &= ((1 << (LengthBits & 7)) - 1);
}

// FArchive::AtEnd
UBOOL FArchive::AtEnd()
{
    INT Pos = Tell();
    return Pos != INDEX_NONE && Pos >= TotalSize();
}

// FArchive::AtLimit, slot 13
UBOOL FArchive::AtLimit()
{
    INT Pos = Tell();
    return Pos != INDEX_NONE && Limit != INDEX_NONE && Pos >= Limit;
}

// FArchive::SerializeInt
// BUG: passes the value where its address belongs. The bit archives override the function, and no
// other archive is given an integer this way.
void FArchive::SerializeInt(DWORD &Value, DWORD Max)
{
    Serialize(reinterpret_cast<void *>(Value), sizeof(Value));
}

class FName;
class UObject;
#include "archive_slots.h"

// FArchive::operator<<: the base class does nothing with a name.
FArchive &FArchive::operator<<(FName &Name)
{
    return *this;
}

// FArchive::SetLimit: the position that AtLimit compares with.
void FArchive::SetLimit(INT Position)
{
    Limit = Position;
}

// FArchive::Close: whether the archive had no error.
UBOOL FArchive::Close()
{
    return !ArIsError;
}

// The archive that compresses what it writes.
class FArchiveCompressedWriter : public FArchive {
public:
    virtual INT Tell();

    FArchive *Inner;
    INT TotalWritten;
};

// FArchiveCompressedWriter::Tell
INT FArchiveCompressedWriter::Tell()
{
    return TotalWritten;
}
