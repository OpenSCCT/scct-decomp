// texel_bytes.h -- arrays of bytes are copied as a whole
#ifndef CAMPAIGN_MATERIALS_TEXEL_BYTES_H
#define CAMPAIGN_MATERIALS_TEXEL_BYTES_H

#include "../core/array_archive.h"

// The bytes of an array lie in the file as they lie in memory.
template<> struct TPlainElement<BYTE> { enum { Value = 1 }; };

// TArray<BYTE>::TArray: copies all bytes at once. Other element types are copied one by one.
template<> inline TArray<BYTE>::TArray(const TArray<BYTE> &Other) : TArrayStorage<BYTE>(Other.ArrayNum, sizeof(BYTE))
{
    appMemcpy(Data, Other.Data, ArrayNum);
}

#endif // CAMPAIGN_MATERIALS_TEXEL_BYTES_H
