// mipmap_archive.h -- how a texture level goes through an archive
// The includer brings the archive operator of TLazyArray.
#ifndef VERSUS_MATERIALS_MIPMAP_ARCHIVE_H
#define VERSUS_MATERIALS_MIPMAP_ARCHIVE_H

#include "mipmap.h"

inline FArchive &operator<<(FArchive &Ar, FMipmap &Mip)
{
    Ar << Mip.DataArray;
    return Ar << Mip.USize << Mip.VSize << Mip.UBits << Mip.VBits;
}

#endif
