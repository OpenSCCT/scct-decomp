// mipmap_destructor.cpp -- FMipmap::~FMipmap
#include "../static_mesh/static_mesh_arrays.h"
#include "../core/lazy_archive.h"

template <> class TLazyArray<BYTE> : public FLazyLoader, public TArray<BYTE> {
public:
    void Load();
    void Unload();
    ~TLazyArray();                      // 0xa8df0
};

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
