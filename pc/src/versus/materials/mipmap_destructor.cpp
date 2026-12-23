// mipmap_destructor.cpp -- FMipmap::~FMipmap
#include "../static_mesh/static_mesh_arrays.h"
#include "../core/lazy_archive.h"
#include "../core/lazy_array.h"

struct FMipmapBase {
    BYTE *DataPtr;
    INT USize, VSize;
    BYTE UBits, VBits;
};

struct FMipmap : public FMipmapBase {
    ~FMipmap();

    TLazyArray<BYTE> DataArray;         // +0x10
};

// FMipmap::~FMipmap
FMipmap::~FMipmap()
{
}
