// versus_archive_pointer_bytes.cpp -- slot 3 of the archive base class
#include "versus_core_archive.h"


// FArchive::SerializeInt
// BUG: passes the value where its address belongs. The bit archives override the function, and no
// other archive is given an integer this way.
void FArchive::SerializeInt(DWORD &Value, DWORD Max)
{
    Serialize(reinterpret_cast<void *>(Value), sizeof(Value));
}
