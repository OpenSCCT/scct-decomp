// drop_bones.h -- where on a body the rain drops fall
#ifndef VERSUS_PARTICLES_DROP_BONES_H
#define VERSUS_PARTICLES_DROP_BONES_H

#include "../../unreal_types.h"

// A limb as the line between two bones: 0x18 bytes. The names are invented.
struct FDropBones {
    DWORD StartBone;                        // +0x00
    DWORD StartHeight;                      // +0x04
    DWORD EndBone;                          // +0x08
    DWORD EndHeight;                        // +0x0c
    DWORD Depth;                            // +0x10
    DWORD Width;                            // +0x14
};

extern FDropBones DropBones[11];            // 0x347fa0

#endif // VERSUS_PARTICLES_DROP_BONES_H
