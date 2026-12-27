// mipmap.h -- one level of a texture
#ifndef VERSUS_MATERIALS_MIPMAP_H
#define VERSUS_MATERIALS_MIPMAP_H

#include "../core/containers.h"
#include "../core/lazy_array_unload.h"

// 0x10 bytes
struct FMipmapBase {
    BYTE *DataPtr;                          // +0x00
    INT USize;                              // +0x04
    INT VSize;                              // +0x08
    BYTE UBits;                             // +0x0c
    BYTE VBits;                             // +0x0d

    FMipmapBase() {}
    FMipmapBase(BYTE InUBits, BYTE InVBits)
        : DataPtr(0), USize(1 << InUBits), VSize(1 << InVBits), UBits(InUBits), VBits(InVBits)
    {
    }
};

// 0x28 bytes
struct FMipmap : public FMipmapBase {
    TLazyArray<BYTE> DataArray;             // +0x10

    FMipmap();                                          // 0xf4d10
    FMipmap(BYTE InUBits, BYTE InVBits);                // 0xf4c20
    FMipmap(BYTE InUBits, BYTE InVBits, INT InSize);    // 0xf4ca0
    ~FMipmap();                                         // 0xf49e0
};

#endif
