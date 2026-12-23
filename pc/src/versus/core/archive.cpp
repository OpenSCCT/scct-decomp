// archive.cpp -- virtual functions the archive base class does itself
#include "../build.h"
#include "../../unreal_types.h"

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

// The archive that compresses what it writes. The class name is neutral, as in
// core/compressed_archives.cpp.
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
