// versus_archive_base_slots.cpp -- virtual functions the archive base class does itself
#include "versus_build.h"
#include "unreal_types.h"

class FName;
class UObject;
#include "versus_archive_slots.h"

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

// The archive that compresses what it writes. The class name is neutral, as in
// versus_vd3r_item_0041.cpp.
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
