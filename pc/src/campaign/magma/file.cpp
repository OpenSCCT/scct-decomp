// file.cpp -- one file that a package reads
#include "streams.h"

namespace magma {

// File::IsOpen
bool File::IsOpen()
{
    return open;
}

// File::Close
void File::Close()
{
    access->Close();
    open = false;
}

// File::Read
void File::Read(void *buffer, int size)
{
    access->Read(buffer, size);
}

// File::Open
bool File::Open()
{
    open = access->Open(path.c_str());
    return open;
}

// File::~File
File::~File()
{
}

// File::File
File::File(const String &inPath, FileAccess *inAccess)
    : path(inPath), access(inAccess), open(false)
{
}

} // namespace magma
