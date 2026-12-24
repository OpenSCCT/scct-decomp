// compressed_quat.h -- the turns of bones as animations store them. The names are invented.
#ifndef CAMPAIGN_MESH_COMPRESSED_QUAT_H
#define CAMPAIGN_MESH_COMPRESSED_QUAT_H

#include "../math/core_math.h"

// A turn of length 1 whose largest part is left out, because it follows from the other three. The largest part is made
// positive. The others then lie between -sqrt(0.5) and sqrt(0.5).
#define QUAT_PART_MAX 0.70710678f

// 32 bits: which part is left out (2 bits) and the other three (10 bits each)
struct FCompressedQuat32 {
    DWORD Packed;

    FCompressedQuat32() {}
    FCompressedQuat32(const FQuat &Quat);                                                   // 0xd2db0
    FQuat Unpack() const;                                                                   // 0xc9160
};

// 48 bits: the other three parts (15 bits each) and which part is left out (the highest bits of the first two)
struct FCompressedQuat48 {
    short Parts[3];

    FCompressedQuat48() {}
    FCompressedQuat48(const FQuat &Quat);                                                   // 0xd3150
    FQuat Unpack() const;                                                                   // 0xc9480
};

#endif // CAMPAIGN_MESH_COMPRESSED_QUAT_H
