#ifndef VERSUS_MATERIALS_MIPMAP_H
#define VERSUS_MATERIALS_MIPMAP_H

#include "../core/lazy_archive.h"
#include "../core/lazy_array.h"
#include "../core/lazy_array_unload.h"

struct FMipmapBase {
    BYTE *DataPtr;
    INT USize, VSize;
    BYTE UBits, VBits;
};

struct FMipmap : public FMipmapBase {
    TLazyArray<BYTE> DataArray;
};

#endif
